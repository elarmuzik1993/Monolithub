#!/usr/bin/env python3
"""Writes hub.json - the list MONOLITHUB reads - from catalog.json and the GitHub releases.

    python3 tools/hub_catalog.py [-o hub.json] [--releases 10]

catalog.json holds what a human writes (the name, the text, the picture, the section). Everything that
changes with a release - the newest version, its date, the notes, the downloads and how often they were
fetched - is read here from the GitHub releases API, so a release of a plugin shows up in the hub without
anyone editing a file. The workflow .github/workflows/hub-catalog.yml runs this and commits the result.

GITHUB_TOKEN in the environment is used when it is there (60 calls an hour without one, 5000 with).
"""
import argparse
import json
import os
import sys
import urllib.error
import urllib.request
from datetime import datetime, timezone

API = "https://api.github.com"
# a release of this kind is not a download anyone installs
SKIP_ASSETS = ("SHA256SUMS", ".sha256", ".txt", ".asc", ".sig")


def get(url):
    req = urllib.request.Request(url, headers={
        "Accept": "application/vnd.github+json",
        "User-Agent": "monolithub-catalog",
    })
    token = os.environ.get("GITHUB_TOKEN")
    if token:
        req.add_header("Authorization", "Bearer " + token)
    with urllib.request.urlopen(req, timeout=30) as r:
        return json.load(r)


def releases_of(repo, limit):
    """The repository's releases, newest first, drafts and prereleases left out."""
    try:
        raw = get(f"{API}/repos/{repo}/releases?per_page=30")
    except urllib.error.HTTPError as e:
        print(f"  {repo}: GitHub answered {e.code} - no releases taken", file=sys.stderr)
        return []
    out = [r for r in raw if not r.get("draft") and not r.get("prerelease")]
    out.sort(key=lambda r: r.get("published_at") or "", reverse=True)
    return out[:limit]


def files_of(release, wanted):
    """{system: {name, url}} - the first asset whose name ends in one of the system's endings."""
    files = {}
    for system, endings in wanted.items():
        for ending in endings:
            for a in release.get("assets", []):
                if a["name"].endswith(ending):
                    files[system] = {"name": a["name"], "url": a["browser_download_url"]}
                    break
            if system in files:
                break
    return files


def downloads_of(releases):
    """Every download of every asset anyone installs, over all the releases read."""
    n = 0
    for r in releases:
        for a in r.get("assets", []):
            if not a["name"].endswith(SKIP_ASSETS):
                n += a.get("download_count", 0)
    return n


def entry(item, limit):
    """One plugin or tool for hub.json: what catalog.json says, plus what the releases say."""
    out = {k: v for k, v in item.items() if k not in ("repo", "assets") and not k.startswith("_")}
    repo = item.get("repo")
    wanted = item.get("assets", {})
    if not repo:
        return out                        # (a "web" entry has no release of its own)

    releases = releases_of(repo, limit)
    out["page"] = f"https://github.com/{repo}/releases"
    if not releases:
        print(f"  {item['id']}: no release yet")
        return out

    newest = releases[0]
    out["version"] = newest["tag_name"].lstrip("vV")
    out["date"] = newest.get("published_at") or ""
    out["notes"] = (newest.get("body") or "").strip()
    out["downloads"] = downloads_of(releases)
    out["files"] = files_of(newest, wanted)
    out["releases"] = [{
        "version": r["tag_name"].lstrip("vV"),
        "date": r.get("published_at") or "",
        "notes": (r.get("body") or "").strip(),
    } for r in releases]
    missing = [s for s in wanted if s not in out["files"]]
    print(f"  {item['id']}: v{out['version']}, {out['downloads']} downloads, "
          f"{len(out['files'])} systems" + (f" (no {', '.join(missing)})" if missing else ""))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-c", "--catalog", default="catalog.json")
    ap.add_argument("-o", "--out", default="hub.json")
    ap.add_argument("--releases", type=int, default=10,
                    help="how many releases of each plugin carry their notes into the list")
    args = ap.parse_args()

    with open(args.catalog, encoding="utf-8") as f:
        src = json.load(f)

    print("the hub itself:")
    hub = entry({"id": "MONOLITHUB", **src["hub"]}, 1)
    out = {
        "format": 1,
        "generated": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "hub": {
            "version": hub.get("version", ""),
            "page": hub.get("page", ""),
            "files": hub.get("files", {}),
        },
        "plugins": [],
        "tools": [],
    }
    for key in ("plugins", "tools"):
        if src.get(key):
            print(f"{key}:")
        out[key] = [entry(item, args.releases) for item in src.get(key, [])]

    with open(args.out, "w", encoding="utf-8") as f:
        json.dump(out, f, indent=1, ensure_ascii=False)
        f.write("\n")
    print(f"wrote {args.out}: {len(out['plugins'])} plugins, {len(out['tools'])} tools")


if __name__ == "__main__":
    main()
