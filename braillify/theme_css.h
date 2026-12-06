// theme_css.h
#ifndef THEME_CSS_H
#define THEME_CSS_H
#include <Arduino.h>

const char shared_theme_css[] PROGMEM = R"rawliteral(
:root {
    --bg: #f4f5ff;
    --panel: #ffffff;
    --text: #111827;
    --border: #111827;
    --orange: #ffaa29;
    --orange-dark: #e65100;
    --blue-light: #e3f2fd;
    --blue: #0288d1;
    --green: #2e7d32;
    --green-bg: #e8f5e9;
    --red: #c62828;
    --red-bg: #ffebee;
    --purple: #6a1b9a;
    --purple-bg: #f3e5f5;
    --muted: #57606a;
    --notes-text: #374151;
    --info-bg: #fff3e0;
    --disabled-bg: #e5e7eb;
    --disabled-text: #6b7280;
}

html.dark-mode {
  color-scheme: dark;
    --bg: #121418;
    --panel: #1c1d1f;
    --text: #f1f5f9;
    --border: #505056;
    --orange: #ce8c1a;
    --orange-dark: #fbbf24;
    --blue-light: #1b2737;
    --blue: #38bdf8;
    --green: #4ade80;
    --green-bg: #132e23;
    --red: #f87171;
    --red-bg: #3b181c;
    --purple: #d8b4fe;
    --purple-bg: #2e1049;
    --muted: #94a3b8;
    --notes-text: #cbd5e1;
    --info-bg: #332715;
    --disabled-bg: #334155;
    --disabled-text: #94a3b8;
}
)rawliteral";
#endif