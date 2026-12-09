"""Tests for hub_catalog.py's download count. No network: the site's answer is handed in.

    python3 tools/test_hub_catalog.py
"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hub_catalog as hc  # noqa: E402


def answer(data):
    return lambda url: data


def fails(exc):
    def fetch(url):
        raise exc
    return fetch


class SiteDownloads(unittest.TestCase):
    def setUp(self):
        self._stderr, sys.stderr = sys.stderr, open(os.devnull, "w")

    def tearDown(self):
        sys.stderr.close()
        sys.stderr = self._stderr

    def test_reads_the_count(self):
        self.assertEqual(hc.site_downloads_of("u", answer({"builds": [], "download_count": 42})), 42)

    def test_zero_is_a_count(self):
        self.assertEqual(hc.site_downloads_of("u", answer({"download_count": 0})), 0)

    def test_unknown_when_the_site_does_not_say(self):
        for data in ({"download_count": None}, {"builds": []}, {"download_count": "7"},
                     {"download_count": -1}, {"download_count": True}, [], "x"):
            self.assertIsNone(hc.site_downloads_of("u", answer(data)), data)

    def test_unknown_when_the_site_does_not_answer(self):
        self.assertIsNone(hc.site_downloads_of("u", fails(OSError("down"))))
        self.assertIsNone(hc.site_downloads_of("u", fails(ValueError("not json"))))


class Total(unittest.TestCase):
    def test_adds_the_site(self):
        self.assertEqual(hc.total_downloads(185, 40, 100), 225)

    def test_without_the_site_keeps_a_higher_last_total(self):
        self.assertEqual(hc.total_downloads(185, None, 225), 225)

    def test_without_the_site_takes_github_when_it_has_grown_past_it(self):
        self.assertEqual(hc.total_downloads(300, None, 225), 300)

    def test_without_the_site_or_a_last_total(self):
        self.assertEqual(hc.total_downloads(185, None, None), 185)


class Entry(unittest.TestCase):
    def test_site_address_stays_out_of_hub_json(self):
        item = {"id": "X", "name": "X", "site_downloads": "https://example.invalid/api"}
        self.assertNotIn("site_downloads", hc.entry(item, 10))


if __name__ == "__main__":
    unittest.main()
