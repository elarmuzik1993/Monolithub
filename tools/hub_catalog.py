#!/usr/bin/env python3
"""Writes hub.json - the list MONOLITHUB reads - from catalog.json and the GitHub releases.

    python3 tools/hub_catalog.py [-o hub.json] [--releases 10]

catalog.json holds what a human writes (the name, the text, the picture, the section). Everything that
changes with a release - the newest version, its date, the notes, the downloads and how often they were
fetched - is read here from the GitHub releases API, so a release of a plugin shows up in the hub without
anyone editing a file. The workflow .github/workflows/hub-catalog.yml runs this and commits the result.

GITHUB_TOKEN in the environment is used when it is there (60 calls an hour without one, 5000 with).

A plugin that is also downloaded from a website names it in catalog.json as "site_downloads": an address
that answers {"download_count": n}. That n is added to the GitHub downloads, so the hub shows one total.
If the site does not answer, the total from the last hub.json is kept when it is higher, so an outage
never makes the number drop.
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


def site_downloads_of(url, fetch=None):
    """The website's own download count, or None when it cannot be had. Never sends the GitHub token."""
    try:
        if fetch:
            data = fetch(url)
        else:
            req = urllib.request.Request(url, headers={
                "Accept": "application/json",
                "User-Agent": "monolithub-catalog",
            })
            with urllib.request.urlopen(req, timeout=30) as r:
                data = json.load(r)
    except (OSError, ValueError) as e:
        print(f"  {url}: no answer ({e}) - site downloads not added", file=sys.stderr)
        return None
    n = data.get("download_count") if isinstance(data, dict) else None
    if not isinstance(n, int) or isinstance(n, bool) or n < 0:
        print(f"  {url}: no download_count in the answer - site downloads not added", file=sys.stderr)
        return None
    return n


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


def total_downloads(github, site, previous):
    """GitHub's count plus the site's. Without the site's, the last total if it is higher."""
    if site is not None:
        return github + site
    return max(github, previous or 0)


def entry(item, limit, previous=None):
    """One plugin or tool for hub.json: what catalog.json says, plus what the releases say.
    previous is this item as the last hub.json had it, or None."""
    out = {k: v for k, v in item.items()
           if k not in ("repo", "assets", "site_downloads") and not k.startswith("_")}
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
    if item.get("site_downloads"):
        site = site_downloads_of(item["site_downloads"])
        github = out["downloads"]
        out["downloads"] = total_downloads(github, site, (previous or {}).get("downloads"))
        print(f"  {item['id']}: {github} from GitHub + "
              + (f"{site} from the site" if site is not None else "the site unknown, kept the last total"))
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
    last = {}
    try:
        with open(args.out, encoding="utf-8") as f:
            old = json.load(f)
        last = {p["id"]: p for key in ("plugins", "tools") for p in old.get(key, [])}
    except (OSError, ValueError, KeyError, TypeError):
        pass                              # (no last list: nothing to keep)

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
        out[key] = [entry(item, args.releases, last.get(item["id"])) for item in src.get(key, [])]

    with open(args.out, "w", encoding="utf-8") as f:
        json.dump(out, f, indent=1, ensure_ascii=False)
        f.write("\n")
    print(f"wrote {args.out}: {len(out['plugins'])} plugins, {len(out['tools'])} tools")


if __name__ == "__main__":
    main()
