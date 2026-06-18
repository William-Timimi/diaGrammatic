#!/usr/bin/env python3
"""Generate the initial set of local tech-stack logo assets (PRD Section 3).

These are ORIGINAL placeholder badge logos generated from
``assets/tech_manifest.json`` — NOT third-party brand artwork. Real brand
logos carry trademark/usage restrictions distinct from open-source code
licenses (see ``README.md``), so until vetted assets are dropped in, this
script produces a clean, license-free initial set so every manifest entry has
a local ``.svg`` to render on the canvas and in the toolbar.

Each badge is a rounded square tinted by the technology's category, with a
short abbreviation of the technology name centred on it. Output is fully
deterministic, so re-running overwrites the same files identically.

Usage (from the repository root)::

    python assets/tech_logos/generate_placeholder_logos.py

It writes one file per unique ``logo`` path listed in the manifest. Some
technologies intentionally share a logo file (e.g. the Mobile and Languages
"Kotlin" entries), so the count of files is the number of distinct paths.
"""

import json
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, os.pardir, os.pardir))
MANIFEST = os.path.join(ROOT, "assets", "tech_manifest.json")

# Stable, distinct-ish colour per category so the badges are visually grouped.
CATEGORY_COLORS = {
    "Frontend libraries/frameworks": "#2563EB",
    "Backend libraries/frameworks": "#059669",
    "Mobile": "#7C3AED",
    "Tooling": "#0891B2",
    "AWS": "#D97706",
    "Languages": "#DC2626",
    "Databases": "#4338CA",
    "Load balancers": "#0D9488",
    "Version managers": "#9333EA",
    "DevOps / CI": "#E11D48",
    "Testing": "#16A34A",
    "Package managers": "#CA8A04",
    "Operating systems": "#475569",
}
DEFAULT_COLOR = "#64748B"


def abbreviate(name: str) -> str:
    """Return a short (<=4 char) label for a technology name.

    Multi-word names use their word initials (e.g. "Spring Boot" -> "SB",
    "AWS Lambda" -> "AL"); single tokens use their first few characters with
    the original casing preserved where it is meaningful (e.g. "npm", "C++").
    """
    cleaned = name.strip()
    # Keep short symbolic names verbatim (C, C++, C#, Go, iOS, npm, ...).
    if len(cleaned) <= 4:
        return cleaned
    words = re.split(r"[\s./]+", cleaned)
    words = [w for w in words if w]
    if len(words) >= 2:
        return "".join(w[0] for w in words[:4]).upper()
    return cleaned[:3]


def escape(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
    )


def svg_for(name: str, category: str) -> str:
    color = CATEGORY_COLORS.get(category, DEFAULT_COLOR)
    label = escape(abbreviate(name))
    # Shrink the font a little for longer labels so they fit the badge.
    font_size = 26 if len(label) <= 2 else (22 if len(label) == 3 else 18)
    return (
        '<svg xmlns="http://www.w3.org/2000/svg" width="64" height="64" '
        'viewBox="0 0 64 64" role="img" aria-label="{full}">\n'
        '  <rect x="2" y="2" width="60" height="60" rx="12" ry="12" '
        'fill="{color}"/>\n'
        '  <text x="32" y="32" fill="#FFFFFF" font-family="Segoe UI, Arial, '
        'sans-serif" font-size="{fs}" font-weight="600" text-anchor="middle" '
        'dominant-baseline="central">{label}</text>\n'
        '</svg>\n'
    ).format(full=escape(name), color=color, fs=font_size, label=label)


def main() -> None:
    with open(MANIFEST, "r", encoding="utf-8") as fh:
        manifest = json.load(fh)

    written = 0
    seen = set()
    for entry in manifest["technologies"]:
        logo = entry.get("logo")
        if not logo or logo in seen:
            continue
        seen.add(logo)
        path = os.path.join(ROOT, logo)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(svg_for(entry["name"], entry["category"]))
        written += 1

    print("Wrote {} placeholder logo(s) to assets/tech_logos/".format(written))


if __name__ == "__main__":
    main()
