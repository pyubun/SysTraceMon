#!/usr/bin/env python3
"""
Generate src/embed_index.h from web/index.html.

Inlines web/style.css and web/app.js into the HTML before embedding,
so the final exe serves a single self-contained page.

Usage: python scripts/embed_index.py
"""

import os
import re

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.dirname(SCRIPT_DIR)
INPUT_FILE = os.path.join(PROJECT_DIR, "web", "index.html")
CSS_FILE = os.path.join(PROJECT_DIR, "web", "style.css")
JS_FILE = os.path.join(PROJECT_DIR, "web", "app.js")
HA_JS = os.path.join(PROJECT_DIR, "web", "ha.js")
OUTPUT_FILE = os.path.join(PROJECT_DIR, "src", "embed_index.h")
HISTORY_HTML = os.path.join(PROJECT_DIR, "web", "history.html")
HISTORY_JS = os.path.join(PROJECT_DIR, "web", "history.js")
HISTORY_OUTPUT = os.path.join(PROJECT_DIR, "src", "embed_history.h")

HEADER = """// embed_index.h - Auto-generated from web/index.html by scripts/embed_index.py
// DO NOT EDIT MANUALLY - modify web/index.html, style.css, app.js instead and re-run the script

#pragma once

constexpr const char* INDEX_HTML = R"rawliteral("""

FOOTER = """)rawliteral";
"""


def main():
    with open(INPUT_FILE, "r", encoding="utf-8") as f:
        html = f.read()

    if os.path.exists(CSS_FILE):
        with open(CSS_FILE, "r", encoding="utf-8") as f:
            css = f.read()
        html = re.sub(
            r'<link\s+rel="stylesheet"\s+href="style\.css"\s*>',
            lambda m: "<style>\n" + css + "\n</style>",
            html,
        )

    if os.path.exists(JS_FILE):
        with open(JS_FILE, "r", encoding="utf-8") as f:
            js = f.read()
        html = re.sub(
            r'<script\s+src="app\.js"\s*></script>',
            lambda m: "<script>\n" + js + "\n</script>",
            html,
        )

    if os.path.exists(HA_JS):
        with open(HA_JS, "r", encoding="utf-8") as f:
            ha_js = f.read()
        html = re.sub(
            r'<script\s+src="ha\.js"\s*></script>',
            lambda m: "<script>\n" + ha_js + "\n</script>",
            html,
        )

    output = HEADER + html + FOOTER

    os.makedirs(os.path.dirname(OUTPUT_FILE), exist_ok=True)
    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        f.write(output)

    print(f"Generated {OUTPUT_FILE} from {INPUT_FILE} ({len(html)} bytes)")

    # History page: reuse style.css, inline history.js, emit embed_history.h.
    if os.path.exists(HISTORY_HTML):
        with open(HISTORY_HTML, "r", encoding="utf-8") as f:
            hhtml = f.read()
        if os.path.exists(CSS_FILE):
            hhtml = re.sub(
                r'<link\s+rel="stylesheet"\s+href="style\.css"\s*>',
                lambda m: "<style>\n" + css + "\n</style>",
                hhtml,
            )
        if os.path.exists(HISTORY_JS):
            with open(HISTORY_JS, "r", encoding="utf-8") as f:
                hjs = f.read()
            hhtml = re.sub(
                r'<script\s+src="history\.js"\s*></script>',
                lambda m: "<script>\n" + hjs + "\n</script>",
                hhtml,
            )
        hist_header = (
            "// embed_history.h - Auto-generated from web/history.html by scripts/embed_index.py\n"
            "// DO NOT EDIT MANUALLY\n\n#pragma once\n\n"
            'constexpr const char* HISTORY_HTML = R"rawliteral('
        )
        hist_out = hist_header + hhtml + """)rawliteral";\n"""
        with open(HISTORY_OUTPUT, "w", encoding="utf-8") as f:
            f.write(hist_out)
        print(f"Generated {HISTORY_OUTPUT} from {HISTORY_HTML} ({len(hhtml)} bytes)")


if __name__ == "__main__":
    main()
