import time, re
from pathlib import Path

base = Path(__file__).parent
html_path = base / "index.html"
header_path = base / "web_pages.h"

last_mtime = 0
print(f"Watching {html_path.name} -> {header_path.name} ...")

while True:
    try:
        mtime = html_path.stat().st_mtime
        if mtime != last_mtime:
            last_mtime = mtime
            html = html_path.read_text(encoding="utf-8")

            html_cpp = re.sub(
                r'(?:[ \t]*<link[^>]+rel=["\'](?:shortcut icon|icon|apple-touch-icon)["\'][^>]*>\s*)+',
                '\n  )rawliteral" BRAILLIFY_FAVICON_TAGS R"rawliteral(\n  ',
                html,
                count=1,
                flags=re.IGNORECASE,
            )

            guard = header_path.stem.upper() + "_H"
            header = (
                f"#ifndef {guard}\n"
                f"#define {guard}\n\n"
                "#include <Arduino.h>\n"
                '#include "braillify_icon.h"\n\n'
                'const char index_html[] PROGMEM = R"rawliteral(\n'
                + html_cpp
                + '\n)rawliteral";\n\n'
                f"#endif // {guard}\n"
            )
            header_path.write_text(header, encoding="utf-8")
            size_bytes = len(html.encode("utf-8"))
            print(
                f"[{time.strftime('%H:%M:%S')}] Updated {header_path.name} "
                f"({size_bytes:,} bytes / {size_bytes / (1024 * 1024):.3f} MB)"
            )
    except Exception as e:
        print("Error:", e)
    time.sleep(0.4)