#ifndef WEB_PAGES_H
#define WEB_PAGES_H

#include <Arduino.h>
#include "braillify_icon.h"

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <meta name="theme-color" id="theme-color-meta" content="#f4f5ff">
  <title>Braillify Web Controller</title>

  )rawliteral" BRAILLIFY_FAVICON_TAGS R"rawliteral(
  <style>
    :root {
      color-scheme: light;
      --bg: #f4f5ff;
      --panel: #ffffff;
      --text: #111827;
      --border: #111827;
      --orange: #ffaa29;
      --orange-dark: #e65100;
      --blue-light: #e3f2fd;
      --blue: #0288d1;
      --green: #4caf50;
      --red: #f44336;
      --lcd-bg: #e8f5e9;
      --lcd-text: #1b4332;
    }
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: system-ui, -apple-system, sans-serif; touch-action: manipulation; }
    html, body {
      height: 100%;
      overflow: hidden;
      touch-action: manipulation;
      -webkit-text-size-adjust: 100%;
      overscroll-behavior: none;
    }
    body {
      background: var(--bg);
      color: var(--text);
      display: flex;
      justify-content: center;
      align-items: center;
      height: 100vh;
      height: 100dvh;
      overflow: hidden;
      padding: 15px;
    }
    button, .key-btn, .deck-pill, .slot-pill, .action-btn, .modal-trigger-btn, .wifi-signal-badge { touch-action: manipulation; }
    
    body.modal-open { overflow: hidden !important; height: 100dvh; touch-action: none; }

    .container {
      width: 100%;
      height: 96vh;
      height: 96dvh;
      max-height: 96dvh;
      background: var(--panel);
      border: 3px solid var(--border);
      box-shadow: 6px 6px 0px var(--border);
      border-radius: 12px;
      padding: 20px;
      position: relative;
      display: flex;
      flex-direction: column;
      overflow-y: auto;
      overflow-x: hidden;
      -webkit-overflow-scrolling: touch;
      overscroll-behavior: contain;
    }

    .container > * {
      flex-shrink: 0;
    }
    
    .header { display: flex; justify-content: space-between; align-items: center; border-bottom: 2px dashed var(--border); padding-bottom: 12px; margin-bottom: 16px; }
    .header-title h1 { font-size: 1.5rem; letter-spacing: 1px; color: var(--text); font-weight: 900; font-family: 'Courier New', monospace; }
    .header-title .sub { font-size: 0.7rem; color: var(--orange-dark); font-weight: bold; }
    .header-btns { display: flex; gap: 6px; align-items: center; }

    .modal-trigger-btn { background: #e8f5e9; border: 2px solid var(--border); color: #2e7d32; font-size: 0.75rem; font-weight: bold; padding: 6px 6px; border-radius: 8px; cursor: pointer; display: flex; align-items: center; gap: 4px; box-shadow: 2px 2px 0px var(--border); transition: all .05s; }
    .modal-trigger-btn:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }

    .wifi-signal-badge { display: inline-flex; align-items: center; gap: 4px; background: #ffffff; border: 1.5px solid var(--border); padding: 6px 6px; border-radius: 6px; font-size: 0.75rem; font-weight: 800; color: var(--blue); cursor: pointer; box-shadow: 2px 2px 0px var(--border); transition: all .05s; }
    .wifi-signal-badge:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .signal-icon-symbol { font-size: 0.95rem; line-height: 1; vertical-align: middle; }

    /* Modals */
    .modal-overlay { position: fixed; top: 0; left: 0; width: 100vw; height: 100vh; background: rgba(17,24,39,0.5); backdrop-filter: blur(3px); display: none; justify-content: center; align-items: center; z-index: 999; padding: 15px; overflow-y: auto; -webkit-overflow-scrolling: touch; }
    .modal-overlay.active { display: flex; }
    .modal-content { width: 100%; max-width: 440px; background: #ffffff; border: 3px solid var(--border); border-radius: 12px; box-shadow: 8px 8px 0px var(--border); padding: 20px; position: relative; animation: popIn 0.2s cubic-bezier(0.175, 0.885, 0.32, 1.275); max-height: 85vh; overflow-y: auto; }
    @keyframes popIn { from { transform: scale(0.7); opacity: 0; } to { transform: scale(1); opacity: 1; } }

    .modal-header { display: flex; justify-content: space-between; align-items: center; border-bottom: 2px solid var(--border); padding-bottom: 10px; margin-bottom: 12px; }
    .modal-title { font-size: 1.1rem; font-weight: 900; color: var(--blue); display: flex; align-items: center; gap: 6px; }
    .modal-close-btn { background: none; border: none; font-size: 1.5rem; font-weight: 900; color: var(--text); cursor: pointer; line-height: 1; padding: 0 4px; }

    /* Settings Tab Bar Navigation */
    .settings-tab-nav { display: flex; gap: 4px; border-bottom: 2px solid var(--border); margin-bottom: 16px; padding-bottom: 8px; overflow-x: auto; -webkit-overflow-scrolling: touch; }
    .settings-tab-btn { flex: 1 1 0px; min-width: 0; background: var(--bg); border: 2px solid var(--border); border-radius: 8px; padding: 6px 2px; font-size: 0.65rem; font-weight: 800; color: var(--text); cursor: pointer; display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 2px; box-shadow: 2px 2px 0px var(--border); transition: all 0.05s; white-space: normal; text-align: center; word-break: break-word; line-height: 1.1; }
    .settings-tab-btn:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .settings-tab-btn .tab-icon { font-size: 1rem; line-height: 1; }
    .settings-tab-btn.active { background: var(--blue-light); color: var(--blue); border-color: var(--blue); box-shadow: none; transform: translate(1px, 1px); }

    .settings-tab-pane { display: none; }
    .settings-tab-pane.active { display: block; animation: fadeIn 0.15s ease-in-out; }
    @keyframes fadeIn { from { opacity: 0; transform: translateY(2px); } to { opacity: 1; transform: translateY(0); } }

    /* Setup Wizard Steps */
    .wizard-progress { display: flex; justify-content: center; gap: 6px; margin-bottom: 16px; }
    .wizard-dot { width: 12px; height: 12px; border-radius: 50%; border: 2px solid var(--border); background: #d0d7de; transition: all 0.2s; }
    .wizard-dot.active { background: var(--orange); transform: scale(1.2); }
    .wizard-dot.completed { background: var(--green); }
    .wizard-step { display: none; }
    .wizard-step.active { display: block; }
    .wizard-hero { text-align: center; margin-bottom: 16px; }
    .wizard-hero-icon { font-size: 3rem; margin-bottom: 8px; }
    .wizard-hero h2 { font-size: 1.3rem; font-weight: 900; color: var(--orange-dark); margin-bottom: 6px; }
    .wizard-hero p { font-size: 0.85rem; color: #57606a; line-height: 1.4; font-weight: 600; }
    .wizard-nav { display: flex; justify-content: space-between; gap: 10px; margin-top: 20px; border-top: 2px dashed var(--border); padding-top: 14px; }
    .wizard-btn { flex: 1; padding: 10px; border: 2px solid var(--border); border-radius: 8px; font-weight: 800; font-size: 0.85rem; cursor: pointer; box-shadow: 2px 2px 0px var(--border); transition: all 0.05s; text-align: center; }
    .wizard-btn:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .wizard-btn.primary { background: #e8f5e9; color: #2e7d32; }
    .wizard-btn.secondary { background: var(--bg); color: var(--text); }

    .key-guide-grid { display: grid; grid-template-columns: repeat(2, 1fr); gap: 8px; margin-top: 10px; }
    .key-guide-item { background: var(--bg); border: 2px solid var(--border); border-radius: 8px; padding: 8px; display: flex; align-items: center; gap: 8px; font-size: 0.78rem; font-weight: 700; }
    .key-guide-badge { background: var(--orange); color: white; padding: 4px 8px; border-radius: 6px; font-weight: 900; font-family: 'Courier New', monospace; }

    .fc-scores { display: flex; gap: 10px; font-size: 0.8rem; font-weight: 800; font-family: 'Courier New', monospace; margin-bottom: 14px; justify-content: center; }
    .fc-score-badge { background: var(--blue-light); border: 2px solid var(--border); padding: 4px 10px; border-radius: 6px; }
    .fc-card-display { display: flex; flex-direction: column; align-items: center; background: var(--bg); border: 2px solid var(--border); border-radius: 10px; padding: 16px; margin-bottom: 14px; text-align: center; }
    .fc-target-label { font-size: 0.75rem; font-weight: 800; color: #57606a; margin-bottom: 4px; }
    .fc-target-char { font-size: 3.5rem; font-weight: 900; color: var(--orange-dark); font-family: 'Courier New', monospace; line-height: 1; }
    .fc-trigger-info { font-size: 0.78rem; font-weight: 800; color: var(--blue); margin-top: 6px; background: #ffffff; padding: 4px 8px; border: 1.5px solid var(--border); border-radius: 6px; display: inline-block; }
    .fc-hint-box { margin-top: 8px; font-size: 0.9rem; font-weight: bold; color: var(--text); display: none; }
    .fc-hint-braille { font-size: 2rem; line-height: 1; color: var(--blue); vertical-align: middle; }
    .fc-status-msg { font-size: 0.95rem; font-weight: 900; text-align: center; min-height: 1.4em; margin-bottom: 14px; }
    .fc-status-msg.correct { color: var(--green); }
    .fc-status-msg.wrong { color: var(--red); }
    .fc-actions { display: flex; gap: 8px; }
    .fc-btn { flex: 1; background: #fff3e0; border: 2px solid var(--border); color: var(--orange-dark); font-size: 0.8rem; font-weight: 800; padding: 8px; border-radius: 6px; cursor: pointer; box-shadow: 2px 2px 0px var(--border); text-align: center; transition: all .05s; }
    .fc-btn:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .fc-dot-grid { display: grid; grid-template-columns: repeat(2, 34px); grid-gap: 10px; background: #ffffff; border: 2px solid var(--border); padding: 10px 14px; border-radius: 8px; margin-top: 12px; }
    .fc-dot-btn { width: 34px; height: 34px; border-radius: 50%; background: #d0d7de; border: 2px solid var(--border); font-size: 0.75rem; font-weight: 900; color: var(--text); cursor: pointer; display: flex; align-items: center; justify-content: center; transition: all 0.1s; }
    .fc-dot-btn.active { background: var(--green); color: #ffffff; box-shadow: 0 0 6px rgba(76,175,80,0.6); }

    .wifi-list { max-height: 140px; overflow-y: auto; border: 2px solid var(--border); border-radius: 8px; margin-bottom: 12px; background: var(--bg); }
    .wifi-item { padding: 8px 12px; border-bottom: 1px solid #d0d7de; display: flex; justify-content: space-between; align-items: center; cursor: pointer; font-weight: 700; font-size: 0.85rem; }
    .wifi-item:last-child { border-bottom: none; }
    .wifi-item:hover { background: var(--blue-light); }
    .wifi-rssi { font-size: 0.75rem; color: #57606a; font-family: 'Courier New', monospace; }
    .wifi-input-group { display: flex; flex-direction: column; gap: 8px; margin-bottom: 14px; }
    .wifi-input { width: 100%; padding: 8px 10px; border: 2px solid var(--border); border-radius: 6px; font-size: 16px; font-weight: 600; }
    .wifi-status-info { font-size: 0.75rem; font-weight: bold; color: var(--orange-dark); margin-bottom: 10px; text-align: center; }

    .password-wrap { position: relative; display: flex; align-items: center; width: 100%; }
    .password-wrap .wifi-input { padding-right: 40px; }
    .eye-toggle-btn { position: absolute; right: 8px; background: none; border: none; color: #57606a; cursor: pointer; display: flex; align-items: center; justify-content: center; padding: 4px; border-radius: 4px; line-height: 1; }
    .eye-toggle-btn:hover,
    .eye-toggle-btn:focus { color: var(--text); background: var(--bg); }
    .eye-toggle-btn svg { width: 18px; height: 18px; fill: currentColor; pointer-events: none; }
    .pin-eye-btn {
      width: 42px;
      height: 50px;
      background: var(--bg);
      border: 2px solid var(--border);
      border-radius: 6px;
      color: var(--text);
      cursor: pointer;
      display: flex;
      align-items: center;
      justify-content: center;
      box-shadow: 2px 2px 0px var(--border);
      transition: all 0.05s; }
    .pin-eye-btn:active { transform: translate(1px, 1px); box-shadow: none; }
    .pin-eye-btn svg { width: 20px; height: 20px; fill: currentColor; pointer-events: none; }

    .setting-group { margin-bottom: 16px; }
    .setting-header { display: flex; justify-content: space-between; font-size: 0.85rem; font-weight: 800; margin-bottom: 6px; color: var(--text); }
    .setting-slider { width: 100%; accent-color: var(--orange-dark); cursor: pointer; height: 8px; }
    .setting-select { width: 100%; padding: 8px 10px; border: 2px solid var(--border); border-radius: 6px; font-size: 16px; font-weight: bold; background: #fff; }

    .camera-box { width: 100%; height: 210px; background: #000; border: 2px solid var(--border); border-radius: 8px; margin-bottom: 12px; overflow: hidden; position: relative; display: flex; justify-content: center; align-items: center; }
    .camera-video { width: 100%; height: 100%; object-fit: cover; }
    .ocr-status { font-size: 0.8rem; font-weight: bold; color: var(--blue); text-align: center; margin-bottom: 10px; min-height: 1.2em; }
    .section-header { display: flex; justify-content: space-between; align-items: center; margin-bottom: 6px; }
    .section-title { font-size: 0.8rem; color: var(--orange-dark); font-weight: bold; text-transform: uppercase; }
    .action-btn-group { display: flex; gap: 6px; }
    .action-btn { background: #fff3e0; border: 2px solid var(--border); color: var(--orange-dark); font-size: 0.75rem; font-weight: bold; padding: 4px 10px; border-radius: 6px; cursor: pointer; display: flex; align-items: center; gap: 4px; box-shadow: 1px 2px 0px var(--border); transition: all .05s; }
    .action-btn:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .action-btn svg { width: 14px; height: 14px; fill: currentColor; }

    #lcd-line0, #lcd-line1 {
      display: grid;
      grid-template-columns: repeat(16, 1.15ch);
      letter-spacing: 0;
      white-space: pre;
    }
    #lcd-line0 span, #lcd-line1 span {
      display: inline-block;
      text-align: center;
      width: 1.15ch;
    }

    /* RESIZABLE VIEWER SHELL + NATIVE SCROLL + CARET HANDLES */
    .full-text-section {
      flex: 1 0 auto;
      margin-bottom: 10px;
      display: flex;
      flex-direction: column;
    }

    .viewer-shell {
      flex: 1 0 auto;
      position: relative;
      border: 2px solid var(--border);
      border-radius: 8px;
      background: #ffffff;
      overflow: hidden;
      display: flex;
      flex-direction: column;
      box-shadow: inset 0 0 4px rgba(0,0,0,0.06);
    }

    .full-text-box {
      flex: 1 1 auto;
      position: relative;
      background: #ffffff;
      padding: 5px 8px;
      min-height: 60px;
      overflow-y: auto;
      overflow-x: hidden;
      -webkit-overflow-scrolling: touch;
      touch-action: pan-y;
      display: flex;
      flex-wrap: wrap;
      align-content: flex-start;
      gap: 2px;
      user-select: none;
      -webkit-user-select: none;
    }

    /* Slide-to-Resize Handle Bar */
    .viewer-resizer {
      flex-shrink: 0;
      height: 20px;
      background: var(--bg);
      border-top: 2px solid var(--border);
      display: flex;
      align-items: center;
      justify-content: center;
      cursor: ns-resize;
      touch-action: none;
      user-select: none;
    }
    .viewer-resizer:active { background: var(--blue-light); }
    .viewer-resizer-pill { width: 38px; height: 4px; border-radius: 999px; background: var(--border); opacity: 0.55; }
    .char-pair { display: inline-flex; flex-direction: column; align-items: center; justify-content: center; cursor: pointer; padding: 2px 4px; border-radius: 4px; user-select: none; min-width: 18px; transition: background 0.1s; position: relative; }
    .char-pair:hover { background: var(--blue-light); }
    .char-pair.selected { background: #bbdefb !important; color: #0d47a1 !important; box-shadow: inset 0 0 0 1px var(--blue); border-radius: 3px; }
    .char-pair.cursor-here { background: var(--orange); color: #ffffff; font-weight: bold; animation: blink 1s infinite; }
    .char-pair.tts-speaking { background: #fff59d !important; color: #111827 !important; box-shadow: inset 0 -2.5px 0 var(--orange-dark); border-radius: 4px; }
    .char-pair.is-trigger { border: 1px dashed #cbd5e1; border-radius: 6px; padding: 2px 3px;}
    .char-pair.is-trigger .top-char { font-family: system-ui, -apple-system, sans-serif; font-size: 0.56rem;
      font-weight: 900;
      letter-spacing: 0.3px;
      padding: 2px 4px;
      border-radius: 4px;
      line-height: 1;
      margin-top: 1px;
      margin-bottom: 1px;
      text-transform: uppercase;
    }
    .char-pair.trig-cap .top-char  { background: #fff3e0; color: #e65100; border: 1px solid #ffb74d; }
    .char-pair.trig-num .top-char  { background: #e3f2fd; color: #0277bd; border: 1px solid #64b5f6; }
    .char-pair.trig-spec .top-char { background: #f3e5f5; color: #6a1b9a; border: 1px solid #ba68c8; }
    .char-pair.trig-text .top-char { background: #e8f5e9; color: #2e7d32; border: 1px solid #81c784; }
    .char-pair.is-trigger.cursor-here {
      background: var(--orange);
      border-color: var(--border);
    }
    @keyframes blink { 0%, 100% { opacity: 1; } 50% { opacity: 0.4; } }
    .char-pair .top-char { font-size: 1.1rem; font-weight: 900; font-family: 'Courier New', monospace; line-height: 1; pointer-events: none; }
    .char-pair .sub-braille { font-size: 0.85rem; line-height: 1; margin-top: 2px; opacity: 0.85; font-family: sans-serif; pointer-events: none; }

    .sel-handle { position: absolute; width: 20px; height: 20px; background: var(--blue); border: 2px solid var(--border); box-shadow: 0 2px 6px rgba(0,0,0,0.28); z-index: 25; display: none; touch-action: none; cursor: grab; transition: background 0.1s; }
    .sel-handle:active, .sel-handle.dragging { cursor: grabbing; background: var(--orange) !important; }
    .sel-handle.start-handle { border-radius: 50% 0 50% 50%; transform: translate(-80%, -1px) rotate(45deg); }
    .sel-handle.end-handle { border-radius: 0 50% 50% 50%; transform: translate(-20%, -1px) rotate(-45deg); }

    .selection-toolbar { display: none; margin-top: 8px; background: #e3f2fd; border: 2px solid var(--border); padding: 6px 10px; border-radius: 8px; justify-content: space-between; align-items: center; font-size: 0.75rem; font-weight: bold; }
    .selection-toolbar.active { display: flex; }

    .lcd-frame { background: var(--lcd-bg); border: 3px solid var(--border); border-radius: 8px; padding: 12px 14px; margin-bottom: 10px; margin-top: 10px; box-shadow: inset 0 0 5px rgba(0,0,0,0.08); position: relative; }
    .lcd-line { font-size: 1.2rem; color: var(--lcd-text); letter-spacing: 2px; white-space: pre; font-weight: bold; font-family: 'Courier New', monospace; min-height: 1.4em; }

    .status-card { display: flex; align-items: center; justify-content: space-between; background: var(--blue-light); border: 2px solid var(--border); padding: 14px 14px; border-radius: 8px; margin-bottom: 10px; }
    .cell-preview-box { display: flex; align-items: center; gap: 16px; }
    .braille-pattern-cell { display: grid; grid-template-columns: repeat(2, 16px); grid-gap: 8px; background: #ffffff; border: 2px solid var(--border); padding: 8px; border-radius: 6px; }
    .v-dot { width: 16px; height: 16px; border-radius: 50%; background: #d0d7de; border: 1.5px solid var(--border); transition: all .15s; }
    .v-dot.active { background: var(--green); box-shadow: 0 0 6px rgba(76,175,80,0.6); }

    .char-output-box { display: flex; flex-direction: column; align-items: flex-start; }
    .char-label { font-size: 0.7rem; font-weight: bold; color: var(--text); text-transform: uppercase; letter-spacing: 1px; }
    .char-val { font-size: 1.8rem; font-weight: 900; color: var(--orange-dark); font-family: 'Courier New', monospace; }
    .bit-badge { display: flex; flex-direction: column; align-items: flex-end; font-size: 0.75rem; font-weight: bold; font-family: 'Courier New', monospace; }
    .bit-badge span { color: var(--blue); }

    /* SLIDABLE DECK NAVIGATION & VIEWPORT */
    .deck-nav-bar { display: flex; align-items: center; gap: 4px; margin-bottom: 10px; }
    .deck-arrow-btn { background: #ffffff; border: 2px solid var(--border); border-radius: 8px; padding: 6px 8px; font-weight: 900; font-size: 0.8rem; cursor: pointer; box-shadow: 1px 2px 0px var(--border); }
    .deck-arrow-btn:active { transform: translate(1px, 1px); box-shadow: none; }
    .deck-pills { display: flex; flex: 1; gap: 4px; }
    .deck-pill { flex: 1; background: var(--bg); border: 2px solid var(--border); border-radius: 8px; padding: 6px 2px; font-size: 0.7rem; font-weight: 800; cursor: pointer; text-align: center; transition: all 0.1s; white-space: nowrap; }
    .deck-pill.active { background: var(--orange); color: #ffffff; border-color: var(--border); box-shadow: 1px 2px 0px var(--border); }

    .keypad-carousel {
      position: relative;
      display: flex;
      gap: 8px;
      overflow-x: auto;
      scroll-snap-type: x mandatory;
      scroll-behavior: smooth;
      scrollbar-width: none;
      -ms-overflow-style: none;
      border-radius: 8px;
      touch-action: pan-x;
    }
    .keypad-carousel::-webkit-scrollbar { display: none; }
    .keypad-page {
      flex: 0 0 100%;
      width: 100%;
      scroll-snap-align: start;
      scroll-snap-stop: always;
      padding: 2px 3px 4px 2px;
    }

    .keypad-grid { display: grid; grid-template-columns: repeat(4, 1fr); gap: 8px; }
    .key-btn { background: #ffffff; border: 2px solid var(--border); color: var(--text); height: 58px; display: flex; flex-direction: column; align-items: center; justify-content: center; border-radius: 8px; cursor: pointer; box-shadow: 2px 3px 0px var(--border); transition: all .05s; user-select: none; -webkit-touch-callout: none; padding: 2px; text-align: center; }
    .key-btn:active { transform: translate(2px, 2px); box-shadow: 0px 0px 0px var(--border); background: var(--blue-light); }
    .key-btn.cmd { background: #fff3e0; border-color: var(--border); color: var(--orange-dark); }
    .key-btn.cmd:active { background: var(--orange); color: #ffffff; }
    .key-btn.blue-btn, .fc-btn.blue-btn, .btn-update.blue-btn, .action-btn.blue-btn { background: var(--blue-light); color: var(--blue); }
    .key-btn.green-btn, .fc-btn.green-btn, .btn-update.green-btn, .action-btn.green-btn { background: #e8f5e9; color: #2e7d32; }
    .key-btn.yellow-btn, .fc-btn.yellow-btn, .btn-update.yellow-btn, .action-btn.yellow-btn { background: #fffde0; color: #928800; }
    .key-btn.red-btn, .fc-btn.red-btn, .btn-update.red-btn, .action-btn.red-btn { background: #ffebee; color: #c62828; }
    .key-btn.swipe-lit {
      background: #c8e6c9 !important;
      border-color: var(--green) !important;
      color: #1b5e20 !important;
      transform: translate(2px, 2px);
      box-shadow: 0px 0px 0px var(--border);
    }
    .key-btn svg { width: 20px; height: 20px; fill: currentColor; }
    .key-label { font-size: 0.63rem; font-weight: 800; margin-top: 2px; font-family: 'Courier New', monospace; line-height: 1.05; }
    .dot-key-num { font-size: 1.1rem; font-weight: 900; font-family: 'Courier New', monospace; }
    .dot-key-sub { font-size: 0.6rem; color: #57606a; font-weight: 700; }

    .retry-pill {background: #ffffff; border: 1.5px solid var(--border); border-radius: 999px; padding: 2px 8px; font-size: 0.7rem; font-weight: 800; color: var(--text); cursor: pointer;}

    /* Deck Sub-Controls */
    .deck-inline-bar { display: flex; align-items: stretch; gap: 6px; margin-top: 8px; width: 100%; max-width: 100%; min-width: 0; padding-right: 2px; padding-bottom: 2px; }
    .deck-inline-input { flex: 1 1 0%; min-width: 0; width: 100%; padding: 8px 10px; border: 2px solid var(--border); border-radius: 8px; font-size: 16px; font-weight: 700;}
    .deck-inline-send { flex: 0 0 auto; background: #e8f5e9; border: 2px solid var(--border); color: #2e7d32; font-weight: 800; font-size: 0.78rem; padding: 0 12px; border-radius: 8px; cursor: pointer; box-shadow: 2px 2px 0px var(--border); white-space: nowrap; }
    .deck-inline-send:active { transform: translate(1px, 1px); box-shadow: none; }

    .slot-selector-row { display: flex; gap: 6px; margin-bottom: 8px; }
    .slot-pill { flex: 1; padding: 6px; border: 2px solid var(--border); border-radius: 8px; background: var(--bg); font-weight: 800; font-size: 0.75rem; cursor: pointer; text-align: center; }
    .slot-pill.active { background: var(--blue); color: #ffffff; }

    .footer { text-align: center; font-size: .7rem; font-weight: bold; color: #57606a; margin-top: 14px; border-top: 2px solid var(--border); padding-top: 8px; }

    .ota-section { text-align: center; }
    .btn-update { width: 100%; background: #e8f5e9; border: 2px solid var(--border); color: #2e7d32; font-size: 0.85rem; font-weight: 800; padding: 10px; border-radius: 8px; cursor: pointer; box-shadow: 2px 2px 0px var(--border); transition: all .05s; display: flex; align-items: center; justify-content: center; gap: 6px; }
    .btn-update:active { transform: translate(1px, 1px); box-shadow: 0px 0px 0px var(--border); }
    .btn-update:disabled { opacity: 0.6; cursor: not-allowed; background: #d0d7de; color: #57606a; }
    #ota-status { font-size: 0.75rem; font-weight: bold; color: var(--orange-dark); margin-top: 6px; min-height: 1.2em; }

    .reconnect-dot { width: 9px; height: 9px; border-radius: 50%; background: #e65100; display: inline-block; animation: pulseDisconnect 1.1s infinite ease-in-out; }

    @keyframes pulseDisconnect {
      0%, 100% { transform: scale(0.85); opacity: 0.45; }
      50% { transform: scale(1.2); opacity: 1; }
    }

    .settings-display-row { display: flex; gap: 8px; margin-top: 10px; }
    .btn-update svg { width: 18px; height: 18px; fill: currentColor; flex-shrink: 0; }

    .header-icon-btn {
      background: var(--panel);
      color: var(--text);
      padding: 6px 8px;
      min-width: 32px;
      justify-content: center;
    }
    .header-icon-btn svg {
      width: 21px;
      height: 21px;
      fill: currentColor;
    }

    .logs-box { width: 100%; height: 260px; max-height: 52vh; background: #0f172a; color: #e2e8f0; border: 2px solid var(--border); border-radius: 8px; padding: 10px; font-family: 'Courier New', monospace; font-size: 0.74rem; line-height: 1.4; overflow-y: auto; overflow-x: auto; white-space: pre-wrap; word-break: break-word; margin-bottom: 10px; user-select: text; -webkit-user-select: text; }
    .logs-toolbar { display: flex; justify-content: space-between; align-items: center; font-size: 0.75rem; font-weight: 800; margin-bottom: 8px; color: var(--text); }

    @media (max-width: 400px) {
      .header-title h1 { font-size: 1.25rem; }
      .header-btns { gap: 4px; }
    }

    /* ---------- DARK MODE THEME ---------- */
    html.dark-mode,
    body.dark-mode {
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
      --red: #f87171;
      --lcd-bg: #06281e;
      --lcd-text: #4ade80;
    }

    body.dark-mode *::-webkit-scrollbar {
      width: 6px;
      height: 6px;
    }

    body.dark-mode *::-webkit-scrollbar-track {
      background: #0f172a;
      border-radius: 999px;
    }

    body.dark-mode *::-webkit-scrollbar-thumb {
      background: #475569;
      border-radius: 999px;
    }

    body.dark-mode *::-webkit-scrollbar-thumb:hover {
      background: #64748b;
    }

    body.dark-mode .char-pair.trig-cap .top-char  { background: #3b1d0a; color: #fdba74; border-color: #9a3412; }
    body.dark-mode .char-pair.trig-num .top-char  { background: #0f2942; color: #7dd3fc; border-color: #0369a1; }
    body.dark-mode .char-pair.trig-spec .top-char { background: #2e1049; color: #d8b4fe; border-color: #7e22ce; }
    body.dark-mode .char-pair.trig-text .top-char { background: #0f2e1d; color: #86efac; border-color: #15803d; }

    body.dark-mode .wifi-signal-badge,
    body.dark-mode .modal-content,
    body.dark-mode .full-text-box,
    body.dark-mode .key-btn,
    body.dark-mode .deck-arrow-btn,
    body.dark-mode .braille-pattern-cell,
    body.dark-mode .fc-dot-grid,
    body.dark-mode .fc-trigger-info,
    body.dark-mode .setting-select,
    body.dark-mode .wifi-input,
    body.dark-mode .deck-inline-input,
    body.dark-mode #retry-connect-btn,
    body.dark-mode .deck-pill,
    body.dark-mode .slot-pill {
      background: #171a20;
      color: var(--text);
    }

    body.dark-mode .key-btn.cmd,
    body.dark-mode .action-btn,
    body.dark-mode .deck-pill.active,
    body.dark-mode .btn-update {
      background: #4f350d;
      color: #fbbf24;
    }

    body.dark-mode .key-btn.blue-btn,
    body.dark-mode .selection-toolbar,
    body.dark-mode .fc-btn.blue-btn,
    body.dark-mode .btn-update.blue-btn, 
    body.dark-mode .action-btn.blue-btn {
      background: #172a45;
      color: #38bdf8;
    }

    body.dark-mode .key-btn.green-btn,
    body.dark-mode .modal-trigger-btn:not(.header-icon-btn),
    body.dark-mode .deck-inline-send,
    body.dark-mode .wizard-btn.primary,
    body.dark-mode .fc-btn.green-btn,
    body.dark-mode .btn-update.green-btn,
    body.dark-mode .action-btn.green-btn  {
      background: #132e23;
      color: #4ade80;
    }

    body.dark-mode .key-btn.yellow-btn,
    body.dark-mode .wizard-btn.secondary,
    body.dark-mode .fc-btn,
    body.dark-mode .fc-btn.yellow-btn,
    body.dark-mode .btn-update.yellow-btn,
    body.dark-mode .action-btn.yellow-btn{
      background: #4f4615;
      color: #facc15;
    }

    body.dark-mode .key-btn.red-btn,
    body.dark-mode .fc-btn.red-btn,
    body.dark-mode .btn-update.red-btn,
    body.dark-mode .action-btn.red-btn {
      background: #47181e;
      color: #f87171;
    }

    body.dark-mode .key-btn.swipe-lit {
      background: #14532d !important;
      color: #86efac !important;
    }

    body.dark-mode .v-dot,
    body.dark-mode .fc-dot-btn,
    body.dark-mode .wizard-dot {
      background: #334155;
    }

    body.dark-mode .fc-dot-btn.active,
    body.dark-mode .v-dot.active {
      background: var(--green);
      color: var(--bg);
    }

    body.dark-mode .dot-key-sub,
    body.dark-mode .footer,
    body.dark-mode .wifi-rssi {
      color: #94a3b8;
    }

    body.dark-mode .wifi-item {
      border-bottom-color: #334155;
    }

    body.dark-mode #disconnect-modal {
      background: #332715;
      color: #fbbf24;
    }

    body.dark-mode .char-pair.selected,
    body.dark-mode .slot-pill.active {
      background: #1d4ed8 !important;
      color: #ffffff !important;
    }

    body.dark-mode .char-pair.tts-speaking {
      background: #854d0e !important;
      color: #fef08a !important;
    }

    /* ---------- LANDSCAPE SPLIT-PANE LAYOUT ---------- */
    @media (orientation: landscape) and (min-width: 560px) {
      body {
        padding: 8px 12px;
        height: 100vh;
        height: 100dvh;
        align-items: center;
      }

      .modal-trigger-btn,
      .signal-icon-symbol,
      .wifi-signal-badge,
      .action-btn,
      .fc-btn { 
        font-size: 0.95rem;
      }

      .fc-target-label { 
        font-size: 0.95rem;
      }

      .modal-title { 
        font-size: 1.5rem;
      }

      .action-btn svg { width: 15px; height: 15px; fill: currentColor; }

      .header-title h1 {
        font-size: 2.0rem;
      }

      .header-title .sub {
        font-size: 0.8rem;
      }

      .modal-overlay { position: fixed; top: 0; left: 0; width: 100vw; height: 100vh; background: rgba(17,24,39,0.5); backdrop-filter: blur(3px); display: none; justify-content: center; align-items: center; z-index: 999; padding: 15px; overflow-y: auto; -webkit-overflow-scrolling: touch; box-sizing: border-box; }
      .modal-overlay.active { display: flex; }
      .modal-content { width: 100%; max-width: 560px; box-sizing: border-box; background: #ffffff; border: 3px solid var(--border); border-radius: 12px; box-shadow: 8px 8px 0px var(--border); padding: 20px; position: relative; animation: popIn 0.2s cubic-bezier(0.175, 0.885, 0.32, 1.275); max-height: 85vh; overflow-y: auto; }

      .container {
        width: 100%;
        height: 95vh;
        height: 95dvh;
        max-height: 95dvh;
        padding: 12px 16px;
        display: grid;
        grid-template-columns: 1.7fr 1fr;
        grid-template-rows: auto auto auto minmax(0, 1fr) auto;
        column-gap: 14px;
        row-gap: 6px;
        align-items: stretch;
        overflow: hidden;
      }

      .header {
        grid-column: 1 / -1;
        grid-row: 1;
        padding-bottom: 6px;
        margin-bottom: 0;
      }

      .full-text-section {
        grid-column: 1;
        grid-row: 2 / 5;
        margin-bottom: 0;
        min-height: 0;
        overflow: hidden;
        display: flex;
        flex-direction: column;
      }

      .lcd-frame {
        flex-shrink: 0;
        margin-top: 2px;
        margin-bottom: 6px;
        padding: 6px 10px;
      }

      .lcd-line {
        font-size: 1rem;
      }

      .viewer-shell {
        flex: 1 1 0%;
        min-height: 0;
        display: flex;
        flex-direction: column;
        overflow: hidden;
      }

      .full-text-box {
        flex: 1 1 0%;
        height: auto !important;
        min-height: 0;
        max-height: none;
        overflow-y: auto;
      }

      .viewer-resizer {
        display: none;
      }

      .status-card {
        grid-column: 2;
        grid-row: 2;
        margin-bottom: 0;
        padding: 6px 10px;
      }

      .braille-pattern-cell {
        padding: 5px;
        grid-gap: 5px;
        grid-template-columns: repeat(2, 12px);
      }

      .v-dot {
        width: 12px;
        height: 12px;
      }

      .char-val {
        font-size: 1.6rem;
      }

      .deck-nav-bar {
        grid-column: 2;
        grid-row: 3;
        margin-bottom: 0;
      }

      .keypad-panel,
      .deck-wrapper {
        min-width: 0;
        max-width: 100%;
      }

      .dot-key-num {
        font-size: 1.4rem;
        line-height: 1.1;
      }

      .keypad-carousel {
        position: relative;
        display: flex;
        gap: 8px;
        width: 100%;
        max-width: 100%;
        overflow-x: auto;
        scroll-snap-type: x mandatory;
        scroll-behavior: smooth;
        scrollbar-width: none;
        -ms-overflow-style: none;
        border-radius: 8px;
        touch-action: pan-x;
        cursor: grab;
      }
      .keypad-carousel::-webkit-scrollbar { display: none; }

      .keypad-carousel.is-dragging {
        cursor: grabbing;
        scroll-snap-type: none;
        scroll-behavior: auto;
        user-select: none;
      }

      .keypad-page {
        flex: 0 0 100%;
        min-width: 100%;
        scroll-snap-align: start;
        scroll-snap-stop: always;
        padding: 2px 3px 4px 2px;
      }

      .keypad-grid {
        gap: 6px;
      }

      .key-btn {
        height: clamp(20px, 10dvh, 100px);
        min-height: 20px;
        max-height: 150px;
      }

      .footer {
        grid-column: 1 / -1;
        grid-row: 5;
        margin-top: 2px;
        padding-top: 4px;
      }
    }

    /* ---------- COMPACT MOBILE PHONE LANDSCAPE ---------- */
    @media (orientation: landscape) and (max-height: 480px) {
      body {
        padding: 4px 8px;
      }

      .modal-overlay {
        position: fixed;
        top: 0;
        left: 0;
        width: 100vw;
        height: 100vh;
        background: rgba(17, 24, 39, 0.5);
        backdrop-filter: blur(3px);
        display: none;
        justify-content: center;
        align-items: center;
        z-index: 999;
        padding: 15px;
        overflow-y: auto;
        -webkit-overflow-scrolling: touch;
        box-sizing: border-box;
      }

      .modal-overlay.active {
        display: flex;
      }

      .modal-content {
        width: 100%;
        max-width: 560px;
        max-height: 92dvh;
        box-sizing: border-box;
        background: #ffffff;
        border: 3px solid var(--border);
        border-radius: 12px;
        box-shadow: 8px 8px 0px var(--border);
        padding: 12px;
        position: relative;
        animation: popIn 0.2s cubic-bezier(0.175, 0.885, 0.32, 1.275);
        overflow-y: auto;
      }

      .container {
        width: 100%;
        max-width: 98%;
        height: 100vh;
        height: 100dvh;
        max-height: 90dvh;
        border-radius: 8px;
        padding: 8px 12px;
        row-gap: 4px;
        column-gap: 10px;
      }

      .header {
        padding-bottom: 4px;
      }

      .header-title h1 {
        font-size: 1.1rem;
      }

      .header-title .sub,
      .dot-key-sub,
      .footer {
        display: none;
      }

      .section-header {
        margin-bottom: 3px;
      }

      .lcd-frame {
        padding: 4px 8px;
        margin-bottom: 4px;
      }

      .lcd-line {
        font-size: 0.9rem;
        line-height: 1.25;
      }

      .status-card {
        padding: 4px 8px;
      }

      .char-val {
        font-size: 1.2rem;
      }

      .deck-pill,
      .deck-arrow-btn {
        padding: 4px 2px;
        font-size: 0.65rem;
      }

      .keypad-carousel {
        align-self: stretch;
        width: 100%;
        max-width: 100%;
        min-width: 0;
        height: 100%;
        min-height: 0;
        overflow: hidden;
        box-sizing: border-box;
      }

      .keypad-carousel > div {
        display: flex;
        width: 100%;
        height: 100%;
        min-height: 0;
        box-sizing: border-box;
      }

      .keypad-page {
        flex: 0 0 100%;
        width: 100%;
        max-width: 100%;
        min-width: 0;
        height: 100%;
        min-height: 0;
        padding: 2px 4px 3px 2px;
        box-sizing: border-box;
        display: flex;
        flex-direction: column;
        justify-content: space-between;
        gap: 4px;
        overflow: hidden;
      }

      .keypad-page > div:last-child {
        width: 100%;
        max-width: 100%;
        min-width: 0;
        box-sizing: border-box;
      }

      .keypad-page input[type="text"] {
        min-width: 0;
        width: 100%;
        flex: 1 1 auto;
        font-size: 0.75rem;
        padding: 4px 8px;
        box-sizing: border-box;
      }

      .keypad-page input[type="text"] + button {
        flex: 0 0 auto;
        padding: 4px 10px;
        font-size: 0.75rem;
        white-space: nowrap;
      }

      .keypad-grid {
        flex: 1;
        width: 100%;
        max-width: 100%;
        min-width: 0;
        min-height: 0;
        grid-template-columns: repeat(4, minmax(0, 1fr));
        grid-template-rows: none;
        grid-auto-rows: minmax(0, 1fr);
        align-content: stretch;
        gap: 4px;
        box-sizing: border-box;
      }

      .key-btn {
        width: 100%;
        min-width: 0;
        height: 100%;
        min-height: 0;
        max-height: none;
        padding: 2px;
        border-radius: 6px;
        box-shadow: 1px 2px 0px var(--border);
        box-sizing: border-box;
        overflow: hidden;
      }

      .key-btn svg {
        width: 14px;
        height: 14px;
        flex-shrink: 0;
      }

      .dot-key-num {
        font-size: 0.85rem;
        line-height: 1.1;
      }

      .key-label {
        font-size: 0.54rem;
        line-height: 1.1;
        margin-top: 2px;
      }

      .camera-box {
        height: 130px;
      }
    }

    #disconnect-modal {
      --pill-margin: clamp(10px, 2vw, 20px);
      --pill-bottom-offset: 10px;
      display: none;
      position: fixed;
      z-index: 9999;
      background: #fff3e0;
      color: #e65100;
      border: 2px solid var(--border);
      box-shadow: 3px 3px 0px var(--border);
      border-radius: 999px;
      padding: 6px 12px;
      align-items: center;
      gap: 8px;
      font-size: 0.75rem;
      font-weight: 800;
      max-width: calc(100vw - (var(--pill-margin) * 2));
      touch-action: none;
      user-select: none;
      cursor: grab;
      transition: top 0.22s ease, bottom 0.22s ease, left 0.22s ease, right 0.22s ease, transform 0.15s ease;
    }

    #disconnect-modal.dragging {
      cursor: grabbing;
      transition: none;
    }

    /* Corner presets */
    #disconnect-modal[data-pos="bottom-right"] {
      right: calc(var(--pill-margin) + env(safe-area-inset-right, 0px));
      bottom: calc(var(--pill-margin) + env(safe-area-inset-bottom, 0px) + var(--pill-bottom-offset));
    }
    #disconnect-modal[data-pos="bottom-left"] {
      left: calc(var(--pill-margin) + env(safe-area-inset-left, 0px));
      bottom: calc(var(--pill-margin) + env(safe-area-inset-bottom, 0px) + var(--pill-bottom-offset));
    }
    #disconnect-modal[data-pos="top-right"] {
      right: calc(var(--pill-margin) + env(safe-area-inset-right, 0px));
      top: calc(var(--pill-margin) + env(safe-area-inset-top, 0px));
    }
    #disconnect-modal[data-pos="top-left"] {
      left: calc(var(--pill-margin) + env(safe-area-inset-left, 0px));
      top: calc(var(--pill-margin) + env(safe-area-inset-top, 0px));
    }
    /* Centered at bottom on very narrow screens unless dragged elsewhere */
    @media (max-width: 650px) {
      #disconnect-modal[data-pos="auto"] {
        --pill-bottom-offset: 30px;
        left: 50%;
        transform: translateX(-50%);
        bottom: calc(var(--pill-margin) + env(safe-area-inset-bottom, 0px) + var(--pill-bottom-offset));
      }
    }
    @media (min-width: 651px) {
      #disconnect-modal[data-pos="auto"] {
        --pill-bottom-offset: 15px;
        left: 50%;
        transform: translateX(-50%);
        top: calc(var(--pill-margin) + env(safe-area-inset-bottom, 0px) + var(--pill-bottom-offset));
      }
    }
    @media (max-width: 768px) {
      .header-btns #dark-mode-btn,
      .header-btns #fullscreen-btn {
        display: none;
      }
    }
  </style>
</head>
<body>

<div class="container">
  <div class="header">
    <div class="header-title">
      <h1>BRAILLIFY</h1>
      <div class="sub">HARDWARE TRANSLATOR</div>
    </div>
    <div class="header-btns">
      <div class="wifi-signal-badge" id="wifi-signal-badge" title="Open Wi-Fi Settings" onclick="openSettingsModal('wifi')">
        <span class="signal-icon-symbol" id="sig-symbol">📡</span>
        <span id="sig-dbm-label">--</span>
      </div>
      <button type="button" class="modal-trigger-btn header-icon-btn" id="dark-mode-btn" onclick="toggleDarkMode()" title="Toggle Dark Mode" aria-label="Toggle Dark Mode">🌙</button>
      <button type="button" class="modal-trigger-btn header-icon-btn" id="fullscreen-btn" onclick="toggleFullscreen()" title="Toggle Fullscreen" aria-label="Toggle Fullscreen">
        <svg id="fullscreen-icon" viewBox="0 0 24 24"><path d="M7 14H5v5h5v-2H7v-3zm-2-4h2V7h3V5H5v5zm12 7h-3v2h5v-5h-2v3zM14 5v2h3v3h2V5h-5z"/></svg>
      </button>
      <button type="button" class="modal-trigger-btn" onclick="openFlashcardModal()" title="Open Braille Flashcard Practice">🎓 Practice</button>
    </div>
  </div>

  <div class="full-text-section">
    <div class="section-header">
      <div class="section-title"></div>
      <div class="action-btn-group">
        <button class="action-btn" id="tts-btn" onclick="speakFullTextOrSelection()" title="Read Text Aloud">
          <svg viewBox="0 0 24 24"><path d="M3 9v6h4l5 5V4L7 9H3zm13.5 3c0-1.77-1.02-3.29-2.5-4.03v8.05c1.48-.73 2.5-2.25 2.5-4.02zM14 3.23v2.06c2.89 0.86 5 3.54 5 6.71s-2.11 5.85-5 6.71v2.06c4.01-0.91 7-4.49 7-8.77s-2.99-7.86-7-8.77z"/></svg>
          <span id="tts-btn-text">Speak</span>
        </button>
        <button class="action-btn blue-btn" id="tts-pause-btn" onclick="toggleTtsPauseResume()" title="Pause or Resume Speech" style="display: none;">
          <svg id="tts-pause-icon" viewBox="0 0 24 24"><path d="M6 19h4V5H6v14zm8-14v14h4V5h-4z"/></svg>
          <span id="tts-pause-text">Pause</span>
        </button>
        <button class="action-btn red-btn" id="tts-stop-btn" onclick="stopTtsSpeech()" title="Stop Speech" style="display: none;">
          <svg viewBox="0 0 24 24"><path d="M6 6h12v12H6z"/></svg>
          <span>Stop</span>
        </button>
        <button class="action-btn" id="copy-btn" onclick="copyFullText()" title="Copy to Clipboard">
          <svg viewBox="0 0 24 24"><path d="M16 1H4c-1.1 0-2 0.9-2 2v14h2V3h12V1zm3 4H8c-1.1 0-2 0.9-2 2v14c0 1.1 0.9 2 2 2h11c1.1 0 2-0.9 2-2V7c0-1.1-0.9-2-2-2zm0 16H8V7h11v14z"/></svg>
          <span id="copy-btn-text">Copy</span>
        </button>
      </div>
    </div>

    <div class="lcd-frame">
      <div class="lcd-line" id="lcd-line0">Mode: AUTO     </div>
      <div class="lcd-line" id="lcd-line1">_               </div>
    </div>
    
    <div class="viewer-shell" id="viewer-shell">
      <div class="full-text-box" id="full-text-box"></div>
      <div class="sel-handle start-handle" id="sel-handle-start" data-handle="start"></div>
      <div class="sel-handle end-handle" id="sel-handle-end" data-handle="end"></div>
      <div class="viewer-resizer" id="viewer-resizer" title="Slide up or down to resize viewer">
        <span class="viewer-resizer-pill"></span>
      </div>
    </div>

    <div class="selection-toolbar" id="selection-toolbar">
      <span><span id="sel-count-label">0</span> chars selected</span>
      <div style="display:flex; gap:6px;">
        <button class="action-btn" onclick="speakSelection()" title="Speak Selected Text">🗣️ Speak</button>
        <button class="action-btn" id="sel-copy-btn" onclick="copySelection()" title="Copy Selected Text">📋 Copy</button>
        <button class="action-btn red-btn" onclick="deleteSelectionWeb()" title="Delete Selected Text (Shortcut: Backspace / Delete)">🗑️ Del</button>
      </div>
    </div>
  </div>

  <div class="status-card">
    <div class="cell-preview-box">
      <div class="braille-pattern-cell">
        <div class="v-dot" id="vdot1"></div>
        <div class="v-dot" id="vdot4"></div>
        <div class="v-dot" id="vdot2"></div>
        <div class="v-dot" id="vdot5"></div>
        <div class="v-dot" id="vdot3"></div>
        <div class="v-dot" id="vdot6"></div>
      </div>
      <div class="char-output-box">
        <div class="char-label">Cell Preview</div>
        <div class="char-val" id="char-preview">~</div>
      </div>
    </div>
    <div class="bit-badge">
      <div>BITS: <span id="bit-val">0b000000</span></div>
      <div>DEC: <span id="dec-val">0</span></div>
      <div style="margin-top:2px;color:var(--orange-dark);" id="con-mode-badge">UEB G2</div>
    </div>
  </div>

  <!-- SLIDABLE KEYPAD DECK NAVIGATION -->
  <div class="deck-nav-bar">
    <button class="deck-arrow-btn" onclick="stepDeck(-1)" title="Previous Deck (Shortcut: [)">&lt;</button>
    <div class="deck-pills">
      <button class="deck-pill active" id="deck-pill-0" onclick="goToDeck(0)" title="Switch to Primary Braille Keypad">⌨️ Keypad</button>
      <button class="deck-pill" id="deck-pill-1" onclick="goToDeck(1)" title="Switch to Text Editing & Selection Deck">✂️ Edit</button>
      <button class="deck-pill" id="deck-pill-2" onclick="goToDeck(2)" title="Switch to UEB & Filipino Contractions Deck">⠿ UEB</button>
      <button class="deck-pill" id="deck-pill-3" onclick="goToDeck(3)" title="Switch to Memory Slots, Export & Tools Deck">💾 Files</button>
    </div>
    <button class="deck-arrow-btn" onclick="stepDeck(1)" title="Next Deck (Shortcut: ])">&gt;</button>
  </div>

  <!-- HORIZONTAL SWIPE CAROUSEL -->
  <div class="keypad-carousel" id="keypad-carousel">
    
    <!-- PAGE 1: PRIMARY BRAILLE KEYPAD + UNDO -->
    <div class="keypad-page" data-page="0" data-name="Braille Keypad">
      <div class="keypad-grid">
        <button class="key-btn blue-btn" data-key="1" title="Undo Last Action (Shortcut: U or Z)">
          <svg viewBox="0 0 24 24"><path d="M12.5 8c-2.65 0-5.05.99-6.9 2.6L2 7v9h9l-3.62-3.62c1.39-1.16 3.16-1.88 5.12-1.88 3.54 0 6.55 2.31 7.6 5.5l2.37-.78C21.08 11.03 17.15 8 12.5 8z"/></svg>
          <span class="key-label">UNDO</span>
        </button>
        <button class="key-btn cmd" data-key="2" title="Dot 1 (Shortcut: 8 or F) — Swipe across dots to type"><span class="dot-key-num">8</span><span class="dot-key-sub">• Dot 1</span></button>
        <button class="key-btn cmd" data-key="3" title="Dot 4 (Shortcut: 9 or J) — Swipe across dots to type"><span class="dot-key-num">9</span><span class="dot-key-sub">• Dot 4</span></button>
        <button class="key-btn yellow-btn" data-key="A" title="Save Memory (Shortcut: 1)">
          <svg viewBox="0 0 24 24"><path d="M17 3H5c-1.11 0-2 0.9-2 2v14c0 1.1 0.89 2 2 2h14c1.1 0 2-0.9 2-2V7l-4-4zm-5 16c-1.66 0-3-1.34-3-3s1.34-3 3-3 3 1.34 3 3-1.34 3-3 3zm3-10H5V5h10v4z"/></svg>
          <span class="key-label">SAVE</span>
        </button>

        <button class="key-btn blue-btn" data-key="4" title="Mute Toggle (Shortcut: M)">
          <svg viewBox="0 0 24 24"><path d="M3 9v6h4l5 5V4L7 9H3zm13.5 3c0-1.77-1.02-3.29-2.5-4.03v8.05c1.48-.73 2.5-2.25 2.5-4.02zM14 3.23v2.06c2.89 0.86 5 3.54 5 6.71s-2.11 5.85-5 6.71v2.06c4.01-0.91 7-4.49 7-8.77s-2.99-7.86-7-8.77z"/></svg>
          <span class="key-label">MUTE</span>
        </button>
        <button class="key-btn cmd" data-key="5" title="Dot 2 (Shortcut: 5 or D) — Swipe across dots to type"><span class="dot-key-num">5</span><span class="dot-key-sub">• Dot 2</span></button>
        <button class="key-btn cmd" data-key="6" title="Dot 5 (Shortcut: 6 or K) — Swipe across dots to type"><span class="dot-key-num">6</span><span class="dot-key-sub">• Dot 5</span></button>
        <button class="key-btn yellow-btn" data-key="B" title="Load Memory (Shortcut: 7)">
          <svg viewBox="0 0 24 24"><path d="M20 6h-8l-2-2H4c-1.1 0-1.99 0.9-1.99 2L2 18c0 1.1 0.9 2 2 2h16c1.1 0 2-0.9 2-2V8c0-1.1-0.9-2-2-2zm0 12H4V8h16v10z"/></svg>
          <span class="key-label">LOAD</span>
        </button>

        <button class="key-btn cmd" data-key="7" title="Cursor Left (Shortcut: Left Arrow or 4)">
          <svg viewBox="0 0 24 24"><path d="M20 11H7.83l5.59-5.59L12 4l-8 8 8 8 1.41-1.41L7.83 13H20v-2z"/></svg>
          <span class="key-label">LEFT</span>
        </button>
        <button class="key-btn cmd" data-key="8" title="Dot 3 (Shortcut: 2 or S) — Swipe across dots to type"><span class="dot-key-num">2</span><span class="dot-key-sub">• Dot 3</span></button>
        <button class="key-btn cmd" data-key="9" title="Dot 6 (Shortcut: 3 or L) — Swipe across dots to type"><span class="dot-key-num">3</span><span class="dot-key-sub">• Dot 6</span></button>
        <button class="key-btn cmd" data-key="C" title="Cursor Right (Shortcut: Right Arrow)">
          <svg viewBox="0 0 24 24"><path d="M12 4l-1.41 1.41L16.17 11H4v2h12.17l-5.58 5.59L12 20l8-8z"/></svg>
          <span class="key-label">RIGHT</span>
        </button>

        <button class="key-btn green-btn" data-key="*" title="Cycle Mode (Shortcut: Tab or *)">
          <svg viewBox="0 0 24 24"><path d="M12 4V1L8 5l4 4V6c3.31 0 6 2.69 6 6 0 1.01-0.25 1.97-0.7 2.8l1.46 1.46C19.54 15.03 20 13.57 20 12c0-4.42-3.58-8-8-8zm0 14c-3.31 0-6-2.69-6-6 0-1.01 0.25-1.97 0.7-2.8L5.24 7.74C4.46 8.97 4 10.43 4 12c0 4.42 3.58 8 8 8v3l4-4-4-4v3z"/></svg>
          <span class="key-label">MODE</span>
        </button>
        <button class="key-btn green-btn" data-key="0" title="Space (Shortcut: Spacebar or 0)">
          <svg viewBox="0 0 24 24"><path d="M18 9v4H6V9H4v6h16V9h-2z"/></svg>
          <span class="key-label">SPACE</span>
        </button>
        <button class="key-btn green-btn" data-key="#" title="Enter / Confirm Cell (Shortcut: Enter)">
          <svg viewBox="0 0 24 24"><path d="M19 7v4H5.83l3.58-3.59L8 6l-6 6 6 6 1.41-1.41L5.83 13H21V7h-2z"/></svg>
          <span class="key-label">ENTER</span>
        </button>
        <button class="key-btn green-btn" data-key="D" title="Backspace / Delete (Shortcut: Backspace or Delete)">
          <svg viewBox="0 0 24 24"><path d="M22 3H7c-0.69 0-1.23 0.35-1.59 0.88L0 12l5.41 8.11c0.36 0.53 0.9 0.89 1.59 0.89h15c1.1 0 2-0.9 2-2V5c0-1.1-0.9-2-2-2zm0 16H7.07L2.4 12l4.66-7H22v14zm-11.59-2L14 13.41 17.59 17 19 15.59 15.41 12 19 8.41 17.59 7 14 10.59 10.41 7 9 8.41 12.59 12 9 15.59z"/></svg>
          <span class="key-label">DEL</span>
        </button>
      </div>
    </div>

    <!-- PAGE 2: EDITING & SELECTION DECK -->
    <div class="keypad-page" data-page="1" data-name="Editing Deck">
      <div class="keypad-grid">
        <button class="key-btn blue-btn" onclick="setCursorPos(0)" title="Move Cursor to Beginning of Text">
          <span class="dot-key-num">|&lt;</span>
          <span class="key-label">HOME</span>
        </button>
        <button class="key-btn blue-btn" onclick="sendCmd('word_left')" title="Jump Cursor One Word Left">
          <span class="dot-key-num">&lt;&lt;</span>
          <span class="key-label">WORD</span>
        </button>
        <button class="key-btn blue-btn" onclick="sendCmd('word_right')" title="Jump Cursor One Word Right">
          <span class="dot-key-num">&gt;&gt;</span>
          <span class="key-label">WORD</span>
        </button>
        <button class="key-btn blue-btn" onclick="setCursorPos(currentFullText.length)" title="Move Cursor to End of Text">
          <span class="dot-key-num">&gt;|</span>
          <span class="key-label">END</span>
        </button>

        <button class="key-btn cmd" onclick="sendCmd('select_word')" title="Select Current Word">
          <span class="dot-key-num">[W]</span>
          <span class="key-label">SEL WORD</span>
        </button>
        <button class="key-btn cmd" onclick="sendCmd('select_all')" title="Select All Text">
          <span class="dot-key-num">[A]</span>
          <span class="key-label">SEL ALL</span>
        </button>
        <button class="key-btn green-btn" onclick="pasteFromClipboard()" title="Paste Text from Clipboard">
          <span class="dot-key-num">📋</span>
          <span class="key-label">PASTE</span>
        </button>
        <button class="key-btn red-btn" onclick="confirmClearAll()" title="Clear Entire Text Buffer">
          <span class="dot-key-num">🧹</span>
          <span class="key-label">CLEAR ALL</span>
        </button>
      </div>

      <div class="deck-inline-bar">
        <input type="text" id="qwerty-push-input" class="deck-inline-input" placeholder="Type text to insert onto LCD..." onkeydown="if(event.key==='Enter') pushQwertyText()">
        <button class="deck-inline-send" onclick="pushQwertyText()" title="Insert Typed Text onto LCD (Shortcut: Enter in input)">Insert</button>
      </div>
    </div>

    <!-- PAGE 3: UEB INDICATORS & CONTRACTIONS DECK -->
    <div class="keypad-page" data-page="2" data-name="UEB Contractions Deck">
      <div class="keypad-grid">
        <button class="key-btn cmd" onclick="sendCmd('prefix_cap')" title="Insert Capital Letter Indicator (Dot 6)">
          <span class="dot-key-num">⠠</span>
          <span class="key-label">CAP (D6)</span>
        </button>
        <button class="key-btn cmd" onclick="sendCmd('prefix_capslock')" title="Insert Caps Lock Word Indicator (Dot 6, Dot 6)">
          <span class="dot-key-num">⠠⠠</span>
          <span class="key-label">CAPS LOCK</span>
        </button>
        <button class="key-btn blue-btn" onclick="sendCmd('prefix_num')" title="Insert Number Sign Indicator (Dots 3-4-5-6)">
          <span class="dot-key-num">⠼</span>
          <span class="key-label">NUM SIGN</span>
        </button>
        <button class="key-btn blue-btn" onclick="sendCmd('prefix_spec')" title="Insert Special Symbol Indicator (Dots 4-5-6)">
          <span class="dot-key-num">⠸</span>
          <span class="key-label">SPEC SIGN</span>
        </button>

        <button class="key-btn green-btn" onclick="cycleContractionLang()" title="Switch Contraction Mode (UEB Grade 2 / Filipino / Grade 1)">
          <span class="dot-key-num" id="con-lang-icon">G2</span>
          <span class="key-label" id="con-lang-btn">UEB / FIL</span>
        </button>
        <button class="key-btn" onclick="insertShortform('about')" title="Insert UEB Shortform: about (ab)">
          <span class="dot-key-num">ab</span>
          <span class="key-label">about</span>
        </button>
        <button class="key-btn" onclick="insertShortform('because')" title="Insert UEB Shortform: because (bbc)">
          <span class="dot-key-num">bbc</span>
          <span class="key-label">because</span>
        </button>
        <button class="key-btn" onclick="insertShortform('children')" title="Insert UEB Shortform: children (chn)">
          <span class="dot-key-num">chn</span>
          <span class="key-label">children</span>
        </button>

        <button class="key-btn" onclick="insertShortform('through')" title="Insert UEB Shortform: through (>th)">
          <span class="dot-key-num">&gt;th</span>
          <span class="key-label">through</span>
        </button>
        <button class="key-btn" onclick="insertShortform('together')" title="Insert UEB Shortform: together (tgr)">
          <span class="dot-key-num">tgr</span>
          <span class="key-label">together</span>
        </button>
        <button class="key-btn" onclick="insertShortform('should')" title="Insert UEB Shortform: should (shd)">
          <span class="dot-key-num">shd</span>
          <span class="key-label">should</span>
        </button>
        <button class="key-btn cmd" onclick="openUebCheatModal()" title="Browse & Search All UEB / Filipino Contractions">
          <span class="dot-key-num">📖</span>
          <span class="key-label">LIST</span>
        </button>
      </div>
    </div>

    <!-- PAGE 4: MULTI-SLOT FILES, EXPORT & TOOLS DECK -->
    <div class="keypad-page" data-page="3" data-name="Files and Tools Deck">
      <div class="slot-selector-row">
        <button class="slot-pill active" id="slot-pill-1" onclick="selectMemorySlot(1)" title="Select Memory Slot 1">Slot 1</button>
        <button class="slot-pill" id="slot-pill-2" onclick="selectMemorySlot(2)" title="Select Memory Slot 2">Slot 2</button>
        <button class="slot-pill" id="slot-pill-3" onclick="selectMemorySlot(3)" title="Select Memory Slot 3">Slot 3</button>
        <button class="slot-pill" id="slot-pill-4" onclick="selectMemorySlot(4)" title="Select Memory Slot 4">Slot 4</button>
      </div>

      <div class="keypad-grid">
        <button class="key-btn green-btn" id="slot-save-btn" onclick="slotAction('save')" title="Save Text to Memory Slot 1">
          <span class="dot-key-num">💾</span>
          <span class="key-label" id="slot-save-lbl">SAVE S1</span>
        </button>
        <button class="key-btn blue-btn" id="slot-load-btn" onclick="slotAction('load')" title="Load Text from Memory Slot 1">
          <span class="dot-key-num">📂</span>
          <span class="key-label" id="slot-load-lbl">LOAD S1</span>
        </button>
        <button class="key-btn cmd" onclick="downloadNoteFile('txt')" title="Download Buffer as Plain Text (.txt)">
          <span class="dot-key-num">.TXT</span>
          <span class="key-label">EXPORT</span>
        </button>
        <button class="key-btn cmd" onclick="downloadNoteFile('brf')" title="Download Buffer as Braille Ready Format (.brf)">
          <span class="dot-key-num">.BRF</span>
          <span class="key-label">BRAILLE</span>
        </button>

        <button class="key-btn cmd" onclick="openCameraModal()" title="Scan Printed Text with Camera OCR">
          <span class="dot-key-num">📷</span>
          <span class="key-label">SCAN OCR</span>
        </button>
        <button class="key-btn blue-btn" onclick="repeatLastSpeech()" title="Repeat Last Spoken Text">
          <span class="dot-key-num">🔁</span>
          <span class="key-label">REPEAT</span>
        </button>
        <button class="key-btn" onclick="openFlashcardModal()" title="Open Braille Flashcard Practice Quiz">
          <span class="dot-key-num">🎓</span>
          <span class="key-label">QUIZ</span>
        </button>
        <button class="key-btn" onclick="openSettingsModal('sound')" title="Open Device Settings">
          <span class="dot-key-num">⚙️</span>
          <span class="key-label">SETTINGS</span>
        </button>
      </div>
    </div>

  </div>

  <div class="footer">BRAILLIFY: http://braillify.local</div>
</div>

<!-- DISCREET RECONNECT PILL -->
<div id="disconnect-modal" data-pos="auto">
  <span class="reconnect-dot"></span>
  <span id="disconnect-status-text">Offline • Reconnecting...</span>
  <button id="retry-connect-btn" class="retry-pill" onclick="manualReconnectCheck()">Retry</button>
</div>

<!-- UEB / FILIPINO CONTRACTION CHEAT-SHEET MODAL -->
<div class="modal-overlay" id="ueb-cheat-modal" onclick="handleModalBackdropClick(event)">
  <div class="modal-content">
    <div class="modal-header">
      <div class="modal-title">📖 Contraction Quick-Insert</div>
      <button class="modal-close-btn" onclick="closeUebCheatModal()">&times;</button>
    </div>
    <input type="text" id="ueb-search-input" class="wifi-input" style="margin-bottom:10px;" placeholder="Search contraction (e.g. about, hindi, children)..." oninput="filterCheatList()">
    <div class="wifi-list" id="ueb-cheat-list" style="max-height:240px;"></div>
  </div>
</div>

<!-- FIRST TIME SETUP WIZARD MODAL -->
<div class="modal-overlay" id="wizard-modal">
  <div class="modal-content" style="max-width: 440px;">
    <div class="wizard-progress">
      <div class="wizard-dot active" id="wdot-1"></div>
      <div class="wizard-dot" id="wdot-2"></div>
      <div class="wizard-dot" id="wdot-3"></div>
      <div class="wizard-dot" id="wdot-4"></div>
      <div class="wizard-dot" id="wdot-5"></div>
      <div class="wizard-dot" id="wdot-6"></div>
    </div>

    <div class="wizard-step active" id="wstep-1">
      <div class="wizard-hero">
        <div class="wizard-hero-icon">⠃⠗⠁⠊⠇⠇⠊⠋⠽</div>
        <h2>Welcome to Braillify!</h2>
        <p>Your hardware tactile Braille translator is ready. Let's customize your audio, screen brightness, security PIN, and Wi-Fi preferences in a few quick steps.</p>
      </div>
      <div class="wizard-nav">
        <div></div>
        <button class="wizard-btn primary" onclick="nextWizardStep(2)">Get Started →</button>
      </div>
    </div>

    <div class="wizard-step" id="wstep-2">
      <div class="modal-header">
        <div class="modal-title">🔊 Audio & Accessibility</div>
      </div>
      <div class="setting-group">
        <div class="setting-header"><span>🗣️ TTS Speech Mode</span></div>
        <select id="w-tts-mode-select" class="setting-select" onchange="setTtsMode(this.value)">
          <option value="1">Mode 1: Speak Char + Full Word on Space</option>
          <option value="2">Mode 2: Speak Full Word Only (after space)</option>
          <option value="3">Mode 3: Speak Full Buffer Line</option>
          <option value="0">Mode 0: Web Speech TTS Disabled</option>
        </select>
      </div>
      <div class="setting-group">
        <div class="setting-header">
          <span>🗣️ TTS Language</span>
          <span id="w-tts-lang-label">Auto</span>
        </div>
        <select id="w-tts-lang-select" class="setting-select" onchange="setTtsLang(this.value)">
          <option value="auto">Auto (Match Braille Mode)</option>
          <option value="en-US">English (US)</option>
          <option value="en-GB">English (UK)</option>
          <option value="fil-PH">Filipino (Philippines)</option>
        </select>
        <div style="font-size: 0.72rem; font-weight: 600; color: #57606a; margin-top: 4px;">
          Sets the spoken accent and pronunciation engine for Read Aloud and typing feedback.
        </div>
      </div>
      <div class="setting-group">
        <div class="setting-header"><span>🔊 Buzzer Volume</span><span id="w-vol-label">100%</span></div>
        <input type="range" id="w-vol-slider" min="0" max="100" value="100" class="setting-slider" onchange="setVolume(this.value)" oninput="document.getElementById('w-vol-label').innerText = (this.value > 0 ? this.value + '%' : 'MUTED')">
      </div>
      <div class="wizard-nav">
        <button class="wizard-btn secondary" onclick="prevWizardStep(1)">← Back</button>
        <button class="wizard-btn primary" onclick="nextWizardStep(3)">Next: Display →</button>
      </div>
    </div>

    <div class="wizard-step" id="wstep-3">
      <div class="modal-header">
        <div class="modal-title">☀️ Screen & Display</div>
      </div>
      <div class="setting-group" style="margin-bottom: 24px;">
        <div class="setting-header"><span>LCD Backlight Brightness</span><span id="w-bright-label">100%</span></div>
        <input type="range" id="w-bright-slider" min="0" max="100" value="100" class="setting-slider" onchange="setBrightness(this.value)" oninput="document.getElementById('w-bright-label').innerText=this.value+'%'">
      </div>
      <div class="wizard-nav">
        <button class="wizard-btn secondary" onclick="prevWizardStep(2)">← Back</button>
        <button class="wizard-btn primary" onclick="nextWizardStep(4)">Next: Security PIN →</button>
      </div>
    </div>

    <div class="wizard-step" id="wstep-4">
      <div class="modal-header">
        <div class="modal-title">🔐 Device Security PIN</div>
      </div>
      <p style="font-size:0.8rem; color:#57606a; margin-bottom:12px; font-weight:600;">Set a 4-digit PIN and recovery question to secure web interface access.</p>

      <div class="wifi-input-group">
        <div class="password-wrap">
          <input type="password" maxlength="4" id="w-pin-input" class="wifi-input" inputmode="numeric" pattern="[0-9]*" placeholder="Set 4-Digit PIN">
          <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['w-pin-input'], this)" aria-label="Show PIN" title="Show PIN"></button>
        </div>
        <input type="text" id="w-sec-q-input" class="wifi-input" placeholder="Security Question (e.g. Pet Name?)">
        <input type="text" id="w-sec-a-input" class="wifi-input" placeholder="Security Answer">
      </div>

      <div class="wizard-nav">
        <button class="wizard-btn secondary" onclick="prevWizardStep(3)">← Back</button>
        <button class="wizard-btn primary" onclick="saveWizardSecurity()">Next: Wi-Fi →</button>
      </div>
    </div>

    <div class="wizard-step" id="wstep-5">
      <div class="modal-header">
        <div class="modal-title">📶 Connect Wi-Fi</div>
      </div>
      <p style="font-size:0.8rem; color:#57606a; margin-bottom:10px; font-weight:600;">Connecting Braillify to your network enables Cloud OCR scanning and GitHub wireless firmware updates.</p>
      <div class="fc-actions" style="margin-bottom:10px;">
        <button class="fc-btn" onclick="scanWifiNetworks()">🔍 Scan Wi-Fi Networks</button>
      </div>

      <div class="wifi-list" id="w-wifi-list" style="max-height: 120px; margin-bottom: 12px;">
        <div class="wifi-item" style="justify-content:center;color:#57606a;">Click Scan to search networks</div>
      </div>

      <div class="wifi-input-group">
        <input type="text" id="w-wifi-ssid" class="wifi-input" placeholder="Wi-Fi Network SSID">
        <div class="password-wrap">
          <input type="password" id="w-wifi-pass" class="wifi-input" placeholder="Wi-Fi Password">
          <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['w-wifi-pass'], this)" aria-label="Show password" title="Show password"></button>
        </div>
      </div>
      <div class="fc-actions">
        <button class="fc-btn green-btn" onclick="connectWifiFromWizard()">Connect Network</button>
      </div>
      <div class="wizard-nav">
        <button class="wizard-btn secondary" onclick="prevWizardStep(4)">← Back</button>
        <button class="wizard-btn primary" onclick="nextWizardStep(6)">Next: Overview →</button>
      </div>
    </div>

    <div class="wizard-step" id="wstep-6">
      <div class="modal-header">
        <div class="modal-title">✨ Keypad Quick Guide</div>
      </div>
      <div class="key-guide-grid">
        <div class="key-guide-item"><span class="key-guide-badge">↩</span> Confirm Cell</div>
        <div class="key-guide-item"><span class="key-guide-badge">⍽</span> Space Character</div>
        <div class="key-guide-item"><span class="key-guide-badge">★</span> Switch Mode</div>
        <div class="key-guide-item"><span class="key-guide-badge">↺</span> Undo Typing</div>
        <div class="key-guide-item"><span class="key-guide-badge">S</span> Save to Memory</div>
        <div class="key-guide-item"><span class="key-guide-badge">L</span> Load Memory</div>
      </div>
      <div class="wizard-nav">
        <button class="wizard-btn secondary" onclick="prevWizardStep(5)">← Back</button>
        <button class="wizard-btn primary" onclick="finishWizardSetup()">🚀 Complete Setup</button>
      </div>
    </div>
  </div>
</div>

<!-- PIN ACCESS LOCK MODAL -->
<div class="modal-overlay" id="pin-lock-modal">
  <div class="modal-content" style="max-width: 360px; text-align: center;">
    <div id="pin-entry-view">
      <div class="wizard-hero-icon" style="font-size: 2.5rem; margin-bottom: 6px;">🔒</div>
      <h2 style="font-size: 1.3rem; font-weight: 900; color: var(--text); margin-bottom: 4px;">Braillify Security</h2>
      <p style="font-size: 0.8rem; color: #57606a; margin-bottom: 14px; font-weight: 600;">Enter 4-digit PIN to connect</p>

      <div style="display: flex; justify-content: center; gap: 8px; margin-bottom: 16px;">
        <input type="password" maxlength="1" id="pin-d1" class="wifi-input" inputmode="numeric" pattern="[0-9]*" style="width: 45px; height: 50px; text-align: center; font-size: 1.4rem; font-weight: 900;" oninput="focusNextPin(1)">
        <input type="password" maxlength="1" id="pin-d2" class="wifi-input" inputmode="numeric" pattern="[0-9]*" style="width: 45px; height: 50px; text-align: center; font-size: 1.4rem; font-weight: 900;" oninput="focusNextPin(2)">
        <input type="password" maxlength="1" id="pin-d3" class="wifi-input" inputmode="numeric" pattern="[0-9]*" style="width: 45px; height: 50px; text-align: center; font-size: 1.4rem; font-weight: 900;" oninput="focusNextPin(3)">
        <input type="password" maxlength="1" id="pin-d4" class="wifi-input" inputmode="numeric" pattern="[0-9]*" style="width: 45px; height: 50px; text-align: center; font-size: 1.4rem; font-weight: 900;" oninput="focusNextPin(4)">
      </div>

      <div class="fc-actions" style="margin-bottom: 12px;">
        <button class="fc-btn green-btn" onclick="submitPinAuth()">Connect to Braillify</button>
      </div>

      <div id="pin-error-msg" style="font-size: 0.78rem; font-weight: 800; color: var(--red); min-height: 1.2em; margin-bottom: 8px;"></div>

      <button onclick="showForgotPinView()" style="background: none; border: none; color: var(--blue); font-size: 0.78rem; font-weight: 800; cursor: pointer; text-decoration: underline;">
        Forgot PIN?
      </button>
    </div>

    <div id="pin-forgot-view" style="display: none;">
      <div class="modal-header" style="justify-content: center; margin-bottom: 10px;">
        <div class="modal-title" style="font-size: 1rem;">🔑 Reset PIN</div>
      </div>

      <div style="font-size: 0.8rem; font-weight: 800; color: var(--text); margin-bottom: 6px; text-align: left;">Security Question:</div>
      <div id="forgot-sec-question" style="font-size: 0.85rem; font-weight: 700; color: var(--orange-dark); background: var(--bg); padding: 8px; border-radius: 6px; border: 1.5px solid var(--border); margin-bottom: 12px; text-align: left;">
        Loading question...
      </div>

      <div class="wifi-input-group" style="margin-bottom: 10px;">
        <input type="text" id="forgot-answer-input" class="wifi-input" placeholder="Your Security Answer">
        <div class="password-wrap">
          <input type="password" maxlength="4" id="forgot-new-pin" class="wifi-input" inputmode="numeric" pattern="[0-9]*" placeholder="New 4-Digit PIN">
          <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['forgot-new-pin'], this)" aria-label="Show PIN" title="Show PIN"></button>
        </div>
      </div>

      <div class="fc-actions" style="margin-bottom: 8px;">
        <button class="fc-btn green-btn" onclick="submitForgotPinReset()">Reset PIN & Connect</button>
      </div>
      <button onclick="hideForgotPinView()" style="background: none; border: none; color: #57606a; font-size: 0.75rem; font-weight: bold; cursor: pointer;">
        ← Back to PIN Entry
      </button>
    </div>
  </div>
</div>

<!-- Serial Logs Modal -->
<div class="modal-overlay" id="logs-modal" onclick="handleModalBackdropClick(event)">
  <div class="modal-content" style="max-width: 520px;">
    <div class="modal-header">
      <div class="modal-title">📜 Braillify Serial Logs</div>
      <button class="modal-close-btn" onclick="closeLogsModal()">&times;</button>
    </div>

    <div class="logs-toolbar">
      <span id="logs-status-label">Live stream • Ready</span>
      <label style="display: flex; align-items: center; gap: 5px; cursor: pointer;">
        <input type="checkbox" id="logs-autoscroll" checked style="accent-color: var(--orange-dark);">
        Auto-scroll
      </label>
    </div>

    <pre class="logs-box" id="serial-logs-output">Waiting for serial output...</pre>

    <div class="fc-actions">
      <button type="button" class="fc-btn blue-btn" onclick="fetchSerialLogs(true)">🔄 Refresh</button>
      <button type="button" class="fc-btn green-btn" id="copy-logs-btn" onclick="copySerialLogs()">📋 Copy</button>
      <button type="button" class="fc-btn red-btn" onclick="clearSerialLogs()">🗑️ Clear</button>
    </div>
  </div>
</div>

<!-- TABBED DEVICE SETTINGS MODAL -->
<div class="modal-overlay" id="settings-modal" onclick="handleModalBackdropClick(event)">
  <div class="modal-content">
    <div class="modal-header">
      <div class="modal-title">⚙️ Device Settings</div>
      <button class="modal-close-btn" onclick="closeSettingsModal()">&times;</button>
    </div>

    <div class="settings-tab-nav">
      <button class="settings-tab-btn active" id="tab-btn-sound" onclick="switchSettingsTab('sound')">
        <span class="tab-icon">🔊</span>
        <span>Sound & Screen</span>
      </button>
      <button class="settings-tab-btn" id="tab-btn-tts" onclick="switchSettingsTab('tts')">
        <span class="tab-icon">🗣️</span>
        <span>TTS</span>
      </button>
      <button class="settings-tab-btn" id="tab-btn-wifi" onclick="switchSettingsTab('wifi')">
        <span class="tab-icon">📶</span>
        <span>Wi-Fi</span>
      </button>
      <button class="settings-tab-btn" id="tab-btn-updates" onclick="switchSettingsTab('updates')">
        <span class="tab-icon">⚡</span>
        <span>Updates</span>
      </button>
      <button class="settings-tab-btn" id="tab-btn-system" onclick="switchSettingsTab('system')">
        <span class="tab-icon">🔐</span>
        <span>System</span>
      </button>
    </div>

    <div class="settings-tab-pane active" id="tab-pane-sound">
      <div class="setting-group">
        <div class="setting-header">
          <span>☀️ LCD Backlight Brightness</span>
          <span id="brightness-val-label">100%</span>
        </div>
        <input type="range" id="brightness-slider" min="0" max="100" value="100" class="setting-slider" onchange="setBrightness(this.value)" oninput="document.getElementById('brightness-val-label').innerText=this.value+'%'">
      </div>

      <div class="setting-group" style="margin-bottom: 8px;">
        <div class="setting-header">
          <span>🔊 Buzzer Volume</span>
          <span id="volume-val-label">100%</span>
        </div>
        <input type="range" id="volume-slider" min="0" max="100" value="100" class="setting-slider" onchange="setVolume(this.value)" oninput="document.getElementById('volume-val-label').innerText = (this.value > 0 ? this.value + '%' : 'MUTED (0%)')">
      </div>

      <div class="setting-group">
        <div class="setting-header">
          <span>⏱️ LCD Standby Timeout</span>
          <span id="lcd-standby-label">Off (Always On)</span>
        </div>
        <select id="lcd-standby-select" class="setting-select" onchange="setLcdStandby(this.value)">
          <option value="0">Never (Always On)</option>
          <option value="15">15 Seconds</option>
          <option value="30">30 Seconds</option>
          <option value="60">1 Minute</option>
          <option value="120">2 Minutes</option>
          <option value="300">5 Minutes</option>
          <option value="600">10 Minutes</option>
        </select>
        <div style="font-size: 0.72rem; font-weight: 600; color: #57606a; margin-top: 4px;">
          Turns off the LCD backlight when idle and wakes automatically on keypad or web activity.
        </div>
      </div>

      <div class="setting-group" style="background: var(--bg); border: 2px solid var(--border); border-radius: 8px; padding: 10px 12px; margin-top: 14px; margin-bottom: 4px;">
        <div style="display: flex; justify-content: space-between; align-items: center; gap: 10px;">
          <div>
            <div style="font-size: 0.85rem; font-weight: 800; color: var(--text);">⠿ LCD Braille Pattern Mode</div>
            <div style="font-size: 0.72rem; font-weight: 600; color: #57606a; margin-top: 2px;">
              Show text on Row 1 and 6-dot cells on Row 2 (or hold <strong>*</strong>)
            </div>
          </div>
          <input type="checkbox" id="brailleLcdModeToggle" onchange="setBrailleLcdMode(this.checked)" style="width: 22px; height: 22px; accent-color: var(--orange-dark); cursor: pointer; flex-shrink: 0;">
        </div>
      </div>

      <div class="settings-display-row">
        <button type="button" class="btn-update green-btn" id="settings-dark-mode-btn" onclick="toggleDarkMode()" title="Toggle Dark Mode">
          <span class="dm-icon">🌙</span>
          <span class="dm-label">Dark Mode</span>
        </button>
        <button type="button" class="btn-update yellow-btn" id="settings-fullscreen-btn" onclick="toggleFullscreen()" title="Toggle Fullscreen">
          <svg class="fs-icon" viewBox="0 0 24 24"><path d="M7 14H5v5h5v-2H7v-3zm-2-4h2V7h3V5H5v5zm12 7h-3v2h5v-5h-2v3zM14 5v2h3v3h2V5h-5z"/></svg>
          <span class="fs-label">Fullscreen</span>
        </button>
      </div>
    </div>

    <div class="settings-tab-pane" id="tab-pane-tts">
      <div class="setting-group">
        <div class="setting-header">
          <span>🗣️ Speech Mode</span>
        </div>
        <select id="tts-mode-select" class="setting-select" onchange="setTtsMode(this.value)">
          <option value="1">Mode 1: Speak Char + Full Word on Space</option>
          <option value="2">Mode 2: Speak Full Word Only (after space)</option>
          <option value="3">Mode 3: Speak Full Buffer Line</option>
          <option value="0">Mode 0: Web Speech TTS Disabled</option>
        </select>
      </div>

      <div class="setting-group">
        <div class="setting-header">
          <span>🗣️ TTS Language</span>
          <span id="tts-lang-label">Auto</span>
        </div>
        <select id="tts-lang-select" class="setting-select" onchange="setTtsLang(this.value)">
          <option value="auto">Auto (Match Braille Mode)</option>
          <option value="en-US">English (US)</option>
          <option value="en-GB">English (UK)</option>
          <option value="fil-PH">Filipino (Philippines)</option>
        </select>
        <div style="font-size: 0.72rem; font-weight: 600; color: #57606a; margin-top: 4px;">
          Sets the spoken accent and pronunciation engine for Read Aloud and typing feedback.
        </div>
      </div>

      <div class="setting-group" style="margin-bottom: 8px;">
        <div class="setting-header">
          <span>⚡ Speech Rate / Speed</span>
          <span id="speech-rate-label">1.0x</span>
        </div>
        <input type="range" id="speech-rate-slider" min="0.5" max="2.0" step="0.1" value="1.0" class="setting-slider" oninput="document.getElementById('speech-rate-label').innerText=this.value+'x'">
      </div>
    </div>

    <div class="settings-tab-pane" id="tab-pane-wifi">
      <div class="wifi-status-info" id="wifi-status-label">AP Mode Active (192.168.4.1)</div>

      <div class="section-title" style="margin-bottom: 6px;">Saved Networks</div>
      <div class="wifi-list" id="saved-wifi-list" style="max-height: 120px; margin-bottom: 12px;">
        <div class="wifi-item" style="justify-content:center;color:#57606a;">Loading saved networks...</div>
      </div>

      <div class="fc-actions" style="margin-bottom:10px;">
        <button class="fc-btn" onclick="scanWifiNetworks()">🔍 Scan Available Wi-Fi</button>
      </div>

      <div class="wifi-list" id="wifi-list">
        <div class="wifi-item" style="justify-content:center;color:#57606a;">Click Scan to search networks</div>
      </div>

      <div class="wifi-input-group">
        <input type="text" id="wifi-ssid" class="wifi-input" placeholder="Wi-Fi SSID (Network Name)">
        <div class="password-wrap">
          <input type="password" id="wifi-pass" class="wifi-input" placeholder="Wi-Fi Password">
          <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['wifi-pass'], this)" aria-label="Show password" title="Show password"></button>
        </div>
      </div>

      <div class="fc-actions">
        <button class="fc-btn green-btn" onclick="connectWifi()">Save & Connect</button>
      </div>
    </div>

    <div class="settings-tab-pane" id="tab-pane-updates">
      <div class="setting-group" style="background: var(--bg); border: 2px solid var(--border); border-radius: 8px; padding: 12px; margin-bottom: 16px; text-align: left;">
        <div style="display: flex; justify-content: space-between; align-items: center; gap: 10px;">
          <div>
            <div style="font-size: 0.85rem; font-weight: 800; color: var(--text);">🔄 Auto-Update on Startup</div>
            <div style="font-size: 0.72rem; font-weight: 600; color: #57606a; margin-top: 2px;">
              Scrolls update prompt on LCD at boot (<strong>ENTER #</strong> = Update, <strong>SPACE 0</strong> = Cancel)
            </div>
          </div>
          <input type="checkbox" id="auto-update-toggle" onchange="setAutoUpdate(this.checked)" style="width: 22px; height: 22px; accent-color: var(--orange-dark); cursor: pointer; flex-shrink: 0;">
        </div>
      </div>

      <div class="ota-section" style="margin-bottom: 14px;">
        <div class="setting-header" style="margin-bottom:8px;"><span>☁️ Online Firmware Update</span></div>
        <p style="font-size: 0.8rem; color: #57606a; margin-bottom: 12px; font-weight: 600;">Check GitHub releases for the latest firmware binary over Wi-Fi.</p>
        <button id="ota-btn" onclick="triggerOtaUpdate()" class="btn-update green-btn">
          ⚡ Check &amp; Update Firmware (GitHub OTA)
        </button>
        <div id="ota-status"></div>
      </div>

      <div class="ota-section" style="border-top: 2px dashed var(--border); padding-top: 14px;">
        <div class="setting-header" style="margin-bottom:8px;"><span>📦 Manual Firmware Update</span></div>
        <p style="font-size: 0.8rem; color: #57606a; margin-bottom: 12px; font-weight: 600;">Flash a compiled <code>.bin</code> firmware file directly from your device without internet.</p>
        <a href="/update" class="btn-update" style="background: var(--blue-light); color: var(--blue); text-decoration: none;">
          📂 Upload Firmware File (.bin)
        </a>
      </div>
    </div>

    <div class="settings-tab-pane" id="tab-pane-system">
      <div class="setting-group" style="margin-bottom: 16px;">
        <div class="setting-header" style="margin-bottom: 8px;"><span>🔐 Security & Authentication</span></div>
        <div class="wifi-input-group" style="margin-bottom: 8px;">
          <div style="display: flex; gap: 8px; width: 100%;">
            <div class="password-wrap" id="cfg-old-pin-wrap" style="flex: 1; min-width: 0;">
              <input type="password" maxlength="4" id="cfg-old-pin" class="wifi-input" inputmode="numeric" pattern="[0-9]*" placeholder="Old PIN">
              <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['cfg-old-pin'], this)" aria-label="Show Old PIN" title="Show Old PIN"></button>
            </div>
            <div class="password-wrap" style="flex: 1; min-width: 0;">
              <input type="password" maxlength="4" id="cfg-pin" class="wifi-input" inputmode="numeric" pattern="[0-9]*" placeholder="New PIN">
              <button type="button" class="eye-toggle-btn" onclick="togglePasswordVisibility(['cfg-pin'], this)" aria-label="Show New PIN" title="Show New PIN"></button>
            </div>
          </div>
          <input type="text" id="cfg-sec-q" class="wifi-input" placeholder="Security Question">
          <input type="text" id="cfg-sec-a" class="wifi-input" placeholder="Security Answer">
        </div>
        <button onclick="updateSecurityConfigFromSettings()" class="btn-update green-btn">
          💾 Save Security Preferences
        </button>
      </div>

      <div class="setting-group" style="border-top: 2px dashed var(--border); padding-top: 14px; margin-top: 14px;">
        
        <div style="display: flex; gap: 8px;">
          <button onclick="closeSettingsModal(); openWizardModal();" class="btn-update blue-btn" style="margin-bottom: 12px;">
            🪄 Re-run Setup Wizard
          </button>

          <button onclick="closeSettingsModal(); openLogsModal();" class="btn-update blue-btn" style="margin-bottom: 12px;">
            📜 View Logs
          </button>
        </div>

        <div style="display: flex; gap: 8px; margin-bottom: 10px;">
          <button onclick="setPowerState('off')" class="btn-update red-btn">
            🌙 Sleep
          </button>
          <button onclick="setPowerState('on')" class="btn-update green-btn">
            ☀️ Turn On
          </button>
          <button onclick="rebootEsp32()" class="btn-update yellow-btn">
            🔄 Reboot
          </button>
        </div>

        <button onclick="triggerFactoryReset()" class="btn-update red-btn">
          💣 Factory Reset Device
        </button>
      </div>
    </div>
  </div>
</div>

<!-- Flashcard Practice Modal -->
<div class="modal-overlay" id="flashcard-modal" onclick="handleModalBackdropClick(event)">
  <div class="modal-content">
    <div class="modal-header">
      <div class="modal-title">🎓 Flashcard Practice</div>
      <button class="modal-close-btn" onclick="closeFlashcardModal()">&times;</button>
    </div>
    <div class="fc-scores">
      <div class="fc-score-badge">SCORE: <span id="fc-score">0</span></div>
      <div class="fc-score-badge">STREAK: <span id="fc-streak">0</span></div>
    </div>
    <div class="fc-card-display">
      <div class="fc-target-label">TYPE THIS CHARACTER</div>
      <div class="fc-target-char" id="fc-target">A</div>
      <div class="fc-trigger-info" id="fc-trigger-info">AUTO Mode Trigger: Dot 6 (⠠)</div>
      <div class="fc-dot-grid" id="fc-dot-grid" title="Tap dots or use keypad">
        <button type="button" class="fc-dot-btn" id="fcdot1" onclick="sendKey('2')">1</button>
        <button type="button" class="fc-dot-btn" id="fcdot4" onclick="sendKey('3')">4</button>
        <button type="button" class="fc-dot-btn" id="fcdot2" onclick="sendKey('5')">2</button>
        <button type="button" class="fc-dot-btn" id="fcdot5" onclick="sendKey('6')">5</button>
        <button type="button" class="fc-dot-btn" id="fcdot3" onclick="sendKey('8')">3</button>
        <button type="button" class="fc-dot-btn" id="fcdot6" onclick="sendKey('9')">6</button>
      </div>
      <div class="fc-hint-box" id="fc-hint">Hint: <span class="fc-hint-braille" id="fc-hint-braille">⠠⠁</span></div>
    </div>
    <div class="fc-status-msg" id="fc-status">Set dots on keypad & press ENTER (#)</div>
    <div class="fc-actions" style="margin-bottom: 8px;">
      <button class="fc-btn green-btn" onclick="sendKey('#')">↵ Enter (#)</button>
      <button class="fc-btn red-btn" onclick="if(currentBits > 0) sendKey('D')">⌫ Clear Dots</button>
    </div>
    <div class="fc-actions">
      <button class="fc-btn yellow-btn" onclick="toggleFlashcardHint()">Toggle Hint</button>
      <button class="fc-btn blue-btn" onclick="nextFlashcardTarget()">Skip / Next</button>
    </div>
  </div>
</div>

<!-- Camera OCR Scanner Modal -->
<div class="modal-overlay" id="camera-modal" onclick="handleModalBackdropClick(event)">
  <div class="modal-content">
    <div class="modal-header">
      <div class="modal-title">📷 Cloud Vision OCR</div>
      <button class="modal-close-btn" onclick="closeCameraModal()">&times;</button>
    </div>
    
    <div class="camera-box">
      <video id="camera-stream" class="camera-video" autoplay playsinline></video>
      <canvas id="ocr-canvas" style="display:none;"></canvas>
    </div>

    <div class="ocr-status" id="ocr-status-label">Align printed text & click Capture</div>

    <input type="file" id="camera-capture-input" accept="image/*" capture="environment" style="display:none;" onchange="handleFileSelect(event)">
    <input type="file" id="gallery-file-input" accept="image/*" style="display:none;" onchange="handleFileSelect(event)">

    <div class="fc-actions">
      <button class="fc-btn green-btn" onclick="openNativeCamera()">📸 Capture & Scan</button>
      <button class="fc-btn yellow-btn" onclick="openNativeGallery()">📁 Choose Image</button>
    </div>
  </div>
</div>

<script>
let sessionPin = sessionStorage.getItem('braillify_pin') || "";
let isAuthenticated = false;
let currentBits = 0;
let currentFullText = "";
let currentCursorPos = 0;
let currentSelStart = 0;
let currentSelEnd = 0;
let currentTtsMode = 1;
let currentContractionMode = 0;
let activeDeckPage = 0;
let selectedSlot = 1;
let lastUtteranceText = "";
let currentShowBrailleLcd = false;
let deviceHasPin = false;
let wifiBusyUntil = 0;

let isSelecting = false;
let selectionAnchor = -1;

// Touch scroll vs hold-to-select & caret handles state
let touchHoldTimer = null;
let touchStartClientX = 0;
let touchStartClientY = 0;
let touchIsScrolling = false;
let touchLongPressFired = false;
let activeCaretHandle = null;

let lastSpokenText = "";
let lastSpokenCursor = 0;
let lastReadAloudSeq = null;
let isFirstStateUpdate = true;
let hasSetupWizardPrompted = false;

let holdTimer = null;
let repeatInterval = null;

const FS_ENTER_PATH = 'M7 14H5v5h5v-2H7v-3zm-2-4h2V7h3V5H5v5zm12 7h-3v2h5v-5h-2v3zM14 5v2h3v3h2V5h-5z';
const FS_EXIT_PATH  = 'M5 16h3v3h2v-5H5v2zm3-8H5v2h5V5H8v3zm6 11h2v-3h3v-2h-5v5zm2-11V5h-2v5h5V8h-3z';

function applyDarkModeState(enabled) {
  document.documentElement.classList.toggle('dark-mode', enabled);
  if (document.body) {
    document.body.classList.toggle('dark-mode', enabled);
  }

  const themeMeta = document.getElementById('theme-color-meta');
  if (themeMeta) {
    themeMeta.setAttribute('content', enabled ? '#121418' : '#f4f5ff');
  }

  const icon = enabled ? '☀️' : '🌙';
  const title = enabled ? 'Switch to Light Mode' : 'Switch to Dark Mode';

  const headerBtn = document.getElementById('dark-mode-btn');
  if (headerBtn) {
    headerBtn.textContent = icon;
    headerBtn.title = title;
  }

  const settingsBtn = document.getElementById('settings-dark-mode-btn');
  if (settingsBtn) {
    settingsBtn.title = title;
    const iconEl = settingsBtn.querySelector('.dm-icon');
    const labelEl = settingsBtn.querySelector('.dm-label');
    if (iconEl) iconEl.textContent = icon;
    if (labelEl) labelEl.textContent = enabled ? 'Light Mode' : 'Dark Mode';
  }
}

function toggleDarkMode() {
  const isDark =
    document.documentElement.classList.contains('dark-mode') ||
    (document.body && document.body.classList.contains('dark-mode'));
  const next = !isDark;
  applyDarkModeState(next);
  try { localStorage.setItem('braillify_dark_mode', next ? '1' : '0'); } catch (e) {}
}

function updateFullscreenButtonUI() {
  const isFs = Boolean(document.fullscreenElement || document.webkitFullscreenElement);
  const pathHtml = `<path d="${isFs ? FS_EXIT_PATH : FS_ENTER_PATH}"/>`;
  const title = isFs ? 'Exit Fullscreen' : 'Enter Fullscreen';

  const headerBtn = document.getElementById('fullscreen-btn');
  const headerIcon = document.getElementById('fullscreen-icon');
  if (headerIcon) headerIcon.innerHTML = pathHtml;
  if (headerBtn) headerBtn.title = title;

  const settingsBtn = document.getElementById('settings-fullscreen-btn');
  if (settingsBtn) {
    settingsBtn.title = title;
    const iconEl = settingsBtn.querySelector('.fs-icon');
    const labelEl = settingsBtn.querySelector('.fs-label');
    if (iconEl) iconEl.innerHTML = pathHtml;
    if (labelEl) labelEl.textContent = isFs ? 'Exit Fullscreen' : 'Fullscreen';
  }
}

function toggleFullscreen() {
  const docEl = document.documentElement;
  const isFs = Boolean(document.fullscreenElement || document.webkitFullscreenElement);

  if (!isFs) {
    const req = docEl.requestFullscreen || docEl.webkitRequestFullscreen;
    if (req) {
      Promise.resolve(req.call(docEl)).catch(() => {});
    }
  } else {
    const exit = document.exitFullscreen || document.webkitExitFullscreen;
    if (exit) {
      Promise.resolve(exit.call(document)).catch(() => {});
    }
  }
}

document.addEventListener('fullscreenchange', updateFullscreenButtonUI);
document.addEventListener('webkitfullscreenchange', updateFullscreenButtonUI);

(function initDisplayToggles() {
  try {
    if (localStorage.getItem('braillify_dark_mode') === '1') {
      applyDarkModeState(true);
    }
  } catch (e) {}
  updateFullscreenButtonUI();
})();

let logsPollTimer = null;
let lastLogsText = "";

function openLogsModal() {
  const modal = document.getElementById('logs-modal');
  if (!modal) return;
  modal.classList.add('active');
  updateBodyScrollLock();
  fetchSerialLogs(true);
  clearInterval(logsPollTimer);
  logsPollTimer = setInterval(() => fetchSerialLogs(false), 1000);
}

function closeLogsModal() {
  const modal = document.getElementById('logs-modal');
  if (modal) modal.classList.remove('active');
  clearInterval(logsPollTimer);
  logsPollTimer = null;
  updateBodyScrollLock();
}

let isFetchingLogs = false;

async function fetchSerialLogs(forceScroll = false) {
  const outputEl = document.getElementById('serial-logs-output');
  const statusEl = document.getElementById('logs-status-label');
  const autoScrollEl = document.getElementById('logs-autoscroll');
  if (!outputEl || isFetchingLogs) return;

  if (DEV_MODE) {
    outputEl.textContent = '[BOOT] Braillify ESP32 ready\n[WIFI] Connected (RSSI -64 dBm)\n[MODE] AUTO (UEB G2)';
    if (statusEl) statusEl.textContent = 'Dev preview';
    return;
  }

  isFetchingLogs = true;
  try {
    const res = await fetchWithTimeout(withPin('/api/logs'), {}, 4000);
    if (res.status === 401) {
      syncPinLockState(true);
      throw new Error('Unauthorized (PIN required)');
    }
    if (!res.ok) throw new Error('HTTP ' + res.status);

    const contentType = res.headers.get('content-type') || '';
    let logText = '';
    if (contentType.includes('application/json')) {
      const data = await res.json();
      logText = Array.isArray(data) ? data.join('\n') : (data.logs || '');
    } else {
      logText = await res.text();
    }

    if (logText !== lastLogsText) {
      lastLogsText = logText;
      outputEl.textContent = logText || '(No serial logs recorded yet)';
      if (forceScroll || (autoScrollEl && autoScrollEl.checked)) {
        outputEl.scrollTop = outputEl.scrollHeight;
      }
    }
    if (statusEl) statusEl.textContent = 'Live • Updated ' + new Date().toLocaleTimeString();
  } catch (err) {
    if (statusEl) statusEl.textContent = `⚠️ Unable to fetch /api/logs (${err.message})`;
  } finally {
    isFetchingLogs = false;
  }
}

function copySerialLogs() {
  const outputEl = document.getElementById('serial-logs-output');
  const btn = document.getElementById('copy-logs-btn');
  const text = outputEl ? outputEl.textContent : '';
  if (!text) return;

  const onCopied = () => {
    if (!btn) return;
    btn.textContent = '✅ Copied!';
    setTimeout(() => { btn.textContent = '📋 Copy'; }, 1500);
  };

  if (navigator.clipboard && navigator.clipboard.writeText) {
    navigator.clipboard.writeText(text).then(onCopied).catch(() => fallbackCopyText(text, onCopied));
  } else {
    fallbackCopyText(text, onCopied);
  }
}

function clearSerialLogs() {
  lastLogsText = '';
  const outputEl = document.getElementById('serial-logs-output');
  if (outputEl) outputEl.textContent = '';
  fetch(withPin('/api/logs?clear=1')).catch(() => {});
}

function withPin(url) {
  if (!sessionPin) return url;
  const sep = url.includes("?") ? "&" : "?";
  return `${url}${sep}pin=${encodeURIComponent(sessionPin)}`;
}

function setLcdRowCells(elId, str) {
  const el = document.getElementById(elId);
  const chars = Array.from((str || '').padEnd(16, ' ').slice(0, 16));
  el.innerHTML = chars.map(ch => `<span>${ch === ' ' ? '&nbsp;' : ch}</span>`).join('');
}

/* ---------- LOCK TOUCHSCREEN ZOOM ---------- */
document.addEventListener('gesturestart', function (e) {
  e.preventDefault();
}, { passive: false });

document.addEventListener('touchmove', function (e) {
  if (e.touches.length > 1) {
    e.preventDefault();
  }
}, { passive: false });

let lastTouchEnd = 0;
document.addEventListener('touchend', function (e) {
  const now = Date.now();
  if (now - lastTouchEnd <= 300) {
    e.preventDefault();
  }
  lastTouchEnd = now;
}, { passive: false });

/* ---------- SLIDABLE KEYPAD DECK LOGIC ---------- */
const deckNames = ["Braille Keypad", "Editing Deck", "UEB Contractions Deck", "Files and Tools Deck"];

function goToDeck(idx) {
  const carousel = document.getElementById('keypad-carousel');
  if (!carousel) return;
  const clamped = Math.max(0, Math.min(3, idx));
  carousel.scrollTo({ left: clamped * carousel.clientWidth, behavior: 'smooth' });
  setActiveDeckUI(clamped, true);
}

function stepDeck(delta) {
  goToDeck(activeDeckPage + delta);
}

function setActiveDeckUI(idx, announce = false) {
  if (activeDeckPage === idx) return;
  activeDeckPage = idx;
  for (let i = 0; i < 4; i++) {
    const pill = document.getElementById('deck-pill-' + i);
    if (pill) {
      if (i === idx) pill.classList.add('active');
      else pill.classList.remove('active');
    }
  }
  if (navigator.vibrate) {
    try { navigator.vibrate(20); } catch (e) {}
  }
  if (announce && currentTtsMode > 0) {
    speakTextUtterance(deckNames[idx]);
  }
}

(function initDeckScrollObserver() {
  const carousel = document.getElementById('keypad-carousel');
  if (!carousel) return;
  let scrollTimeout = null;
  carousel.addEventListener('scroll', () => {
    clearTimeout(scrollTimeout);
    scrollTimeout = setTimeout(() => {
      const pageIdx = Math.round(carousel.scrollLeft / Math.max(1, carousel.clientWidth));
      if (pageIdx !== activeDeckPage && pageIdx >= 0 && pageIdx <= 3) {
        setActiveDeckUI(pageIdx, true);
      }
    }, 90);
  }, { passive: true });
})();

/* ---------- DECK COMMANDS & SHORTFORMS ---------- */
let starHoldTriggered = false;
let starHoldPending = false;

let localBanner0 = '';
let localBanner1 = '';
let localBannerUntil = 0;

function showLocalLcdBanner(line0, line1, durationMs = 1000) {
  localBanner0 = (line0 || '').padEnd(16, ' ').slice(0, 16);
  localBanner1 = (line1 || '').padEnd(16, ' ').slice(0, 16);
  localBannerUntil = Date.now() + durationMs;

  const l0 = document.getElementById('lcd-line0');
  const l1 = document.getElementById('lcd-line1');
  if (l0) l0.innerText = localBanner0;
  if (l1) l1.innerText = localBanner1;
}

function renderVirtualLcd(d) {
  if (!d) return;

  const row0Text = (d.lcd0 || "").padEnd(16, " ").slice(0, 16);
  const cursorPos = Number.isInteger(d.cursor) ? d.cursor : 0;

  const winStart = Number.isInteger(d.windowStart)
    ? d.windowStart
    : Math.max(0, cursorPos - 15);

  const l0 = document.getElementById('lcd-line0');
  const l1 = document.getElementById('lcd-line1');
  if (!l0 || !l1) return;

  // 1. Instant local banner when toggled/held from the website
  if (Date.now() < localBannerUntil) {
    l0.innerText = localBanner0;
    l1.innerText = localBanner1;
    return;
  }

  const raw0 = d.lcd0 || '';
  const raw1 = d.lcd1 || '';
  l0.innerText = raw0;

  // 2. Detect active ESP32 banner or text selection (show both lines from ESP32 as-is)
  const isSelection = (d.selStart !== undefined && d.selEnd !== undefined && d.selStart !== d.selEnd);
  const isEspBanner = !isSelection && d.showBrailleLcd && (d.bits || 0) === 0 && raw0 !== raw1;

  if (d.showBrailleLcd && !isSelection && !isEspBanner && Array.isArray(d.brailleArray)) {
    const text = d.displayText || d.fullText || '';
    const cursor = (typeof d.displayCursor === 'number') ? d.displayCursor : (d.cursor || 0);
    const len = text.length;
    const winStart = Math.max(0, Math.min(cursor - 1, Math.max(0, cursor - 14, len - 15)));

    let brailleRow = '';
    for (let i = 0; i < 16; i++) {
      const idx = winStart + i;
      if (idx < len) {
        const b = d.brailleArray[idx] || 0;
        brailleRow += b > 0 ? String.fromCharCode(0x2800 + b) : '\u2800';
      } else if (idx === cursor && (d.bits || 0) > 0) {
        brailleRow += String.fromCharCode(0x2800 + d.bits);
      } else {
        brailleRow += '\u2800';
      }
    }
    l1.innerText = brailleRow;
  } else {
    l1.innerText = raw1;
  }
}

function setBrailleLcdMode(enabled) {
  currentShowBrailleLcd = Boolean(enabled);
  const el = document.getElementById('brailleLcdModeToggle');
  if (el) el.checked = currentShowBrailleLcd;

  showLocalLcdBanner('Braille Pattern ', currentShowBrailleLcd ? 'LCD Mode: ON    ' : 'LCD Mode: OFF   ', 1000);
  sendCmd('set_braille_lcd', currentShowBrailleLcd ? 1 : 0);
}

function startKeyHold(k) {
  if (k === '*') {
    starHoldPending = true;
    starHoldTriggered = false;
    holdTimer = setTimeout(() => {
      holdTimer = null;
      starHoldTriggered = true;
      starHoldPending = false;
      sendCmd('toggle_braille_lcd');
      if (navigator.vibrate) { try { navigator.vibrate(35); } catch (e) {} }
    }, 750);
    return;
  }

  sendKey(k);
  if (['0', 'D', '7', 'C'].includes(k)) {
    holdTimer = setTimeout(() => { repeatInterval = setInterval(() => sendKey(k), 120); }, 600);
  }
}

function stopKeyHold() {
  if (holdTimer) { clearTimeout(holdTimer); holdTimer = null; }
  if (repeatInterval) { clearInterval(repeatInterval); repeatInterval = null; }
  if (starHoldPending) {
    starHoldPending = false;
    if (!starHoldTriggered) {
      sendKey('*');
    }
    starHoldTriggered = false;
  }
}

function confirmClearAll() {
  if (!currentFullText) return;
  sendCmd('clear');
  speakTextUtterance('Buffer cleared');
}

async function pasteFromClipboard() {
  let text = "";
  try {
    if (navigator.clipboard && navigator.clipboard.readText) {
      text = await navigator.clipboard.readText();
    }
  } catch (e) {}
  if (!text) {
    text = prompt("Paste or enter text to insert:") || "";
  }
  if (text.trim().length > 0) {
    fetch(withPin('/api/insert?text=' + encodeURIComponent(text)))
      .then(r => {
        if (r.status === 401) {
          // Optional: trigger PIN lock screen if unauthorized
          if (typeof showPinModal === 'function') showPinModal();
          throw new Error('Unauthorized');
        }
        return r.json();
      })
      .then(d => updateState(d))
      .catch(err => console.error('Insert failed:', err));
  }
}

function pushQwertyText() {
  const inp = document.getElementById('qwerty-push-input');
  if (!inp || !inp.value) return;
  const val = inp.value;
  inp.value = '';
  fetch(withPin('/api/insert?text=' + encodeURIComponent(val)))
    .then(r => r.json())
    .then(d => updateState(d));
}

function cycleContractionLang() {
  const nextMode = (currentContractionMode + 1) % 3;
  sendCmd('set_contraction_mode', nextMode);
  const labels = ["UEB Grade 2 Enabled", "Filipino Braille Enabled", "Grade 1 Uncontracted"];
  speakTextUtterance(labels[nextMode]);
}

function updateContractionBadge(mode) {
  currentContractionMode = mode;
  const badge = document.getElementById('con-mode-badge');
  const icon = document.getElementById('con-lang-icon');
  const btn = document.getElementById('con-lang-btn');
  if (mode === 0) {
    if (badge) badge.innerText = "UEB G2";
    if (icon) icon.innerText = "UEB";
    if (btn) btn.innerText = "GRADE 2";
  } else if (mode === 1) {
    if (badge) badge.innerText = "FIL G2";
    if (icon) icon.innerText = "FIL";
    if (btn) btn.innerText = "FILIPINO";
  } else {
    if (badge) badge.innerText = "G1 OFF";
    if (icon) icon.innerText = "G1";
    if (btn) btn.innerText = "UNCONTRACTED";
  }
}

function insertShortform(word) {
  const needsLeadingSpace = (currentFullText.length > 0 && currentCursorPos > 0 && currentFullText[currentCursorPos - 1] !== ' ');
  const payload = (needsLeadingSpace ? " " : "") + word + " ";
  fetch(withPin('/api/insert?text=' + encodeURIComponent(payload)))
    .then(r => r.json())
    .then(d => {
      updateState(d);
      speakTextUtterance(word);
    });
}

const cheatSheetItems = [
  { abbr: "ab", word: "about", lang: "UEB" }, { abbr: "abv", word: "above", lang: "UEB" },
  { abbr: "acc", word: "according", lang: "UEB" }, { abbr: "acr", word: "across", lang: "UEB" },
  { abbr: "adm", word: "administration", lang: "UEB" }, { abbr: "af", word: "after", lang: "UEB" },
  { abbr: "afn", word: "afternoon", lang: "UEB" }, { abbr: "afw", word: "afterward", lang: "UEB" },
  { abbr: "ag", word: "again", lang: "UEB" }, { abbr: "agst", word: "against", lang: "UEB" },
  { abbr: "alm", word: "almost", lang: "UEB" }, { abbr: "alr", word: "already", lang: "UEB" },
  { abbr: "alth", word: "although", lang: "UEB" }, { abbr: "altg", word: "altogether", lang: "UEB" },
  { abbr: "alw", word: "always", lang: "UEB" }, { abbr: "z", word: "as", lang: "UEB" },

  { abbr: "bb", word: "be", lang: "UEB" }, { abbr: "bbc", word: "because", lang: "UEB" },
  { abbr: "bbf", word: "before", lang: "UEB" }, { abbr: "bbh", word: "behind", lang: "UEB" },
  { abbr: "bbl", word: "below", lang: "UEB" }, { abbr: "bbn", word: "beneath", lang: "UEB" },
  { abbr: "bbs", word: "beside", lang: "UEB" }, { abbr: "bbt", word: "between", lang: "UEB" },
  { abbr: "bby", word: "beyond", lang: "UEB" }, { abbr: "bl", word: "blind", lang: "UEB" },
  { abbr: "brl", word: "braille", lang: "UEB" }, { abbr: "b", word: "but", lang: "UEB" },

  { abbr: "c", word: "can", lang: "UEB" }, { abbr: ">ch", word: "character", lang: "UEB" },
  { abbr: "ch", word: "child", lang: "UEB" }, { abbr: "chn", word: "children", lang: "UEB" },
  { abbr: "cccv", word: "conceive", lang: "UEB" }, { abbr: "cccvg", word: "conceiving", lang: "UEB" },
  { abbr: "cd", word: "could", lang: "UEB" },

  { abbr: ">d", word: "day", lang: "UEB" }, { abbr: "dcv", word: "deceive", lang: "UEB" },
  { abbr: "dcvg", word: "deceiving", lang: "UEB" }, { abbr: "dcl", word: "declare", lang: "UEB" },
  { abbr: "dclg", word: "declaring", lang: "UEB" }, { abbr: "d", word: "do", lang: "UEB" },

  { abbr: "ei", word: "either", lang: "UEB" }, { abbr: "en", word: "enough", lang: "UEB" },
  { abbr: ">e", word: "ever", lang: "UEB" },

  { abbr: ">f", word: "father", lang: "UEB" }, { abbr: "fst", word: "first", lang: "UEB" },
  { abbr: "fr", word: "friend", lang: "UEB" }, { abbr: "f", word: "from", lang: "UEB" },

  { abbr: "g", word: "go", lang: "UEB" }, { abbr: "gd", word: "good", lang: "UEB" },
  { abbr: "grt", word: "great", lang: "UEB" },

  { abbr: "h", word: "have", lang: "UEB" }, { abbr: ">h", word: "here", lang: "UEB" },
  { abbr: "herf", word: "herself", lang: "UEB" }, { abbr: "hmf", word: "himself", lang: "UEB" },
  { abbr: "in", word: "his", lang: "UEB" },

  { abbr: "imm", word: "immediate", lang: "UEB" }, { abbr: "x", word: "it", lang: "UEB" },
  { abbr: "xs", word: "its", lang: "UEB" }, { abbr: "xf", word: "itself", lang: "UEB" },

  { abbr: "j", word: "just", lang: "UEB" }, { abbr: ">k", word: "know", lang: "UEB" },
  { abbr: "k", word: "knowledge", lang: "UEB" },

  { abbr: "lr", word: "letter", lang: "UEB" }, { abbr: "l", word: "like", lang: "UEB" },
  { abbr: "ll", word: "little", lang: "UEB" }, { abbr: ">l", word: "lord", lang: "UEB" },

  { abbr: "m", word: "more", lang: "UEB" }, { abbr: ">m", word: "mother", lang: "UEB" },
  { abbr: "mch", word: "much", lang: "UEB" }, { abbr: "mst", word: "must", lang: "UEB" },
  { abbr: "myf", word: "myself", lang: "UEB" },

  { abbr: ">n", word: "name", lang: "UEB" }, { abbr: "nec", word: "necessary", lang: "UEB" },
  { abbr: "nei", word: "neither", lang: "UEB" }, { abbr: "n", word: "not", lang: "UEB" },

  { abbr: ">o", word: "one", lang: "UEB" }, { abbr: ">of", word: "oneself", lang: "UEB" },
  { abbr: ">ou", word: "ought", lang: "UEB" }, { abbr: "ourvs", word: "ourselves", lang: "UEB" },
  { abbr: "ou", word: "out", lang: "UEB" },

  { abbr: "-d", word: "ound", lang: "UEB" }, { abbr: "-t", word: "ount", lang: "UEB" },
  { abbr: "-e", word: "ance", lang: "UEB" }, { abbr: "-n", word: "sion", lang: "UEB" },
  { abbr: "-s", word: "less", lang: "UEB" }, { abbr: ">e", word: "ence", lang: "UEB" },
  { abbr: ">g", word: "ong", lang: "UEB" }, { abbr: ">l", word: "ful", lang: "UEB" },
  { abbr: ">n", word: "tion", lang: "UEB" }, { abbr: ">t", word: "ment", lang: "UEB" },
  { abbr: ">s", word: "ness", lang: "UEB" }, { abbr: ">y", word: "ity", lang: "UEB" },

  { abbr: "pd", word: "paid", lang: "UEB" }, { abbr: "p", word: "people", lang: "UEB" },
  { abbr: "percv", word: "perceive", lang: "UEB" }, { abbr: "percvg", word: "perceiving", lang: "UEB" },
  { abbr: "perh", word: "perhaps", lang: "UEB" },

  { abbr: ">q", word: "question", lang: "UEB" }, { abbr: "qk", word: "quick", lang: "UEB" },
  { abbr: "q", word: "quite", lang: "UEB" },

  { abbr: "r", word: "rather", lang: "UEB" }, { abbr: "rcv", word: "receive", lang: "UEB" },
  { abbr: "rcvg", word: "receiving", lang: "UEB" }, { abbr: "rjc", word: "rejoice", lang: "UEB" },
  { abbr: "rjcg", word: "rejoicing", lang: "UEB" }, { abbr: ">r", word: "right", lang: "UEB" },

  { abbr: "sd", word: "said", lang: "UEB" }, { abbr: "sh", word: "shall", lang: "UEB" },
  { abbr: "s", word: "so", lang: "UEB" }, { abbr: ">s", word: "some", lang: "UEB" },
  { abbr: "st", word: "still", lang: "UEB" }, { abbr: "sch", word: "such", lang: "UEB" },

  { abbr: "t", word: "that", lang: "UEB" }, { abbr: "themvs", word: "themselves", lang: "UEB" },
  { abbr: ">the", word: "there", lang: "UEB" }, { abbr: "th", word: "this", lang: "UEB" },
  { abbr: "-th", word: "those", lang: "UEB" }, { abbr: ">th", word: "through", lang: "UEB" },
  { abbr: "thyf", word: "thyself", lang: "UEB" }, { abbr: ">t", word: "time", lang: "UEB" },
  { abbr: "td", word: "today", lang: "UEB" }, { abbr: "tgr", word: "together", lang: "UEB" },
  { abbr: "tm", word: "tomorrow", lang: "UEB" }, { abbr: "tn", word: "tonight", lang: "UEB" },

  { abbr: ">u", word: "under", lang: "UEB" }, { abbr: "u", word: "us", lang: "UEB" },
  { abbr: "v", word: "very", lang: "UEB" },

  { abbr: "by", word: "was", lang: "UEB" }, { abbr: "gg", word: "were", lang: "UEB" },
  { abbr: ">wh", word: "where", lang: "UEB" }, { abbr: "wh", word: "which", lang: "UEB" },
  { abbr: "w", word: "will", lang: "UEB" }, { abbr: ">w", word: "work", lang: "UEB" },
  { abbr: "wd", word: "would", lang: "UEB" },

  { abbr: "y", word: "you", lang: "UEB" }, { abbr: ">y", word: "young", lang: "UEB" },
  { abbr: "yr", word: "your", lang: "UEB" }, { abbr: "yrf", word: "yourself", lang: "UEB" },
  { abbr: "yrvs", word: "yourselves", lang: "UEB" },

  { abbr: "ag", word: "ang", lang: "FIL" }, { abbr: "mg", word: "mga", lang: "FIL" },
  { abbr: "ng", word: "ng", lang: "FIL" }, { abbr: "s", word: "sa", lang: "FIL" },
  { abbr: "ky", word: "kay", lang: "FIL" }, { abbr: "at", word: "at", lang: "FIL" },
  { abbr: "na", word: "na", lang: "FIL" }, { abbr: "pa", word: "pa", lang: "FIL" },
  { abbr: "ba", word: "ba", lang: "FIL" }, { abbr: "ko", word: "ko", lang: "FIL" },
  { abbr: "mo", word: "mo", lang: "FIL" }, { abbr: "ni", word: "ni", lang: "FIL" },
  { abbr: "si", word: "si", lang: "FIL" }, { abbr: "ix", word: "ito", lang: "FIL" },
  { abbr: "iy", word: "iyon", lang: "FIL" }, { abbr: "ny", word: "niya", lang: "FIL" },
  { abbr: "sl", word: "sila", lang: "FIL" }, { abbr: "km", word: "kami", lang: "FIL" },
  { abbr: "ty", word: "tayo", lang: "FIL" }, { abbr: "kyo", word: "kayo", lang: "FIL" },
  { abbr: "hd", word: "hindi", lang: "FIL" }, { abbr: "oo", word: "oo", lang: "FIL" },
  { abbr: "bk", word: "bakit", lang: "FIL" }, { abbr: "pn", word: "paano", lang: "FIL" },
  { abbr: "sn", word: "saan", lang: "FIL" }, { abbr: "kl", word: "kailan", lang: "FIL" },
  { abbr: "sno", word: "sino", lang: "FIL" }, { abbr: "an", word: "ano", lang: "FIL" }
];

function openUebCheatModal() {
  document.getElementById('ueb-cheat-modal').classList.add('active');
  updateBodyScrollLock();
  filterCheatList();
}

function closeUebCheatModal() {
  document.getElementById('ueb-cheat-modal').classList.remove('active');
  updateBodyScrollLock();
}

function filterCheatList() {
  const q = (document.getElementById('ueb-search-input').value || '').toLowerCase();
  const list = document.getElementById('ueb-cheat-list');
  list.innerHTML = '';
  cheatSheetItems
    .filter(item => item.word.includes(q) || item.abbr.includes(q) || item.lang.toLowerCase().includes(q))
    .forEach(item => {
      const div = document.createElement('div');
      div.className = 'wifi-item';
      div.innerHTML = `<span><b>${item.word}</b> <small style="color:#57606a;">(${item.abbr})</small></span><span class="wifi-rssi">${item.lang}</span>`;
      div.onclick = () => {
        insertShortform(item.word);
        closeUebCheatModal();
      };
      list.appendChild(div);
    });
}

/* ---------- MULTI-SLOT STORAGE & EXPORT ---------- */
function selectMemorySlot(slotNum) {
  selectedSlot = slotNum;
  for (let i = 1; i <= 4; i++) {
    const p = document.getElementById('slot-pill-' + i);
    if (p) {
      if (i === slotNum) p.classList.add('active');
      else p.classList.remove('active');
    }
  }
  document.getElementById('slot-save-lbl').innerText = 'SAVE S' + slotNum;
  document.getElementById('slot-load-lbl').innerText = 'LOAD S' + slotNum;

  const saveBtn = document.getElementById('slot-save-btn');
  const loadBtn = document.getElementById('slot-load-btn');
  if (saveBtn) saveBtn.title = 'Save Text to Memory Slot ' + slotNum;
  if (loadBtn) loadBtn.title = 'Load Text from Memory Slot ' + slotNum;
}

document.querySelectorAll('button').forEach((btn) => {
  if (!btn.title) {
    if (btn.classList.contains('modal-close-btn')) {
      btn.title = 'Close Modal';
    } else {
      const label = btn.innerText.replace(/\s+/g, ' ').trim();
      if (label) btn.title = label;
    }
  }
});

function slotAction(op) {
  fetch(withPin(`/api/slot?op=${op}&slot=${selectedSlot}`))
    .then(r => r.json())
    .then(d => updateState(d));
}

function downloadNoteFile(ext) {
  if (!currentFullText || currentFullText.trim().length === 0) {
    alert('Buffer is empty. Type or load text before exporting.');
    return;
  }
  let content = currentFullText;
  if (ext === 'brf') {
    content = content.toUpperCase();
  }
  const blob = new Blob([content], { type: 'text/plain;charset=utf-8' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = `braillify_slot${selectedSlot}.${ext}`;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}

/* ---------- FLASHCARD DATASET ---------- */
const fcDataset = [
  {ch:'a', bits:1,  prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'b', bits:3,  prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'c', bits:9,  prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'d', bits:25, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'e', bits:17, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'f', bits:11, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'g', bits:27, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'h', bits:19, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'i', bits:10, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'j', bits:26, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'k', bits:5,  prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'l', bits:7,  prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'m', bits:13, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'n', bits:29, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'o', bits:21, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'p', bits:15, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'q', bits:31, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'r', bits:23, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'s', bits:14, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'t', bits:30, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'u', bits:37, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'v', bits:39, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'w', bits:58, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'x', bits:45, prefixBits:48, prefixName:'Text Ind > (⠰)'},
  {ch:'y', bits:61, prefixBits:48, prefixName:'Text Ind > (⠰)'}, {ch:'z', bits:53, prefixBits:48, prefixName:'Text Ind > (⠰)'},

  // Uppercase Letters (Capital Indicator: Dot 6)
  {ch:'A', bits:1,  prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'B', bits:3,  prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'C', bits:9,  prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'D', bits:25, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'E', bits:17, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'F', bits:11, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'G', bits:27, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'H', bits:19, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'I', bits:10, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'J', bits:26, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'K', bits:5,  prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'L', bits:7,  prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'M', bits:13, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'N', bits:29, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'O', bits:21, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'P', bits:15, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'Q', bits:31, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'R', bits:23, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'S', bits:14, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'T', bits:30, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'U', bits:37, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'V', bits:39, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'W', bits:58, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'X', bits:45, prefixBits:32, prefixName:'Dot 6 (⠠)'},
  {ch:'Y', bits:61, prefixBits:32, prefixName:'Dot 6 (⠠)'}, {ch:'Z', bits:53, prefixBits:32, prefixName:'Dot 6 (⠠)'},

  // Numbers (Number Indicator: Dots 3-4-5-6)
  {ch:'1', bits:1,  prefixBits:60, prefixName:'Num Ind # (⠼)'}, {ch:'2', bits:3,  prefixBits:60, prefixName:'Num Ind # (⠼)'},
  {ch:'3', bits:9,  prefixBits:60, prefixName:'Num Ind # (⠼)'}, {ch:'4', bits:25, prefixBits:60, prefixName:'Num Ind # (⠼)'},
  {ch:'5', bits:17, prefixBits:60, prefixName:'Num Ind # (⠼)'}, {ch:'6', bits:11, prefixBits:60, prefixName:'Num Ind # (⠼)'},
  {ch:'7', bits:27, prefixBits:60, prefixName:'Num Ind # (⠼)'}, {ch:'8', bits:19, prefixBits:60, prefixName:'Num Ind # (⠼)'},
  {ch:'9', bits:10, prefixBits:60, prefixName:'Num Ind # (⠼)'}, {ch:'0', bits:26, prefixBits:60, prefixName:'Num Ind # (⠼)'},

  // Special Characters (Special Indicator: Dots 4-5-6)
  {ch:'?', bits:38, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}, {ch:'!', bits:22, prefixBits:56, prefixName:'Spec Ind $ (⠸)'},
  {ch:'&', bits:47, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}, {ch:',', bits:2,  prefixBits:56, prefixName:'Spec Ind $ (⠸)'},
  {ch:'.', bits:50, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}, {ch:';', bits:6,  prefixBits:56, prefixName:'Spec Ind $ (⠸)'},
  {ch:':', bits:18, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}, {ch:'@', bits:44, prefixBits:56, prefixName:'Spec Ind $ (⠸)'},
  {ch:'*', bits:20, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}, {ch:'/', bits:12, prefixBits:56, prefixName:'Spec Ind $ (⠸)'},
  {ch:'\'', bits:4, prefixBits:56, prefixName:'Spec Ind $ (⠸)'}
];

let fcTargetIndex = -1;
let fcScore = 0;
let fcStreak = 0;
let fcShowHint = false;
let fcPrevHadPrefix = false;
let fcPrevBits = 0;
let lastEvaluatedTextLen = 0;
let currentBrightness = 100;
let currentVolume = 100;

(function breakoutCaptivePortal() {
  const ua = navigator.userAgent || '';
  const isAndroid = /Android/i.test(ua);
  const isWebView = /wv|Android.*Version\/[0-9]\.[0-9]|FBAN|FBAV/i.test(ua);
  const portalHost = 'braillify.local';

  if (isAndroid && (isWebView || !window.speechSynthesis)) {
    window.location.href = 'intent://' + portalHost + '/#Intent;scheme=http;action=android.intent.action.VIEW;end;';
  } else if (window.location.hostname === '192.168.4.1') {
    window.location.replace('http://' + portalHost + '/');
  }
})();

function updateBodyScrollLock() {
  const anyModalActive = document.querySelector('.modal-overlay.active');
  if (anyModalActive) {
    document.body.classList.add('modal-open');
  } else {
    document.body.classList.remove('modal-open');
  }
}

function openWizardModal() {
  nextWizardStep(1);
  document.getElementById('wizard-modal').classList.add('active');
  updateBodyScrollLock();
}

function closeWizardModal() {
  document.getElementById('wizard-modal').classList.remove('active');
  updateBodyScrollLock();
}

function nextWizardStep(stepNum) {
  for (let i = 1; i <= 6; i++) {
    const stepEl = document.getElementById('wstep-' + i);
    const dotEl = document.getElementById('wdot-' + i);
    if (stepEl) stepEl.classList.remove('active');
    if (dotEl) {
      dotEl.classList.remove('active');
      if (i < stepNum) dotEl.classList.add('completed');
    }
  }
  const targetStep = document.getElementById('wstep-' + stepNum);
  const targetDot = document.getElementById('wdot-' + stepNum);
  if (targetStep) targetStep.classList.add('active');
  if (targetDot) targetDot.classList.add('active');
}

function prevWizardStep(stepNum) {
  nextWizardStep(stepNum);
}

function saveWizardSecurity() {
  const pin = document.getElementById('w-pin-input').value.trim();
  const q = document.getElementById('w-sec-q-input').value.trim();
  const a = document.getElementById('w-sec-a-input').value.trim();

  if (!/^\d{4}$/.test(pin) || !q || !a) {
    alert('Please enter a valid 4-digit PIN, security question, and answer.');
    return;
  }

  const url = deviceHasPin
  ? withPin(`/api/save_security?newPin=${encodeURIComponent(pin)}&secQ=${encodeURIComponent(q)}&secA=${encodeURIComponent(a)}`)
  : `/api/save_security?pin=${encodeURIComponent(pin)}&secQ=${encodeURIComponent(q)}&secA=${encodeURIComponent(a)}`;

  fetch(url)
    .then(r => {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      return r.json();
    })
    .then(() => {
      // Persist PIN for subsequent protected API calls (/api/scan, /api/connect, etc.)
      sessionPin = pin;
      sessionStorage.setItem('braillify_pin', pin);
      sessionStorage.setItem('braillify_authed', 'true');
      isAuthenticated = true;
      deviceHasPin = true;
      nextWizardStep(5);
    })
    .catch(() => alert('Failed to save security preferences.'));
}

async function updateSecurityConfigFromSettings() {
  const oldPin = (document.getElementById('cfg-old-pin').value || '').trim();
  const newPin = (document.getElementById('cfg-pin').value || '').trim();
  const q = (document.getElementById('cfg-sec-q').value || '').trim();
  const a = (document.getElementById('cfg-sec-a').value || '').trim();

  if (deviceHasPin && !/^\d{4}$/.test(oldPin)) {
    alert('Please enter your current 4-digit Old PIN.');
    return;
  }

  if (!/^\d{4}$/.test(newPin) || !q || !a) {
    alert('Please enter a valid 4-digit New PIN, security question, and answer.');
    return;
  }

  try {
    if (deviceHasPin || oldPin.length > 0) {
      const verifyRes = await fetch('/api/verify_pin?pin=' + encodeURIComponent(oldPin));
      if (!verifyRes.ok) {
        alert('❌ Incorrect Old PIN.');
        return;
      }
      sessionPin = oldPin;
      sessionStorage.setItem('braillify_pin', oldPin);
    }

    // 2. Authenticate with current PIN via withPin() and send newPin
    const baseUrl = `/api/save_security?newPin=${encodeURIComponent(newPin)}&secQ=${encodeURIComponent(q)}&secA=${encodeURIComponent(a)}`;
    const saveUrl = deviceHasPin ? withPin(baseUrl) : `/api/save_security?pin=${encodeURIComponent(newPin)}&secQ=${encodeURIComponent(q)}&secA=${encodeURIComponent(a)}`;

    const saveRes = await fetch(saveUrl);
    if (!saveRes.ok) throw new Error('HTTP ' + saveRes.status);
    const d = await saveRes.json();

    sessionPin = newPin;
    sessionStorage.setItem('braillify_pin', newPin);
    sessionStorage.setItem('braillify_authed', 'true');
    isAuthenticated = true;
    deviceHasPin = true;

    alert('✅ ' + (d.msg || 'Security preferences and new PIN saved!'));
    document.getElementById('cfg-old-pin').value = '';
    document.getElementById('cfg-pin').value = '';
    document.getElementById('cfg-sec-q').value = '';
    document.getElementById('cfg-sec-a').value = '';
  } catch (err) {
    alert('❌ Failed to update security preferences.');
  }
}

function syncPinLockState(hasPin) {
  sessionPin = sessionStorage.getItem('braillify_pin') || "";
  const isAuthed = sessionStorage.getItem('braillify_authed') === 'true' && (!hasPin || sessionPin.length === 4);
  const lockModal = document.getElementById('pin-lock-modal');

  if (!hasPin || isAuthed) {
    isAuthenticated = true;
    if (lockModal) lockModal.classList.remove('active');
  } else {
    isAuthenticated = false;
    const wasHidden = lockModal && !lockModal.classList.contains('active');
    if (lockModal) lockModal.classList.add('active');

    if (wasHidden) {
      setTimeout(() => {
        const d1 = document.getElementById('pin-d1');
        if (d1) d1.focus();
      }, 60);
    }
  }
  updateBodyScrollLock();
}

[1, 2, 3, 4].forEach((idx) => {
  const el = document.getElementById('pin-d' + idx);
  if (!el) return;
  el.addEventListener('keydown', (e) => {
    if (e.key === 'Backspace' && el.value === '' && idx > 1) {
      const prev = document.getElementById('pin-d' + (idx - 1));
      if (prev) {
        prev.value = '';
        prev.focus();
      }
    } else if (e.key === 'Enter') {
      submitPinAuth();
    }
  });
});

function focusNextPin(currentIdx) {
  const current = document.getElementById('pin-d' + currentIdx);
  if (current.value.length === 1 && currentIdx < 4) {
    document.getElementById('pin-d' + (currentIdx + 1)).focus();
  }
  if (currentIdx === 4 && current.value.length === 1) {
    submitPinAuth();
  }
}

const EYE_OPEN_SVG = '<svg viewBox="0 0 24 24"><path d="M12 4.5C7 4.5 2.73 7.61 1 12c1.73 4.39 6 7.5 11 7.5s9.27-3.11 11-7.5c-1.73-4.39-6-7.5-11-7.5zM12 17c-2.76 0-5-2.24-5-5s2.24-5 5-5 5 2.24 5 5-2.24 5-5 5zm0-8c-1.66 0-3 1.34-3 3s1.34 3 3 3 3-1.34 3-3-1.34-3-3-3z"/></svg>';
const EYE_OFF_SVG  = '<svg viewBox="0 0 24 24"><path d="M12 7c2.76 0 5 2.24 5 5 0 .65-.13 1.26-.36 1.83l2.92 2.92c1.51-1.26 2.7-2.89 3.43-4.75-1.73-4.39-6-7.5-11-7.5-1.4 0-2.74.25-3.98.7l2.16 2.16C10.74 7.13 11.35 7 12 7zM2 4.27l2.28 2.28.46.46C3.08 8.3 1.78 10.02 1 12c1.73 4.39 6 7.5 11 7.5 1.55 0 3.03-.3 4.38-.84l.42.42L19.73 22 21 20.73 3.27 3 2 4.27zM7.53 9.8l1.55 1.55c-.05.21-.08.43-.08.65 0 1.66 1.34 3 3 3 .22 0 .44-.03.65-.08l1.55 1.55c-.67.33-1.41.53-2.2.53-2.76 0-5-2.24-5-5 0-.79.2-1.53.53-2.2zm4.31-.78l3.15 3.15.02-.16c0-1.66-1.34-3-3-3l-.17.01z"/></svg>';

function togglePasswordVisibility(inputIds, btnEl) {
  const inputs = inputIds.map(id => document.getElementById(id)).filter(Boolean);
  if (!inputs.length) return;

  const isCurrentlyHidden = inputs[0].type === 'password';
  const nextType = isCurrentlyHidden ? 'text' : 'password';

  inputs.forEach(inp => { inp.type = nextType; });

  if (btnEl) {
    btnEl.innerHTML = isCurrentlyHidden ? EYE_OFF_SVG : EYE_OPEN_SVG;
    const label = isCurrentlyHidden ? 'Hide password' : 'Show password';
    btnEl.setAttribute('aria-label', label);
    btnEl.title = label;
  }
}

document.querySelectorAll('.eye-toggle-btn, .pin-eye-btn').forEach(btn => {
  btn.innerHTML = EYE_OPEN_SVG;
});

function submitPinAuth() {
  const p1 = document.getElementById('pin-d1').value;
  const p2 = document.getElementById('pin-d2').value;
  const p3 = document.getElementById('pin-d3').value;
  const p4 = document.getElementById('pin-d4').value;
  const fullPin = p1 + p2 + p3 + p4;

  const errMsg = document.getElementById('pin-error-msg');
  if (fullPin.length !== 4) {
    errMsg.innerText = 'Please enter all 4 digits.';
    return;
  }

  fetch('/api/verify_pin?pin=' + encodeURIComponent(fullPin))
    .then(r => {
      if (!r.ok) throw new Error('Incorrect PIN');
      return r.json();
    })
    .then(data => {
      sessionPin = fullPin;
      sessionStorage.setItem('braillify_pin', fullPin); // use newPin in submitForgotPinReset
      sessionStorage.setItem('braillify_authed', 'true');
      isAuthenticated = true;
      const lockModal = document.getElementById('pin-lock-modal');
      if (lockModal) lockModal.classList.remove('active');
      updateBodyScrollLock();
      
      speakTextUtterance('Connected to Braillify', true);
    })
    .catch(() => {
      errMsg.innerText = '❌ Incorrect PIN. Try again.';
      document.getElementById('pin-d1').value = '';
      document.getElementById('pin-d2').value = '';
      document.getElementById('pin-d3').value = '';
      document.getElementById('pin-d4').value = '';
      document.getElementById('pin-d1').focus();
    });
}

function showForgotPinView() {
  document.getElementById('pin-entry-view').style.display = 'none';
  document.getElementById('pin-forgot-view').style.display = 'block';

  fetch('/api/get_sec_question')
    .then(r => r.json())
    .then(d => {
      document.getElementById('forgot-sec-question').innerText = d.question || 'No security question set.';
    });
}

function hideForgotPinView() {
  document.getElementById('pin-forgot-view').style.display = 'none';
  document.getElementById('pin-entry-view').style.display = 'block';
}

function submitForgotPinReset() {
  const ans = document.getElementById('forgot-answer-input').value;
  const newPin = document.getElementById('forgot-new-pin').value;

  if (!ans || newPin.length !== 4) {
    alert('Please enter your security answer and a new 4-digit PIN.');
    return;
  }

  fetch(`/api/reset_pin?answer=${encodeURIComponent(ans)}&newPin=${encodeURIComponent(newPin)}`)
    .then(r => {
      if (!r.ok) throw new Error('Reset failed');
      return r.json();
    })
    .then(d => {
      sessionPin = newPin;
      sessionStorage.setItem('braillify_pin', newPin);
      sessionStorage.setItem('braillify_authed', 'true');
      isAuthenticated = true;
      document.getElementById('pin-lock-modal').classList.remove('active');
      updateBodyScrollLock();
      alert('✅ ' + d.msg);
    })
    .catch(() => {
      alert('❌ Incorrect security answer. Reset failed.');
    });
}

function triggerFactoryReset() {
  const confirmPin = prompt('⚠️ FACTORY RESET WARNING:\nThis will permanently erase all Wi-Fi credentials, PIN security, and memory.\n\nEnter your 4-digit PIN to confirm:');
  if (!confirmPin) return;

  fetch('/api/factory_reset?pin=' + encodeURIComponent(confirmPin))
    .then(r => {
      if (!r.ok) throw new Error('Incorrect PIN');
      return r.json();
    })
    .then(d => {
      alert('💣 ' + (d.status || 'Factory reset authorized. ESP32 is wiping data...'));
      setTimeout(() => location.reload(), 3000);
    })
    .catch(() => alert('❌ Factory Reset failed: Incorrect PIN.'));
}

function connectWifiFromWizard() {
  wifiBusyUntil = Date.now() + 10000;
  const ssid = document.getElementById('w-wifi-ssid').value;
  const pass = document.getElementById('w-wifi-pass').value;
  if(!ssid){ alert('Please enter a Wi-Fi SSID'); return; }

  fetch(`/api/connect?ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}`)
    .then(r => r.json())
    .then(d => { alert(d.status || 'Connecting Wi-Fi...'); });
}

function finishWizardSetup() {
  fetch(withPin('/api/finish_setup'))
    .then(r => r.json())
    .then(() => {
      closeWizardModal();
      speakTextUtterance('Braillify Setup Complete!', true);
    })
    .catch(() => closeWizardModal());
}

let fcAutoSubMode = 'text'; // 'text' | 'num' | 'spec'
let fcPrefixStep = 0;

function isTextCard(obj) {
  return obj && ((obj.ch >= 'a' && obj.ch <= 'z') || (obj.ch >= 'A' && obj.ch <= 'Z'));
}

function getRequiredPrefixes(targetObj) {
  const seq = [];
  if (isTextCard(targetObj)) {
    if (fcAutoSubMode !== 'text') {
      seq.push({ bits: 48, name: 'Text Ind > (⠰)' });
    }
    if (targetObj.ch >= 'A' && targetObj.ch <= 'Z') {
      seq.push({ bits: 32, name: 'Dot 6 / Cap Ind (⠠)' });
    }
  } else if (targetObj.prefixBits) {
    seq.push({ bits: targetObj.prefixBits, name: targetObj.prefixName });
  }
  return seq;
}

let fcAdvancing = false;
let currentDeviceMode = 0;

function openFlashcardModal() {
  document.getElementById('flashcard-modal').classList.add('active');
  updateBodyScrollLock();
  lastEvaluatedTextLen = currentFullText.length;
  fcPrevHadPrefix = false;
  fcPrefixStep = 0;
  fcPrevBits = currentBits;
  fcAdvancing = false;
  fcAutoSubMode = 'text';
  updateDotsUI();
  nextFlashcardTarget();
}

function nextFlashcardTarget() {
  fcAdvancing = false;
  fcPrevHadPrefix = false;
  fcPrefixStep = 0;

  let nextIdx;
  do {
    nextIdx = Math.floor(Math.random() * fcDataset.length);
  } while (nextIdx === fcTargetIndex);

  fcTargetIndex = nextIdx;
  const targetObj = fcDataset[fcTargetIndex];
  const reqPrefixes = getRequiredPrefixes(targetObj);

  document.getElementById('fc-target').innerText = targetObj.ch;

  const triggerEl = document.getElementById('fc-trigger-info');
  triggerEl.style.display = 'inline-block';
  if (reqPrefixes.length > 0) {
    triggerEl.innerText = `AUTO Trigger: ${reqPrefixes.map(p => p.name).join(' → ')}`;
  } else {
    triggerEl.innerText = 'AUTO Mode: Direct Dots (or Text Ind ⠰)';
  }

  let hintBraille = '';
  reqPrefixes.forEach(p => {
    hintBraille += String.fromCharCode(0x2800 + p.bits);
  });
  hintBraille += String.fromCharCode(0x2800 + targetObj.bits);
  document.getElementById('fc-hint-braille').innerText = hintBraille;

  const statusEl = document.getElementById('fc-status');
  if (statusEl) {
    if (currentDeviceMode !== 0) {
      statusEl.className = 'fc-status-msg wrong';
      statusEl.innerText = '⚠️ Switch device to AUTO mode (*) first';
    } else if (reqPrefixes.length > 0) {
      statusEl.className = 'fc-status-msg';
      statusEl.innerText = `Step 1: Enter ${reqPrefixes[0].name} & press ENTER (#)`;
    } else {
      statusEl.className = 'fc-status-msg';
      statusEl.innerText = `Set dots for '${targetObj.ch}' & press ENTER (#)`;
    }
  }
}

function checkFlashcardAnswer(d) {
  const modal = document.getElementById('flashcard-modal');
  const currentLen = d.fullText ? d.fullText.length : 0;

  if (!modal || !modal.classList.contains('active') || fcTargetIndex < 0) {
    lastEvaluatedTextLen = currentLen;
    fcPrevBits = d.bits || 0;
    return;
  }

  const targetObj = fcDataset[fcTargetIndex];
  const statusEl = document.getElementById('fc-status');
  const reqPrefixes = getRequiredPrefixes(targetObj);

  if (d.mode !== undefined && d.mode !== 0 && statusEl && !statusEl.classList.contains('correct')) {
    statusEl.className = 'fc-status-msg wrong';
    statusEl.innerText = '⚠️ Switch device to AUTO mode (*) for prefix triggers';
    lastEvaluatedTextLen = currentLen;
    fcPrevBits = d.bits || 0;
    return;
  }

  // Detect committed prefix cell (dots cleared without adding a character)
  if (!fcAdvancing && currentLen === lastEvaluatedTextLen && fcPrevBits !== 0 && (d.bits || 0) === 0 && statusEl) {
    const expectedPrefix = reqPrefixes[fcPrefixStep];
    const optionalTextInd = (reqPrefixes.length === 0 && isTextCard(targetObj) && fcPrevBits === 48);

    if (expectedPrefix && fcPrevBits === expectedPrefix.bits) {
      fcPrefixStep++;
      fcPrevHadPrefix = (fcPrefixStep === reqPrefixes.length);

      if (fcPrefixStep < reqPrefixes.length) {
        statusEl.className = 'fc-status-msg';
        statusEl.innerText = `✅ Step ${fcPrefixStep} set! Next: ${reqPrefixes[fcPrefixStep].name}`;
      } else {
        statusEl.className = 'fc-status-msg';
        statusEl.innerText = `✅ Trigger ready! Now enter '${targetObj.ch}' dots & press ENTER (#)`;
      }
    } else if (optionalTextInd) {
      fcPrevHadPrefix = true;
      statusEl.className = 'fc-status-msg';
      statusEl.innerText = `✅ Text Ind set! Now enter '${targetObj.ch}' dots & press ENTER (#)`;
    } else {
      fcPrefixStep = 0;
      fcPrevHadPrefix = false;
      statusEl.className = 'fc-status-msg wrong';
      statusEl.innerText = expectedPrefix
        ? `⚠️ Wrong trigger! Expected ${expectedPrefix.name}`
        : `⚠️ No trigger needed for '${targetObj.ch}'`;
    }

    // Track sub-mode change if firmware switched on this indicator
    if (fcPrevBits === 48) fcAutoSubMode = 'text';
    else if (fcPrevBits === 60) fcAutoSubMode = 'num';
    else if (fcPrevBits === 56) fcAutoSubMode = 'spec';
  }

  if (!fcAdvancing && currentLen > lastEvaluatedTextLen) {
    const charIdx = (typeof d.cursor === 'number' && d.cursor > 0) ? d.cursor - 1 : currentLen - 1;
    const typedChar = d.fullText[charIdx] || '';

    if (typedChar === ' ') {
      fcAutoSubMode = 'text';
    }

    if (typedChar === targetObj.ch) {
      if (targetObj.prefixBits === 60) fcAutoSubMode = 'num';
      else if (targetObj.prefixBits === 56) fcAutoSubMode = 'spec';
      else fcAutoSubMode = 'text';

      fcAdvancing = true;
      fcPrevHadPrefix = false;
      fcPrefixStep = 0;
      fcScore += 10;
      fcStreak += 1;
      document.getElementById('fc-score').innerText = fcScore;
      document.getElementById('fc-streak').innerText = fcStreak;
      statusEl.className = 'fc-status-msg correct';
      statusEl.innerText = '✨ Correct! Excellent job!';
      speakTextUtterance('Correct', true);
      setTimeout(() => {
        nextFlashcardTarget();
      }, 800);
    } else if (typedChar !== ' ' && typedChar !== '') {
      fcStreak = 0;
      document.getElementById('fc-streak').innerText = fcStreak;
      statusEl.className = 'fc-status-msg wrong';

      if (fcPrefixStep < reqPrefixes.length) {
        statusEl.innerText = `❌ Got '${typedChar}' — enter ${reqPrefixes[fcPrefixStep].name} first`;
      } else {
        statusEl.innerText = `❌ Got '${typedChar}', expected '${targetObj.ch}'`;
      }
      fcPrefixStep = 0;
      fcPrevHadPrefix = false;
      speakTextUtterance('Try again', true);
    }
  }

  lastEvaluatedTextLen = currentLen;
  fcPrevBits = d.bits || 0;
}

function closeFlashcardModal() {
  document.getElementById('flashcard-modal').classList.remove('active');
  updateBodyScrollLock();
}

function toggleFlashcardHint() {
  fcShowHint = !fcShowHint;
  document.getElementById('fc-hint').style.display = fcShowHint ? 'block' : 'none';
}

function loadSavedWifis() {
  const listEl = document.getElementById('saved-wifi-list');
  if (!listEl) return Promise.resolve();

  return fetch(withPin('/api/wifi/saved'))
    .then(async res => {
      if (!res.ok) throw new Error('HTTP Status ' + res.status);
      return res.json();
    })
    .then(networks => {
      listEl.innerHTML = '';
      if (!networks || networks.length === 0) {
        listEl.innerHTML = '<div class="wifi-item" style="justify-content:center;color:#57606a;">No saved networks</div>';
        return;
      }

      networks.forEach(net => {
        const item = document.createElement('div');
        item.className = 'wifi-item';

        // Clickable SSID area
        const ssidWrap = document.createElement('div');
        ssidWrap.style.cssText = 'flex:1; cursor:pointer;';
        ssidWrap.addEventListener('click', () => connectSavedWifi(net.ssid, net.pass));

        const ssidLabel = document.createElement('span');
        ssidLabel.style.fontWeight = '800';
        ssidLabel.textContent = net.ssid;
        ssidWrap.appendChild(ssidLabel);

        // Action buttons container
        const btnWrap = document.createElement('div');
        btnWrap.style.cssText = 'display:flex; gap:4px;';
        btnWrap.addEventListener('click', e => e.stopPropagation());

        const editBtn = document.createElement('button');
        editBtn.type = 'button';
        editBtn.className = 'action-btn';
        editBtn.style.cssText = 'padding:2px 6px; font-size:0.7rem;';
        editBtn.textContent = '✏️ Edit';
        editBtn.addEventListener('click', () => editSavedWifi(net.ssid, net.pass));

        const forgetBtn = document.createElement('button');
        forgetBtn.type = 'button';
        forgetBtn.className = 'action-btn';
        forgetBtn.classList.add('action-btn', 'red-btn');
        forgetBtn.style.cssText = 'padding: 2px 6px; font-size: 0.7rem;'; 
        forgetBtn.textContent = '🗑️ Forget';
        forgetBtn.addEventListener('click', () => forgetWifi(net.ssid));

        btnWrap.appendChild(editBtn);
        btnWrap.appendChild(forgetBtn);

        item.appendChild(ssidWrap);
        item.appendChild(btnWrap);
        listEl.appendChild(item);
      });
    })
    .catch(() => {
      listEl.innerHTML = '<div class="wifi-item" style="justify-content:center;color:red;">Failed to load saved networks</div>';
    });
}

function connectSavedWifi(ssid, pass) {
  document.getElementById('wifi-ssid').value = ssid;
  document.getElementById('wifi-pass').value = pass;
  connectWifi();
}

function editSavedWifi(ssid, pass) {
  document.getElementById('wifi-ssid').value = ssid;
  document.getElementById('wifi-pass').value = pass;
}

let wifiStateEpoch = 0;

function resetWifiUI(forgottenSsid = '') {
  const statusEl = document.getElementById('wifi-status-label');
  if (statusEl) {
    statusEl.innerText = 'AP Mode Active (192.168.4.1)';
  }

  const ssidInput = document.getElementById('wifi-ssid');
  const passInput = document.getElementById('wifi-pass');
  if (ssidInput && (!forgottenSsid || ssidInput.value === forgottenSsid)) {
    ssidInput.value = '';
    if (passInput) passInput.value = '';
  }

  updateWifiSignalUI(false, -100);
}

async function forgetWifi(ssid) {
  if (!ssid) return;

  const currentEpoch = ++wifiStateEpoch;
  wifiBusyUntil = Date.now() + 8000;
  inFlightCmdCount++;

  const statusEl = document.getElementById('wifi-status-label');
  if (statusEl) {
    statusEl.innerText = `Forgetting ${ssid}...`;
  }

  try {
    const res = await fetchWithTimeout(
      withPin(`/api/wifi/forget?ssid=${encodeURIComponent(ssid)}`),
      {},
      5000
    );

    if (res.status === 401) {
      syncPinLockState(true);
      throw new Error('Unauthorized (PIN required)');
    }
    if (!res.ok) {
      throw new Error('HTTP ' + res.status);
    }

    const data = await res.json().catch(() => ({}));
    if (currentEpoch !== wifiStateEpoch) return;

    resetWifiUI(ssid);
    if (statusEl && data.status) {
      statusEl.innerText = data.status;
    }
    await loadSavedWifis();
  } catch (err) {
    if (currentEpoch === wifiStateEpoch) {
      resetWifiUI(ssid);
      loadSavedWifis().catch(() => {});
    }
  } finally {
    inFlightCmdCount = Math.max(0, inFlightCmdCount - 1);
  }
}

let currentFeedbackMode = 0;

function switchSettingsTab(tabId) {
  document.querySelectorAll('.settings-tab-btn').forEach(btn => btn.classList.remove('active'));
  document.querySelectorAll('.settings-tab-pane').forEach(pane => pane.classList.remove('active'));

  const targetBtn = document.getElementById('tab-btn-' + tabId);
  const targetPane = document.getElementById('tab-pane-' + tabId);

  if (targetBtn) targetBtn.classList.add('active');
  if (targetPane) targetPane.classList.add('active');

  if (tabId === 'wifi') {
    Promise.resolve(loadSavedWifis()).finally(() => scanWifiNetworks());
  }
}

function syncTtsLangUI(lang) {
  const formatted = formatTtsLangLabel(lang);
  ['tts-lang-select', 'w-tts-lang-select'].forEach(id => {
    const el = document.getElementById(id);
    if (el && document.activeElement !== el) el.value = lang;
  });
  ['tts-lang-label', 'w-tts-lang-label'].forEach(id => {
    const lbl = document.getElementById(id);
    if (lbl) lbl.innerText = formatted;
  });
}

function openSettingsModal(defaultTab = 'sound') {
  document.getElementById('brightness-slider').value = currentBrightness;
  document.getElementById('brightness-val-label').innerText = currentBrightness + '%';
  
  const activeVol = (currentFeedbackMode === 1) ? 0 : currentVolume;
  document.getElementById('volume-slider').value = activeVol;
  document.getElementById('volume-val-label').innerText = (activeVol > 0) ? activeVol + '%' : 'MUTED (0%)';
  
  document.getElementById('tts-mode-select').value = currentTtsMode;

  syncTtsLangUI(currentTtsLang);

  const standbySelect = document.getElementById('lcd-standby-select');
  const standbyLabel = document.getElementById('lcd-standby-label');
  if (standbySelect) standbySelect.value = String(currentLcdTimeout);
  if (standbyLabel) standbyLabel.innerText = formatStandbyLabel(currentLcdTimeout);

  const ttsLangSelect = document.getElementById('tts-lang-select');
  const ttsLangLabel = document.getElementById('tts-lang-label');
  if (ttsLangSelect) ttsLangSelect.value = currentTtsLang;
  if (ttsLangLabel) ttsLangLabel.innerText = formatTtsLangLabel(currentTtsLang);

  // Reveal the modal and lock scroll before switching tabs
  document.getElementById('settings-modal').classList.add('active');
  updateBodyScrollLock();

  switchSettingsTab(defaultTab);
}

function closeSettingsModal(){ 
  document.getElementById('settings-modal').classList.remove('active'); 
  updateBodyScrollLock();
}

let currentLcdTimeout = 0;

function formatStandbyLabel(sec) {
  sec = parseInt(sec, 10) || 0;
  if (sec <= 0) return 'Off (Always On)';
  if (sec < 60) return sec + 's';
  return (sec / 60) + (sec === 60 ? ' min' : ' mins');
}

function setLcdStandby(val) {
  currentLcdTimeout = parseInt(val, 10) || 0;
  const lbl = document.getElementById('lcd-standby-label');
  if (lbl) lbl.innerText = formatStandbyLabel(currentLcdTimeout);

  fetch(withPin('/api/settings?lcdTimeout=' + currentLcdTimeout))
    .then(r => r.json())
    .then(d => updateState(d));
}

function setBrightness(val) {
  currentBrightness = parseInt(val);
  fetch(withPin('/api/settings?brightness=' + val))
    .then(r => r.json())
    .then(d => updateState(d));
}

function setVolume(val) {
  currentVolume = parseInt(val);
  fetch(withPin('/api/settings?volume=' + val))
    .then(r => r.json())
    .then(d => updateState(d));
}

function setTtsMode(val) {
  currentTtsMode = parseInt(val);
  fetch(withPin('/api/settings?ttsMode=' + val))
    .then(r => r.json())
    .then(d => updateState(d));
}

let currentAutoUpdate = false;
function setAutoUpdate(enabled) {
  currentAutoUpdate = Boolean(enabled);
  fetch(withPin('/api/settings?autoUpdate=' + (currentAutoUpdate ? 1 : 0)))
    .then(r => r.json())
    .then(d => updateState(d));
}

let cameraStream = null;
function openCameraModal(){
  document.getElementById('camera-modal').classList.add('active');
  updateBodyScrollLock();
  startCameraStream();
}

function closeCameraModal(){
  stopCameraStream();
  document.getElementById('camera-modal').classList.remove('active');
  updateBodyScrollLock();
}

function startCameraStream(){
  const video = document.getElementById('camera-stream');
  const label = document.getElementById('ocr-status-label');
  label.innerText = 'Initializing camera...';

  if (navigator.mediaDevices && navigator.mediaDevices.getUserMedia) {
    navigator.mediaDevices.getUserMedia({ video: { facingMode: 'environment' } })
      .then(stream => {
        cameraStream = stream;
        video.srcObject = stream;
        label.innerText = 'Align printed text & click Capture';
      })
      .catch(() => {
        label.innerText = 'Camera feed unavailable. Use "Choose Image"';
      });
  } else {
    label.innerText = 'Camera API unavailable. Use "Choose Image"';
  }
}

function stopCameraStream(){
  if (cameraStream) {
    cameraStream.getTracks().forEach(track => track.stop());
    cameraStream = null;
  }
}

function openNativeCamera() {
  document.getElementById('camera-capture-input').click();
}

function openNativeGallery() {
  document.getElementById('gallery-file-input').click();
}

function setPowerState(state) {
  fetch(withPin('/api/power?state=' + state))
    .then(r => r.json())
    .then(d => updateState(d));
}

function rebootEsp32() {
  if (confirm("Reboot the ESP32 device now?")) {
    fetch(withPin('/api/reboot'))
      .then(r => r.json())
      .then(d => alert(d.status || "Rebooting ESP32..."))
      .catch(() => alert("Reboot command sent."));
  }
}

async function runCloudOCR(base64DataUrl) {
  const label = document.getElementById('ocr-status-label');
  label.innerText = '⏳ Analyzing image with Cloud Vision API...';

  try {
    const formData = new FormData();
    formData.append('base64Image', base64DataUrl);
    formData.append('language', 'eng');
    formData.append('isTable', 'false');
    formData.append('scale', 'true');
    formData.append('OCREngine', '2');
    formData.append('apikey', 'helloworld');

    const res = await fetch('https://api.ocr.space/parse/image', {
      method: 'POST',
      body: formData
    });

    if (!res.ok) throw new Error('Cloud OCR service unreachable');
    const data = await res.json();

    if (data && data.ParsedResults && data.ParsedResults.length > 0) {
      let text = data.ParsedResults[0].ParsedText ? data.ParsedResults[0].ParsedText.trim().replace(/[\r\n]+/g, ' ') : '';
      text = text.replace(/[^\x20-\x7E]/g, '');

      if (text.length > 0) {
        label.innerText = `✅ Found: "${text}"`;

        let updatedText = currentFullText;
        if (updatedText.length > 0 && !updatedText.endsWith(' ')) updatedText += ' ';
        updatedText += text;

        if (updatedText.length > 120) updatedText = updatedText.substring(0, 120);

        fetch(withPin(`/api/settext?text=${encodeURIComponent(updatedText)}`))
          .then(r => r.json())
          .then(d => {
            updateState(d);
            setTimeout(closeCameraModal, 1200);
          });
      } else {
        label.innerText = '⚠️ No readable text detected.';
      }
    } else {
      label.innerText = '❌ OCR Error: Image not readable.';
    }
  } catch (err) {
    label.innerText = '❌ Network error during OCR scan.';
  }
}

function handleFileSelect(e) {
  const file = e.target.files[0];
  if (!file) return;

  const label = document.getElementById('ocr-status-label');
  label.innerText = 'Reading image file...';

  const reader = new FileReader();
  reader.onload = function(evt) {
    runCloudOCR(evt.target.result);
  };
  reader.readAsDataURL(file);
}

function handleModalBackdropClick(e){
  if(e.target.id === 'flashcard-modal') closeFlashcardModal();
  if(e.target.id === 'camera-modal') closeCameraModal();
  if(e.target.id === 'settings-modal') closeSettingsModal();
  if(e.target.id === 'ueb-cheat-modal') closeUebCheatModal();
  if(e.target.id === 'logs-modal') closeLogsModal();
}

async function scanWifiNetworks(isRetry = false) {
  wifiBusyUntil = Date.now() + 9000;
  const listEl = document.getElementById('wifi-list');
  const wizardListEl = document.getElementById('w-wifi-list');

  if (!isRetry) {
    const loadingHtml = '<div class="wifi-item" style="justify-content:center;">Scanning networks...</div>';
    if (listEl) listEl.innerHTML = loadingHtml;
    if (wizardListEl) wizardListEl.innerHTML = loadingHtml;
  }

  inFlightCmdCount++;
  try {
    const r = await fetchWithTimeout(withPin('/api/scan'), {}, 5000);
    if (r.status === 401) {
      syncPinLockState(true);
      throw new Error('Unauthorized (PIN required)');
    }
    if (!r.ok) throw new Error('HTTP ' + r.status);

    const data = await r.json();

    if (data && data.scanning) {
      setTimeout(() => scanWifiNetworks(true), 650);
      return;
    }

    if (!Array.isArray(data)) throw new Error('Invalid scan response');

    const uniqueMap = new Map();
    data.forEach(net => {
      if (!net.ssid) return;
      if (!uniqueMap.has(net.ssid) || net.rssi > uniqueMap.get(net.ssid).rssi) {
        uniqueMap.set(net.ssid, net);
      }
    });
    const uniqueNets = Array.from(uniqueMap.values()).sort((a, b) => b.rssi - a.rssi);

    const render = (target) => {
      if (!target) return;
      target.innerHTML = '';
      if (uniqueNets.length === 0) {
        target.innerHTML = '<div class="wifi-item" style="justify-content:center;">No 2.4 GHz networks found</div>';
        return;
      }
      uniqueNets.forEach(net => {
        const item = document.createElement('div');
        item.className = 'wifi-item';
        item.innerHTML = `<span>${net.ssid}</span><span class="wifi-rssi">${net.rssi} dBm</span>`;
        item.onclick = () => {
          const mainInput = document.getElementById('wifi-ssid');
          const wizardInput = document.getElementById('w-wifi-ssid');
          if (mainInput) mainInput.value = net.ssid;
          if (wizardInput) wizardInput.value = net.ssid;
        };
        target.appendChild(item);
      });
    };

    render(listEl);
    render(wizardListEl);
  } catch (err) {
    const errHtml = `<div class="wifi-item" style="justify-content:center;color:red;">${err.message || 'Scan failed'}</div>`;
    if (listEl) listEl.innerHTML = errHtml;
    if (wizardListEl) wizardListEl.innerHTML = errHtml;
  } finally {
    inFlightCmdCount = Math.max(0, inFlightCmdCount - 1);
  }
}

function connectWifi(){
  wifiBusyUntil = Date.now() + 10000;
  const ssid = document.getElementById('wifi-ssid').value;
  const pass = document.getElementById('wifi-pass').value;
  if(!ssid){ alert('Please enter a Wi-Fi SSID'); return; }

  const label = document.getElementById('wifi-status-label');
  label.innerText = 'Connecting to ' + ssid + '...';

  fetch(withPin(`/api/connect?ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}`))
    .then(r => r.json())
    .then(d => { label.innerText = d.status; });
}

/* ---------- SELECTION CARET HANDLES & VIEWER RESIZER ---------- */
const textContainer = document.getElementById('full-text-box');
const viewerShell = document.getElementById('viewer-shell');
const startCaretHandle = document.getElementById('sel-handle-start');
const endCaretHandle = document.getElementById('sel-handle-end');
const viewerResizer = document.getElementById('viewer-resizer');

(function restoreViewerHeight() {
  try {
    const savedH = localStorage.getItem('braillify_viewer_height');
    if (savedH && textContainer) {
      textContainer.style.height = savedH + 'px';
    }
  } catch (e) {}
})();

function positionSelectionHandles(start, end) {
  if (!startCaretHandle || !endCaretHandle || !textContainer || !viewerShell) return;
  if (start === end || start >= end) {
    startCaretHandle.style.display = 'none';
    endCaretHandle.style.display = 'none';
    return;
  }

  const firstPair = textContainer.querySelector(`.char-pair[data-idx="${start}"]`);
  const lastPair = textContainer.querySelector(`.char-pair[data-idx="${end - 1}"]`);
  if (!firstPair || !lastPair) {
    startCaretHandle.style.display = 'none';
    endCaretHandle.style.display = 'none';
    return;
  }

  const shellRect = viewerShell.getBoundingClientRect();
  const boxRect = textContainer.getBoundingClientRect();
  const r1 = firstPair.getBoundingClientRect();
  const r2 = lastPair.getBoundingClientRect();

  const startVisible = r1.bottom >= boxRect.top && r1.top <= boxRect.bottom;
  const endVisible = r2.bottom >= boxRect.top && r2.top <= boxRect.bottom;

  if (startVisible) {
    startCaretHandle.style.display = 'block';
    startCaretHandle.style.left = (r1.left - shellRect.left) + 'px';
    startCaretHandle.style.top = (r1.bottom - shellRect.top) + 'px';
  } else {
    startCaretHandle.style.display = 'none';
  }

  if (endVisible) {
    endCaretHandle.style.display = 'block';
    endCaretHandle.style.left = (r2.right - shellRect.left) + 'px';
    endCaretHandle.style.top = (r2.bottom - shellRect.top) + 'px';
  } else {
    endCaretHandle.style.display = 'none';
  }
}

textContainer.addEventListener('scroll', () => {
  positionSelectionHandles(currentSelStart, currentSelEnd);
}, { passive: true });

function updateVisualSelection(start, end) {
  currentSelStart = start;
  currentSelEnd = end;
  const hasRange = start !== end && start < end;
  const pairs = document.querySelectorAll('#full-text-box .char-pair');

  pairs.forEach((pair) => {
    const i = parseInt(pair.getAttribute('data-idx'));
    if (hasRange && i >= start && i < end) {
      pair.classList.add('selected');
      pair.classList.remove('cursor-here');
    } else if (!hasRange && i === currentCursorPos) {
      pair.classList.remove('selected');
      pair.classList.add('cursor-here');
    } else {
      pair.classList.remove('selected');
      pair.classList.remove('cursor-here');
    }
  });

  const toolbar = document.getElementById('selection-toolbar');
  if (toolbar) {
    if (hasRange) {
      toolbar.classList.add('active');
      document.getElementById('sel-count-label').innerText = end - start;
    } else {
      toolbar.classList.remove('active');
    }
  }

  positionSelectionHandles(start, end);
}

let lastRenderSignature = "";

function renderFullText(text, pos, brailleArr, selStart, selEnd, displayText, displayCursor) {
  currentFullText = text;
  currentCursorPos = pos;

  if (isSelecting || activeCaretHandle) {
    return;
  }

  currentSelStart = selStart;
  currentSelEnd = selEnd;

  const dispText = (typeof displayText === 'string') ? displayText : text;
  const dispPos = (typeof displayCursor === 'number') ? displayCursor : pos;

  const brailleSig = Array.isArray(brailleArr) ? brailleArr.join(',') : '';
  const nextSignature = `${text}|${dispText}|${dispPos}|${selStart}|${selEnd}|${brailleSig}`;
  if (nextSignature === lastRenderSignature) {
    applyTtsHighlightToDom();
    return;
  }
  lastRenderSignature = nextSignature;

  const container = document.getElementById('full-text-box');
  const prevScrollTop = container.scrollTop;
  container.innerHTML = '';
  const len = dispText.length;

  const hasRange = selStart !== selEnd && selStart < selEnd;
  const toolbar = document.getElementById('selection-toolbar');

  if (toolbar) {
    if (hasRange) {
      toolbar.classList.add('active');
      document.getElementById('sel-count-label').innerText = selEnd - selStart;
    } else {
      toolbar.classList.remove('active');
    }
  }

  // Map each expanded display cell back to its raw fullText index
  let rawIdx = 0;
  for (let i = 0; i <= len; i++) {
    const pairDiv = document.createElement('div');
    pairDiv.className = 'char-pair';
    const mappedRawIdx = Math.min(rawIdx, text.length);
    pairDiv.setAttribute('data-idx', mappedRawIdx);

    if (hasRange && mappedRawIdx >= selStart && mappedRawIdx < selEnd) {
      pairDiv.classList.add('selected');
    } else if (i === dispPos && !hasRange) {
      pairDiv.classList.add('cursor-here');
    }

    const topChar = document.createElement('div');
    topChar.className = 'top-char';
    const subBraille = document.createElement('div');
    subBraille.className = 'sub-braille';

    if (i < len) {
      const ch = dispText[i];
      const bits = (brailleArr && brailleArr[i] !== undefined) ? brailleArr[i] : 0;

      let triggerMeta = null;
      if (ch === '^' && bits === 32) {
        triggerMeta = { label: 'CAP', cls: 'trig-cap', tip: 'Capital Indicator (Dot 6)' };
      } else if (ch === '#' && bits === 60) {
        triggerMeta = { label: 'NUM', cls: 'trig-num', tip: 'Numeric Indicator (Dots 3-4-5-6)' };
      } else if (ch === '>' && bits === 48) {
        triggerMeta = { label: 'TXT', cls: 'trig-text', tip: 'Grade 1 / Text Indicator (Dots 5-6)' };
      } else if ((ch === '$' || ch === '-') && (bits === 8 || bits === 16 || bits === 24 || bits === 40 || bits === 56)) {
        triggerMeta = { label: 'SYM', cls: 'trig-spec', tip: 'Symbol Prefix Indicator' };
      }

      if (triggerMeta) {
        pairDiv.classList.add('is-trigger', triggerMeta.cls);
        pairDiv.title = triggerMeta.tip;
        topChar.innerText = triggerMeta.label;
      } else {
        topChar.innerText = (ch === ' ') ? '\u00A0' : ch;
        if (rawIdx < text.length) {
          rawIdx++;
        }
      }
      subBraille.innerText = bits > 0 ? String.fromCharCode(0x2800 + bits) : '\u2800';
    } else {
      topChar.innerText = '\u00A0';
      subBraille.innerText = '\u2800';
    }

    pairDiv.appendChild(topChar);
    pairDiv.appendChild(subBraille);

    pairDiv.addEventListener('mousedown', (e) => { e.preventDefault(); startSelection(mappedRawIdx); });
    pairDiv.addEventListener('mouseenter', () => { if (isSelecting) updateSelection(mappedRawIdx); });

    container.appendChild(pairDiv);
  }

  container.scrollTop = prevScrollTop;
  positionSelectionHandles(selStart, selEnd);
  applyTtsHighlightToDom();
}

function startSelection(idx) {
  isSelecting = true;
  selectionAnchor = idx;
  currentSelStart = idx;
  currentSelEnd = idx;
  currentCursorPos = idx;
  updateVisualSelection(idx, idx);
}

function updateSelection(idx) {
  if (!isSelecting || selectionAnchor === -1 || idx === null) return;
  const start = Math.min(selectionAnchor, idx);
  const end = Math.max(selectionAnchor, idx);
  currentCursorPos = end;
  updateVisualSelection(start, end);
}

function finishSelection() {
  if (!isSelecting) return;
  isSelecting = false;
  selectionAnchor = -1;

  if (currentSelStart === currentSelEnd) {
    fetch(withPin('/api/setcursor?pos=' + currentSelStart)).then(r => r.json()).then(d => updateState(d));
  } else {
    fetch(withPin(`/api/setcursor?start=${currentSelStart}&end=${currentSelEnd}`)).then(r => r.json()).then(d => updateState(d));
  }
}

document.addEventListener('mouseup', finishSelection);

function getCharIdxFromPoint(clientX, clientY) {
  const target = document.elementFromPoint(clientX, clientY);
  if (!target) return null;
  const pair = target.closest('.char-pair');
  if (!pair) return null;
  const idx = parseInt(pair.getAttribute('data-idx'));
  return isNaN(idx) ? null : idx;
}

function selectWordAroundIndex(idx) {
  const text = currentFullText || "";
  if (text.length === 0) {
    setCursorPos(0);
    return;
  }
  let s = Math.min(idx, text.length - 1);
  if (s < 0) s = 0;
  while (s > 0 && text[s - 1] !== ' ') s--;
  let e = s;
  while (e < text.length && text[e] !== ' ') e++;
  if (s === e && e < text.length) e++;

  currentSelStart = s;
  currentSelEnd = e;
  currentCursorPos = e;
  updateVisualSelection(s, e);
  fetch(withPin(`/api/setcursor?start=${s}&end=${e}`))
    .then(r => r.json())
    .then(d => updateState(d));
}

textContainer.addEventListener('touchstart', (e) => {
  if (e.touches.length > 1 || activeCaretHandle) return;
  const t = e.touches[0];
  touchStartClientX = t.clientX;
  touchStartClientY = t.clientY;
  touchIsScrolling = false;
  touchLongPressFired = false;

  clearTimeout(touchHoldTimer);
  touchHoldTimer = setTimeout(() => {
    if (!touchIsScrolling) {
      touchLongPressFired = true;
      if (navigator.vibrate) {
        try { navigator.vibrate(25); } catch (err) {}
      }
      const idx = getCharIdxFromPoint(touchStartClientX, touchStartClientY);
      if (idx !== null) {
        selectWordAroundIndex(idx);
      }
    }
  }, 400);
}, { passive: true });

textContainer.addEventListener('touchmove', (e) => {
  if (activeCaretHandle) return;
  const t = e.touches[0];
  if (Math.abs(t.clientX - touchStartClientX) > 8 || Math.abs(t.clientY - touchStartClientY) > 8) {
    touchIsScrolling = true;
    clearTimeout(touchHoldTimer);
  }
}, { passive: true });

textContainer.addEventListener('touchend', (e) => {
  clearTimeout(touchHoldTimer);
  if (touchIsScrolling || touchLongPressFired || activeCaretHandle) return;

  const t = e.changedTouches[0];
  const idx = getCharIdxFromPoint(t.clientX, t.clientY);
  if (idx !== null) {
    setCursorPos(idx);
  }
}, { passive: true });

function bindCaretHandleEvents(handleEl, side) {
  if (!handleEl) return;

  const onStart = (e) => {
    e.stopPropagation();
    if (e.cancelable) e.preventDefault();
    activeCaretHandle = side;
    handleEl.classList.add('dragging');
  };

  const onMove = (clientX, clientY) => {
    if (activeCaretHandle !== side) return;
    const idx = getCharIdxFromPoint(clientX, clientY - 18);
    if (idx === null) return;

    let s = currentSelStart;
    let end = currentSelEnd;
    if (side === 'start') {
      s = Math.max(0, Math.min(idx, end - 1));
    } else {
      end = Math.min(currentFullText.length, Math.max(idx + 1, s + 1));
    }
    currentCursorPos = end;
    updateVisualSelection(s, end);
  };

  const onEnd = () => {
    if (activeCaretHandle !== side) return;
    activeCaretHandle = null;
    handleEl.classList.remove('dragging');
    fetch(withPin(`/api/setcursor?start=${currentSelStart}&end=${currentSelEnd}`))
      .then(r => r.json())
      .then(d => updateState(d));
  };

  handleEl.addEventListener('touchstart', onStart, { passive: false });
  handleEl.addEventListener('touchmove', (e) => {
    if (activeCaretHandle !== side) return;
    if (e.cancelable) e.preventDefault();
    const t = e.touches[0];
    onMove(t.clientX, t.clientY);
  }, { passive: false });
  handleEl.addEventListener('touchend', onEnd);
  handleEl.addEventListener('touchcancel', onEnd);

  handleEl.addEventListener('mousedown', onStart);
  window.addEventListener('mousemove', (e) => {
    if (activeCaretHandle === side) onMove(e.clientX, e.clientY);
  });
  window.addEventListener('mouseup', onEnd);
}

bindCaretHandleEvents(startCaretHandle, 'start');
bindCaretHandleEvents(endCaretHandle, 'end');

let isResizingViewer = false;
let viewerResizeStartY = 0;
let viewerResizeStartH = 0;

function beginViewerResize(clientY) {
  isResizingViewer = true;
  viewerResizeStartY = clientY;
  viewerResizeStartH = textContainer.offsetHeight;
}

function updateViewerResize(clientY) {
  if (!isResizingViewer) return;
  const maxH = Math.round(window.innerHeight * 0.55);
  const newH = Math.max(68, Math.min(maxH, viewerResizeStartH + (clientY - viewerResizeStartY)));
  textContainer.style.height = newH + 'px';
  positionSelectionHandles(currentSelStart, currentSelEnd);
}

function endViewerResize() {
  if (!isResizingViewer) return;
  isResizingViewer = false;
  try {
    localStorage.setItem('braillify_viewer_height', textContainer.offsetHeight);
  } catch (e) {}
}

if (viewerResizer) {
  viewerResizer.addEventListener('touchstart', (e) => {
    if (e.cancelable) e.preventDefault();
    beginViewerResize(e.touches[0].clientY);
  }, { passive: false });

  viewerResizer.addEventListener('mousedown', (e) => {
    e.preventDefault();
    beginViewerResize(e.clientY);
  });
}

window.addEventListener('touchmove', (e) => {
  if (isResizingViewer) {
    if (e.cancelable) e.preventDefault();
    updateViewerResize(e.touches[0].clientY);
  }
}, { passive: false });

window.addEventListener('touchend', endViewerResize);
window.addEventListener('mousemove', (e) => {
  if (isResizingViewer) updateViewerResize(e.clientY);
});
window.addEventListener('mouseup', endViewerResize);

function fallbackCopyText(text, successCallback) {
  const ta = document.createElement('textarea');
  ta.value = text;
  ta.style.position = 'fixed';
  ta.style.top = '0';
  ta.style.left = '0';
  ta.style.width = '2em';
  ta.style.height = '2em';
  ta.style.padding = '0';
  ta.style.border = 'none';
  ta.style.outline = 'none';
  ta.style.boxShadow = 'none';
  ta.style.background = 'transparent';
  document.body.appendChild(ta);
  ta.focus();
  ta.select();
  try {
    const successful = document.execCommand('copy');
    if (successful && successCallback) successCallback();
  } catch (err) {}
  document.body.removeChild(ta);
}

let currentUtterance = null;
let ttsUnlocked = false;
let ttsIsPaused = false;
let ttsWatchdogTimer = null;

let ttsFullQueueText = "";
let ttsCharOffset = 0;
let ttsSpeakStartTime = 0;
let ttsIsManualPauseCancel = false;
let ttsBoundarySupported = false;

let ttsBufferBaseIdx = -1;
let ttsHighlightStart = -1;
let ttsHighlightEnd = -1;

let ttsChunks = [];
let ttsCurrentChunkIdx = 0;
let ttsActiveWordTimeline = [];

const IS_ANDROID = /Android/i.test(navigator.userAgent || '');
// Self-calibrating speed multiplier for Android TTS (1.0 = ~200 WPM baseline)
let androidTempoScale = 1.0;
let ttsCurrentChunkPredictedMs = 0;

const PAUSE_SVG_PATH = '<path d="M6 19h4V5H6v14zm8-14v14h4V5h-4z"/>';
const PLAY_SVG_PATH  = '<path d="M8 5v14l11-7z"/>';

let ttsSyncLcdCursor = false;
let lcdCursorSyncInFlight = false;
let lastSyncedLcdWordKey = "";
let pendingLcdSync = null;
const LCD_SYNC_LEAD_MS = 140; // Compensates for ESP32 HTTP round-trip latency

function syncLcdCursorToTtsWord(wordStart, wordEnd) {
  if (!ttsSyncLcdCursor || DEV_MODE || isDeviceDisconnected) return;
  const wordKey = `${wordStart}:${wordEnd}`;
  if (wordKey === lastSyncedLcdWordKey) return;

  // Queue the latest word if a request is already in flight instead of dropping it
  if (lcdCursorSyncInFlight) {
    pendingLcdSync = { wordStart, wordEnd };
    return;
  }

  lastSyncedLcdWordKey = wordKey;
  lcdCursorSyncInFlight = true;
  pendingLcdSync = null;

  fetch(withPin(`/api/setcursor?pos=${wordStart}&wordEnd=${wordEnd}&keepSel=1`), { cache: 'no-store' })
    .then(r => r.ok ? r.json() : null)
    .then(d => {
      if (d && ttsSyncLcdCursor) {
        currentCursorPos = d.cursor || wordStart;
        const l0 = document.getElementById('lcd-line0');
        const l1 = document.getElementById('lcd-line1');
        if (l0 && d.lcd0) l0.innerText = d.lcd0;
        if (l1 && d.lcd1) l1.innerText = d.lcd1;
      }
    })
    .catch(() => {})
    .finally(() => {
      lcdCursorSyncInFlight = false;
      if (pendingLcdSync && ttsSyncLcdCursor) {
        const next = pendingLcdSync;
        pendingLcdSync = null;
        syncLcdCursorToTtsWord(next.wordStart, next.wordEnd);
      }
    });
}

function scrollViewerToTtsWord(startIdx, endIdx) {
  const box = document.getElementById('full-text-box');
  if (!box) return;

  const firstEl = box.querySelector(`.char-pair[data-idx="${startIdx}"]`);
  const lastEl = box.querySelector(`.char-pair[data-idx="${Math.max(startIdx, endIdx - 1)}"]`) || firstEl;
  if (!firstEl || !lastEl) return;

  const boxRect = box.getBoundingClientRect();
  const firstRect = firstEl.getBoundingClientRect();
  const lastRect = lastEl.getBoundingClientRect();
  const pad = 8;

  if (firstRect.top < boxRect.top + pad) {
    box.scrollTop += (firstRect.top - boxRect.top) - pad;
  } else if (lastRect.bottom > boxRect.bottom - pad) {
    box.scrollTop += (lastRect.bottom - boxRect.bottom) + pad;
  }
}

function applyTtsHighlightToDom() {
  const pairs = document.querySelectorAll('#full-text-box .char-pair');
  const active = ttsHighlightStart >= 0 && ttsHighlightEnd > ttsHighlightStart;
  const hasRange = currentSelStart !== currentSelEnd && currentSelStart < currentSelEnd;

  pairs.forEach((pair) => {
    const i = parseInt(pair.getAttribute('data-idx'), 10);
    if (active && i >= ttsHighlightStart && i < ttsHighlightEnd) {
      pair.classList.add('tts-speaking');
      pair.classList.remove('cursor-here');
    } else {
      pair.classList.remove('tts-speaking');
      if (hasRange && i >= currentSelStart && i < currentSelEnd) {
        pair.classList.add('selected');
        pair.classList.remove('cursor-here');
      } else if (!active && !hasRange && i === currentCursorPos) {
        pair.classList.add('cursor-here');
      }
    }
  });
}

function clearTtsHighlight() {
  ttsHighlightStart = -1;
  ttsHighlightEnd = -1;
  ttsBufferBaseIdx = -1;
  ttsSyncLcdCursor = false;
  lastSyncedLcdWordKey = "";
  ttsActiveWordTimeline = [];
  applyTtsHighlightToDom();
}

let currentTtsLang = localStorage.getItem('braillify_tts_lang') || 'auto';

function formatTtsLangLabel(lang) {
  switch (lang) {
    case 'en-US': return 'English (US)';
    case 'en-GB': return 'English (UK)';
    case 'fil-PH': return 'Filipino';
    default: return 'Auto';
  }
}

function getResolvedTtsLang() {
  if (currentTtsLang !== 'auto') return currentTtsLang;
  // In Auto mode, use Filipino when Filipino Braille contraction mode (1) is active
  return (typeof currentContractionMode !== 'undefined' && currentContractionMode === 1)
    ? 'fil-PH'
    : 'en-US';
}

function setTtsLang(val) {
  currentTtsLang = val || 'auto';
  localStorage.setItem('braillify_tts_lang', currentTtsLang);

  syncTtsLangUI(currentTtsLang);

  fetch(withPin('/api/settings?ttsLang=' + encodeURIComponent(currentTtsLang)))
    .then(r => r.json())
    .then(d => updateState(d))
    .catch(() => {});
}

function applyVoiceLanguage(utterance) {
  const targetLang = getResolvedTtsLang();
  const normTarget = targetLang.replace('_', '-').toLowerCase();
  utterance.lang = targetLang;

  const voices = window.speechSynthesis.getVoices() || [];
  if (voices.length === 0) {
    // Fallback if voices haven't populated yet on Android
    if (normTarget === 'fil-ph') utterance.lang = 'tl-PH';
    return;
  }

  // Prefer downloaded offline voices (localService === true) for ESP32 AP mode
  const sortedVoices = [...voices].sort((a, b) => (b.localService === true) - (a.localService === true));

  const isFilipinoVoice = (v) => {
    const l = (v.lang || '').replace('_', '-').toLowerCase();
    const n = (v.name || '').toLowerCase();
    return l.startsWith('fil') || l.startsWith('tl') || n.includes('filipino') || n.includes('tagalog');
  };

  let match = null;
  if (normTarget === 'fil-ph') {
    match = sortedVoices.find(isFilipinoVoice);
  } else {
    match = sortedVoices.find(v => (v.lang || '').replace('_', '-').toLowerCase() === normTarget);
    if (!match) {
      const prefix = normTarget.split('-')[0];
      match = sortedVoices.find(v => (v.lang || '').replace('_', '-').toLowerCase().startsWith(prefix));
    }
  }

  if (match) {
    utterance.voice = match;
    utterance.lang = match.lang; // Must match the voice's own locale string on Android
  } else if (normTarget === 'fil-ph') {
    utterance.lang = 'tl-PH';
  }
}

function highlightSpokenWordAt(charIndexInQueue) {
  if (ttsBufferBaseIdx < 0 || !ttsFullQueueText) return;

  let idx = Math.max(0, Math.min(charIndexInQueue, ttsFullQueueText.length - 1));
  while (idx < ttsFullQueueText.length && /\s/.test(ttsFullQueueText[idx])) {
    idx++;
  }
  if (idx >= ttsFullQueueText.length) return;

  let wStart = idx;
  while (wStart > 0 && !/\s/.test(ttsFullQueueText[wStart - 1])) {
    wStart--;
  }
  let wEnd = idx;
  while (wEnd < ttsFullQueueText.length && !/\s/.test(ttsFullQueueText[wEnd])) {
    wEnd++;
  }

  const nextStart = ttsBufferBaseIdx + wStart;
  const nextEnd = ttsBufferBaseIdx + wEnd;
  if (nextStart === ttsHighlightStart && nextEnd === ttsHighlightEnd) return;

  ttsHighlightStart = nextStart;
  ttsHighlightEnd = nextEnd;
  applyTtsHighlightToDom();
  scrollViewerToTtsWord(nextStart, nextEnd);
  syncLcdCursorToTtsWord(nextStart, nextEnd);
}

// Split text into natural sentence/clause chunks so Android re-syncs timing at every pause
function buildTtsChunks(text, startFromOffset = 0) {
  const chunks = [];
  const sub = text.slice(startFromOffset);
  const regex = /[^.!?\n]+[.!?\n]*\s*/g;
  let match;
  while ((match = regex.exec(sub)) !== null) {
    if (match[0].trim().length > 0) {
      chunks.push({
        text: match[0],
        offset: startFromOffset + match.index
      });
    }
  }
  if (chunks.length === 0 && sub.trim().length > 0) {
    chunks.push({ text: sub, offset: startFromOffset });
  }
  return chunks;
}

function setTtsPlaybackControls(visible, paused = false) {
  const pauseBtn = document.getElementById('tts-pause-btn');
  const stopBtn = document.getElementById('tts-stop-btn');
  const pauseIcon = document.getElementById('tts-pause-icon');
  const pauseText = document.getElementById('tts-pause-text');

  ttsIsPaused = paused;

  if (pauseBtn) pauseBtn.style.display = visible ? 'flex' : 'none';
  if (stopBtn) stopBtn.style.display = visible ? 'flex' : 'none';

  if (visible && pauseIcon && pauseText) {
    pauseIcon.innerHTML = paused ? PLAY_SVG_PATH : PAUSE_SVG_PATH;
    pauseText.innerText = paused ? 'Play' : 'Pause';
    if (pauseBtn) {
      pauseBtn.classList.toggle('green-btn', paused);
      pauseBtn.classList.toggle('blue-btn', !paused);
    }
  }

  clearInterval(ttsWatchdogTimer);
  if (visible && !paused) {
    ttsWatchdogTimer = setInterval(() => {
      if (ttsIsPaused || ttsIsManualPauseCancel) return;
      if (!('speechSynthesis' in window) || (!window.speechSynthesis.speaking && !window.speechSynthesis.pending)) {
        currentUtterance = null;
        ttsFullQueueText = "";
        ttsCharOffset = 0;
        clearTtsHighlight();
        setTtsPlaybackControls(false, false);
        return;
      }

      // Weighted timeline sync when onboundary isn't emitted (Android)
      if (!ttsBoundarySupported && ttsActiveWordTimeline.length > 0 && ttsSpeakStartTime > 0) {
        const elapsedMs = Date.now() - ttsSpeakStartTime + LCD_SYNC_LEAD_MS;
        let activeEntry = ttsActiveWordTimeline[0];

        for (let i = 0; i < ttsActiveWordTimeline.length; i++) {
          if (elapsedMs >= ttsActiveWordTimeline[i].startMs) {
            activeEntry = ttsActiveWordTimeline[i];
          } else {
            break;
          }
        }

        if (activeEntry) {
          ttsCharOffset = activeEntry.globalStart;
          highlightSpokenWordAt(ttsCharOffset);
        }
      }
    }, 60);
  }
}

function toggleTtsPauseResume() {
  if (!('speechSynthesis' in window)) return;
  try {
    if (ttsIsPaused) {
      if (!IS_ANDROID && window.speechSynthesis.paused) {
        window.speechSynthesis.resume();
        setTtsPlaybackControls(true, false);
      } else {
        // Resume cleanly from the exact current word offset
        ttsChunks = buildTtsChunks(ttsFullQueueText, ttsCharOffset);
        ttsCurrentChunkIdx = 0;
        if (ttsChunks.length > 0) {
          speakNextChunk();
        } else {
          stopTtsSpeech();
        }
      }
    } else if (window.speechSynthesis.speaking || window.speechSynthesis.pending) {
      if (!IS_ANDROID) {
        window.speechSynthesis.pause();
        setTtsPlaybackControls(true, true);
      } else {
        ttsIsManualPauseCancel = true;
        currentUtterance = null;
        window.speechSynthesis.cancel();
        setTtsPlaybackControls(true, true);
        setTimeout(() => { ttsIsManualPauseCancel = false; }, 150);
      }
    }
  } catch (e) {}
}

function stopTtsSpeech() {
  if (!('speechSynthesis' in window)) return;
  try {
    ttsIsManualPauseCancel = true;
    currentUtterance = null;
    ttsFullQueueText = "";
    ttsCharOffset = 0;
    ttsChunks = [];
    ttsCurrentChunkIdx = 0;
    window.speechSynthesis.cancel();
    setTimeout(() => { ttsIsManualPauseCancel = false; }, 150);
  } catch (e) {}
  clearTtsHighlight();
  setTtsPlaybackControls(false, false);
}

function unlockTts() {
  if (!('speechSynthesis' in window)) return;
  try {
    if (window.speechSynthesis.paused && !ttsIsPaused) {
      window.speechSynthesis.resume();
    }
    window.speechSynthesis.getVoices();
    if (!ttsUnlocked) {
      const dummy = new SpeechSynthesisUtterance(' ');
      dummy.volume = 0.01;
      dummy._isDummy = true;
      window.speechSynthesis.speak(dummy);
      ttsUnlocked = true;
    }
  } catch (e) {}
}

document.addEventListener('click', unlockTts);
document.addEventListener('touchstart', unlockTts);

if ('speechSynthesis' in window) {
  window.speechSynthesis.onvoiceschanged = () => {
    try { window.speechSynthesis.getVoices(); } catch(e){}
  };
}

function buildWordTimeline(chunkText, chunkGlobalOffset, rateVal) {
  const timeline = [];
  const wordRegex = /\S+/g;
  let m;
  let cursorMs = 0;

  // Calibrated to Android Google TTS (~200 WPM at 1.0x) and scaled dynamically
  const scale = IS_ANDROID ? androidTempoScale : 1.0;
  const msPerChar = (46 / rateVal) * scale;
  const baseWordMs = (55 / rateVal) * scale;

  while ((m = wordRegex.exec(chunkText)) !== null) {
    const word = m[0];
    const cleanLen = word.replace(/[^a-zA-Z0-9]/g, '').length || word.length;
    let punctPauseMs = 0;
    if (/[,;:]$/.test(word)) punctPauseMs = (85 / rateVal) * scale;
    else if (/[.!?]$/.test(word)) punctPauseMs = (140 / rateVal) * scale;

    const durationMs = baseWordMs + (cleanLen * msPerChar) + punctPauseMs;
    timeline.push({
      startMs: cursorMs,
      endMs: cursorMs + durationMs,
      globalStart: chunkGlobalOffset + m.index
    });
    cursorMs += durationMs;
  }
  ttsCurrentChunkPredictedMs = cursorMs;
  return timeline;
}

function speakNextChunk() {
  if (ttsCurrentChunkIdx >= ttsChunks.length) {
    currentUtterance = null;
    ttsFullQueueText = "";
    ttsCharOffset = 0;
    clearTtsHighlight();
    setTtsPlaybackControls(false, false);
    return;
  }

  const chunk = ttsChunks[ttsCurrentChunkIdx];
  const rateVal = parseFloat(document.getElementById('speech-rate-slider').value) || 1.0;

  ttsIsManualPauseCancel = true;
  window.speechSynthesis.cancel();
  if (window.speechSynthesis.paused) {
    window.speechSynthesis.resume();
  }
  ttsIsManualPauseCancel = false;

  const utter = new SpeechSynthesisUtterance(chunk.text);
  currentUtterance = utter;
  utter.rate = rateVal;
  applyVoiceLanguage(utter);
  ttsSpeakStartTime = 0;
  ttsActiveWordTimeline = buildWordTimeline(chunk.text, chunk.offset, rateVal);

  utter.onboundary = (e) => {
    if (currentUtterance === utter && typeof e.charIndex === 'number') {
      ttsBoundarySupported = true;
      ttsCharOffset = chunk.offset + e.charIndex;
      highlightSpokenWordAt(ttsCharOffset);
    }
  };
  utter.onstart = () => {
    if (currentUtterance === utter) {
      ttsSpeakStartTime = Date.now();
      ttsCharOffset = chunk.offset;
      highlightSpokenWordAt(chunk.offset);
      setTtsPlaybackControls(true, false);
    }
  };
  utter.onpause = () => {
    if (currentUtterance === utter && !IS_ANDROID) setTtsPlaybackControls(true, true);
  };
  utter.onresume = () => {
    if (currentUtterance === utter) setTtsPlaybackControls(true, false);
  };
  utter.onend = () => {
    if (ttsIsManualPauseCancel) return;
    if (currentUtterance === utter) {
      // Auto-calibrate tempo from the actual measured duration of this chunk
      if (IS_ANDROID && !ttsBoundarySupported && ttsSpeakStartTime > 0 && ttsCurrentChunkPredictedMs > 250) {
        const actualMs = Date.now() - ttsSpeakStartTime;
        const measuredRatio = actualMs / ttsCurrentChunkPredictedMs;
        if (measuredRatio > 0.4 && measuredRatio < 2.2) {
          androidTempoScale = Math.max(0.5, Math.min(1.8, androidTempoScale * (0.4 + 0.6 * measuredRatio)));
        }
      }
      ttsCurrentChunkIdx++;
      speakNextChunk();
    }
  };
  utter.onerror = () => {
    if (ttsIsManualPauseCancel) return;
    if (currentUtterance === utter) {
      currentUtterance = null;
      clearTtsHighlight();
      setTtsPlaybackControls(false, false);
    }
  };

  setTtsPlaybackControls(true, false);
  window.speechSynthesis.speak(utter);
}

function speakTextUtterance(str, force = false, isResumeChunk = false, bufferStartIdx = -1, syncLcd = false) {
  if (!str || str.trim() === '') return;
  if (!isResumeChunk) {
    lastUtteranceText = str;
    ttsFullQueueText = str;
    ttsCharOffset = 0;
    ttsBufferBaseIdx = bufferStartIdx;
    ttsSyncLcdCursor = syncLcd && (bufferStartIdx >= 0);
    lastSyncedLcdWordKey = "";
    ttsBoundarySupported = false;
  }
  if (!force && currentTtsMode === 0) return;

  if ('speechSynthesis' in window) {
    try {
      ttsChunks = IS_ANDROID ? buildTtsChunks(str, 0) : [{ text: str, offset: 0 }];
      ttsCurrentChunkIdx = 0;
      speakNextChunk();
    } catch (err) {
      clearTtsHighlight();
      setTtsPlaybackControls(false, false);
    }
  } else if (force) {
    alert('Web Speech TTS is not supported in this captive browser popup. Please open in Chrome or Safari at http://braillify.local');
  }
}

function repeatLastSpeech() {
  const toSpeak = lastUtteranceText || currentFullText;
  if (!toSpeak) return;
  const isBuffer = (toSpeak === currentFullText);
  speakTextUtterance(toSpeak, true, false, isBuffer ? 0 : -1, isBuffer);
}

function speakSelection() {
  const start = Math.min(currentSelStart, currentSelEnd);
  const end = Math.max(currentSelStart, currentSelEnd);
  if (start < end && currentFullText) {
    const selText = currentFullText.substring(start, end);
    speakTextUtterance(selText, true, false, start, true);
  }
}

function speakFullTextOrSelection() {
  if (currentSelStart < currentSelEnd) {
    speakSelection();
  } else {
    speakTextUtterance(currentFullText, true, false, 0, true);
  }
}

function handleLiveTtsFeedback(d) {
  if (currentTtsMode === 0) return;

  const newText = d.fullText || "";
  const oldText = lastSpokenText;
  const newPos = d.cursor || 0;

  if (newText !== oldText && newText.length > 0) {
    const spacePressed = (newPos > 0 && newText[newPos - 1] === ' ');

    if (spacePressed) {
      if (currentTtsMode === 1 || currentTtsMode === 2) {
        const leftText = newText.substring(0, newPos - 1);
        const match = leftText.match(/([a-zA-Z0-9]+)$/);
        if (match) {
          const wordStartIdx = leftText.length - match[1].length;
          speakTextUtterance(match[1], false, false, wordStartIdx);
        } else if (currentTtsMode === 1) {
          speakTextUtterance("space", false, false, -1);
        }
      } else if (currentTtsMode === 3) {
        speakTextUtterance(newText.trim(), false, false, 0);
      }
    } else {
      const diffLen = newText.length - oldText.length;
      if (diffLen > 0 || (oldText.length === 0 && newText.length > 0)) {
        const actualDiff = diffLen > 0 ? diffLen : newText.length;
        const insertedStart = Math.max(0, newPos - actualDiff);
        const insertedChunk = newText.substring(insertedStart, newPos);

        if (currentTtsMode === 1) {
          let chunkToSpeak = insertedChunk;
          const lowerChunk = chunkToSpeak.toLowerCase();
          
          const phoneticMap = {
            'ch': 'ch', 'gh': 'G H', 'sh': 'sh', 'th': 'th', 'wh': 'W H',
            'ed': 'E D', 'er': 'er', 'ow': 'ow', 'en': 'E N', 'ar': 'ar',
            'ou': 'ow', 'ea': 'E A', 'bb': 'B B', 'cc': 'C C', 'dd': 'D D',
            'ff': 'F F', 'gg': 'G G', 'in': 'in', 'by': 'by', 'st': 'S T', 'ing': 'ing'
          };
          if (phoneticMap[lowerChunk]) {
            chunkToSpeak = phoneticMap[lowerChunk];
          }

          if (chunkToSpeak.trim().length > 0) {
            speakTextUtterance(chunkToSpeak, false, false, insertedStart);
          }
        } else if (currentTtsMode === 3) {
          speakTextUtterance(newText.trim(), false, false, 0);
        }
      }
    }
  }

  lastSpokenText = newText;
  lastSpokenCursor = newPos;
}

function copySelection() {
  const start = Math.min(currentSelStart, currentSelEnd);
  const end = Math.max(currentSelStart, currentSelEnd);

  if (start < end && currentFullText) {
    const selText = currentFullText.substring(start, end);
    const selCopyBtn = document.getElementById('sel-copy-btn');

    const flashSelCopyStatus = () => {
      if (selCopyBtn) {
        selCopyBtn.innerText = 'Copied!';
        setTimeout(() => selCopyBtn.innerText = '📋 Copy', 1500);
      }
    };

    if (navigator.clipboard && navigator.clipboard.writeText) {
      navigator.clipboard.writeText(selText)
        .then(flashSelCopyStatus)
        .catch(() => fallbackCopyText(selText, flashSelCopyStatus));
    } else {
      fallbackCopyText(selText, flashSelCopyStatus);
    }
  }
}

function copyFullText(){
  const text = currentFullText;
  if (!text) return;

  if (navigator.clipboard && navigator.clipboard.writeText) {
    navigator.clipboard.writeText(text)
      .then(() => flashCopyStatus())
      .catch(() => fallbackCopyText(text, flashCopyStatus));
  } else {
    fallbackCopyText(text, flashCopyStatus);
  }
}

function flashCopyStatus(){
  const label = document.getElementById('copy-btn-text');
  label.innerText = 'Copied!';
  setTimeout(() => label.innerText = 'Copy', 1500);
}

function deleteSelectionWeb() {
  sendKey('D');
}

function setCursorPos(idx) {
  apiFetch('/api/setcursor?pos=' + idx).then(d => updateState(d)).catch(() => {});
}

function sendKey(k) {
  apiFetch('/api/key?k=' + encodeURIComponent(k)).then(d => updateState(d)).catch(() => {});
}

function sendCmd(action, val = null) {
  let url = '/api/cmd?action=' + encodeURIComponent(action);
  if (val !== null) url += '&val=' + encodeURIComponent(val);
  apiFetch(url).then(d => updateState(d)).catch(() => {});
}

/* ---------- SWIPE-TO-TEXT (BRAILLE DOT-GLIDE) ---------- */
const DOT_KEY_BITS = {
  '2': 1,  // Dot 1
  '5': 2,  // Dot 2
  '8': 4,  // Dot 3
  '3': 8,  // Dot 4
  '6': 16, // Dot 5
  '9': 32  // Dot 6
};

const BIT_TO_KEY = {
  1: '2',
  2: '5',
  4: '8',
  8: '3',
  16: '6',
  32: '9'
};

let swipeTypingEnabled = true;
let pendingDotKey = null;
let pendingDotBtn = null;
let isSwipingDots = false;
let isCommittingSwipe = false;
let swipePreviewHoldUntil = 0;
let swipePreviewSeq = 0;
let swipePreviewController = null;
let swipeBaseBits = 0;
let swipeVisitedKeys = new Set();
let swipeMask = 0;

function clearSwipeHighlights() {
  document.querySelectorAll('.key-btn.swipe-lit').forEach(el => el.classList.remove('swipe-lit'));
}

function syncSwipePreviewFromDevice(bits) {
  if (swipePreviewController) swipePreviewController.abort();
  swipePreviewController = new AbortController();
  const seq = ++swipePreviewSeq;

  fetch(withPin(`/api/cell?bits=${bits}&commit=0`), { signal: swipePreviewController.signal, cache: 'no-store' })
    .then(r => r.json())
    .then(d => {
      if (seq !== swipePreviewSeq) return;
      const previewEl = document.getElementById('char-preview');
      if (previewEl) previewEl.innerText = d.preview || '~';
    })
    .catch(() => {});
}

function registerSwipeDot(keyCode, btnEl) {
  const bit = DOT_KEY_BITS[keyCode];
  if (!bit || swipeVisitedKeys.has(keyCode)) return;

  swipeVisitedKeys.add(keyCode);
  swipeMask |= bit;
  if (btnEl) btnEl.classList.add('swipe-lit');

  currentBits = (swipeBaseBits | swipeMask);
  updateDotsUI();
  syncSwipePreviewFromDevice(currentBits);

  if (navigator.vibrate) {
    try { navigator.vibrate(15); } catch (e) {}
  }
}

function promoteToDotSwipe(secondKey, secondBtn) {
  isSwipingDots = true;
  swipeBaseBits = currentBits;
  swipeVisitedKeys.clear();
  swipeMask = 0;

  const carousel = document.getElementById('keypad-carousel');
  if (carousel) carousel.style.overflowX = 'hidden';

  if (pendingDotKey) {
    registerSwipeDot(pendingDotKey, pendingDotBtn);
  }
  registerSwipeDot(secondKey, secondBtn);
}

function resetPendingDot() {
  pendingDotKey = null;
  pendingDotBtn = null;
  clearSwipeHighlights();
}

async function sendFallbackDotSequence(mask, commitCell) {
  const bits = [1, 2, 4, 8, 16, 32];
  for (const bit of bits) {
    if (mask & bit) {
      await apiFetch('/api/key?k=' + encodeURIComponent(BIT_TO_KEY[bit]));
    }
  }
  if (commitCell) {
    const d = await apiFetch('/api/key?k=' + encodeURIComponent('#'));
    updateState(d);
  }
}

function finishDotSwipe(commitCell = true) {
  const finalBits = (swipeBaseBits | swipeMask);

  isSwipingDots = false;
  pendingDotKey = null;
  pendingDotBtn = null;
  swipeVisitedKeys.clear();
  swipeMask = 0;
  clearSwipeHighlights();

  const carousel = document.getElementById('keypad-carousel');
  if (carousel) carousel.style.overflowX = 'auto';

  if (finalBits > 0) {
    if (swipePreviewController) swipePreviewController.abort();
    swipePreviewSeq++;
    swipePreviewHoldUntil = Date.now() + 650;
    isCommittingSwipe = true;

    apiFetch(`/api/cell?bits=${finalBits}&commit=${commitCell ? 1 : 0}`)
      .then(d => {
        isCommittingSwipe = false;
        updateState(d);
      })
      .catch(() =>
        sendFallbackDotSequence(finalBits, commitCell)
          .catch(() => {})
          .finally(() => { isCommittingSwipe = false; })
      );
  }
}

document.querySelectorAll('.key-btn').forEach(btn => {
  const k = btn.getAttribute('data-key');
  if (!k) return;

  const isDotKey = Object.prototype.hasOwnProperty.call(DOT_KEY_BITS, k);

  btn.addEventListener('mousedown', (e) => {
    e.preventDefault();
    if (swipeTypingEnabled && isDotKey) {
      pendingDotKey = k;
      pendingDotBtn = btn;
      btn.classList.add('swipe-lit');
    } else {
      startKeyHold(k);
    }
  });

  btn.addEventListener('mouseenter', () => {
    if (!isDotKey) return;
    if (isSwipingDots) {
      registerSwipeDot(k, btn);
    } else if (pendingDotKey && pendingDotKey !== k) {
      promoteToDotSwipe(k, btn);
    }
  });

  btn.addEventListener('mouseup', (e) => {
    e.preventDefault();
    if (isSwipingDots) {
      finishDotSwipe(true);
    } else if (pendingDotKey) {
      const tappedKey = pendingDotKey;
      resetPendingDot();
      sendKey(tappedKey);
    } else {
      stopKeyHold();
    }
  });

  btn.addEventListener('mouseleave', () => {
    if (!isSwipingDots && !pendingDotKey) stopKeyHold();
  });

  btn.addEventListener('touchstart', (e) => {
    e.preventDefault();
    if (swipeTypingEnabled && isDotKey) {
      pendingDotKey = k;
      pendingDotBtn = btn;
      btn.classList.add('swipe-lit');
    } else {
      startKeyHold(k);
    }
  }, { passive: false });

  btn.addEventListener('touchmove', (e) => {
    if (!isSwipingDots && !pendingDotKey) return;
    e.preventDefault();

    const touch = e.touches[0];
    const targetEl = document.elementFromPoint(touch.clientX, touch.clientY);
    const hoveredBtn = targetEl ? targetEl.closest('.key-btn') : null;
    const hoveredKey = hoveredBtn ? hoveredBtn.getAttribute('data-key') : null;
    if (!hoveredKey || !Object.prototype.hasOwnProperty.call(DOT_KEY_BITS, hoveredKey)) return;

    if (isSwipingDots) {
      registerSwipeDot(hoveredKey, hoveredBtn);
    } else if (pendingDotKey && hoveredKey !== pendingDotKey) {
      promoteToDotSwipe(hoveredKey, hoveredBtn);
    }
  }, { passive: false });

  btn.addEventListener('touchend', (e) => {
    e.preventDefault();
    if (isSwipingDots) {
      finishDotSwipe(true);
    } else if (pendingDotKey) {
      const tappedKey = pendingDotKey;
      resetPendingDot();
      sendKey(tappedKey);
    } else {
      stopKeyHold();
    }
  }, { passive: false });

  btn.addEventListener('touchcancel', () => {
    if (isSwipingDots) {
      finishDotSwipe(false);
    } else if (pendingDotKey) {
      resetPendingDot();
    } else {
      stopKeyHold();
    }
  });
});

window.addEventListener('mouseup', () => {
  if (isSwipingDots) {
    finishDotSwipe(true);
  } else if (pendingDotKey) {
    resetPendingDot();
  }
});

function updateDotsUI() {
  const bitsVal = Number.isFinite(currentBits) ? currentBits : 0;
  const dots = [1, 2, 4, 8, 16, 32];
  const btnMap = [1, 2, 3, 4, 5, 6];
  dots.forEach((bit, idx) => {
    const active = Boolean(bit & bitsVal);
    const el = document.getElementById('vdot' + btnMap[idx]);
    const fcEl = document.getElementById('fcdot' + btnMap[idx]);
    if (el) active ? el.classList.add('active') : el.classList.remove('active');
    if (fcEl) active ? fcEl.classList.add('active') : fcEl.classList.remove('active');
  });
  document.getElementById('bit-val').innerText = '0b' + bitsVal.toString(2).padStart(6, '0');
  document.getElementById('dec-val').innerText = bitsVal;
}

function updateWifiSignalUI(connected, rssi) {
  const symbolEl = document.getElementById('sig-symbol');
  const dbmLabel = document.getElementById('sig-dbm-label');

  if (!connected || rssi <= -99) {
    symbolEl.innerText = '📡';
    dbmLabel.innerText = 'AP Mode';
    return;
  }

  dbmLabel.innerText = rssi + ' dBm';

  if (rssi >= -55) symbolEl.innerText = '🛜';
  else symbolEl.innerText = '📶';
}

const DEV_MODE =
  window.location.protocol === 'file:' ||
  new URLSearchParams(window.location.search).get('dev') === '1' ||
  ['127.0.0.1', 'localhost', '192.168.1.15'].includes(window.location.hostname);

let currentBootId = null;
let failedPollCount = 0;
let isDeviceDisconnected = false;
let pollTimer = null;
let inFlightCmdCount = 0;
const DISCONNECT_THRESHOLD = 2;

function setDisconnectedState(disconnected, force = false) {
  if (DEV_MODE && !force) return;

  const pill = document.getElementById('disconnect-modal');
  const statusText = document.getElementById('disconnect-status-text');
  if (!pill) return;

  if (disconnected) {
    if (!isDeviceDisconnected) {
      isDeviceDisconnected = true;
      pill.style.display = 'inline-flex';
    }
    if (statusText) statusText.innerText = 'Offline • Reconnecting...';
  } else {
    isDeviceDisconnected = false;
    failedPollCount = 0;
    pill.style.display = 'none';
  }
}

let stateEpoch = 0;

async function apiFetch(url, timeoutMs = 2500, isBackgroundPoll = false) {
  if (DEV_MODE) return Promise.reject(new Error('DEV_MODE active'));

  if (!isBackgroundPoll) {
    inFlightCmdCount++;
    stateEpoch++;
  }
  const reqEpoch = stateEpoch;

  try {
    const res = await fetchWithTimeout(withPin(url), {}, timeoutMs);
    if (!res.ok) throw new Error('HTTP ' + res.status);

    const data = await res.json();
    failedPollCount = 0;
    if (isDeviceDisconnected) setDisconnectedState(false);

    // Discard stale background poll if a user command ran while it was in flight
    if (isBackgroundPoll && (reqEpoch !== stateEpoch || inFlightCmdCount > 0)) {
      return null;
    }
    return data;
  } catch (err) {
    if (Date.now() >= wifiBusyUntil) {
      failedPollCount++;
      if (failedPollCount >= DISCONNECT_THRESHOLD) {
        setDisconnectedState(true);
      }
    }
    throw err;
  } finally {
    if (!isBackgroundPoll) inFlightCmdCount = Math.max(0, inFlightCmdCount - 1);
  }
}

async function fetchWithTimeout(url, options = {}, timeoutMs = 2500) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), timeoutMs);
  try {
    return await fetch(url, { ...options, signal: controller.signal, cache: 'no-store' });
  } finally {
    clearTimeout(timer);
  }
}

function scheduleNextPoll() {
  clearTimeout(pollTimer);
  const interval = isDeviceDisconnected ? 1200 : (document.hidden ? 1000 : 350);
  pollTimer = setTimeout(pollState, interval);
}

async function manualReconnectCheck() {
  const btn = document.getElementById('retry-connect-btn');
  const statusText = document.getElementById('disconnect-status-text');
  if (btn) btn.disabled = true;
  if (statusText) statusText.innerText = 'Checking connection...';

  clearTimeout(pollTimer);
  isPolling = false;

  try {
    const d = await apiFetch('/api/state', 2500, false);
    setDisconnectedState(false);
    updateState(d);
  } catch (err) {
    setDisconnectedState(true);
    if (statusText) statusText.innerText = 'Still unreachable. Retrying...';
  } finally {
    if (btn) btn.disabled = false;
    scheduleNextPoll();
  }
}

window.addEventListener('offline', () => setDisconnectedState(true));
window.addEventListener('online', () => manualReconnectCheck());

function updateState(d){
  if (isFirstStateUpdate) {
    lastSpokenText = d.fullText || "";
    lastSpokenCursor = d.cursor || 0;
    isFirstStateUpdate = false;
  } else {
    handleLiveTtsFeedback(d);
  }

  if (d.mode !== undefined) {
    currentDeviceMode = d.mode;
  }

  if (!ttsSyncLcdCursor && !lcdCursorSyncInFlight) {
    renderVirtualLcd(d);
  }

  if (typeof d.readAloudSeq === 'number') {
    if (lastReadAloudSeq === null) {
      lastReadAloudSeq = d.readAloudSeq;
    } else if (d.readAloudSeq !== lastReadAloudSeq) {
      lastReadAloudSeq = d.readAloudSeq;
      const text = (d.fullText || '').trim();
      if (text) {
        speakTextUtterance(text, true, false, 0, true);
      }
    }
  }

  syncPinLockState(Boolean(d.hasPin));
  deviceHasPin = Boolean(d.hasPin);

  if (d.setupDone === false && !hasSetupWizardPrompted) {
    hasSetupWizardPrompted = true;
    openWizardModal();
  }

  if (d.contractionMode !== undefined) {
    updateContractionBadge(d.contractionMode);
  }

  updateWifiSignalUI(d.wifiConnected, d.rssi);

  if (!isSwipingDots && !isCommittingSwipe) {
    if (typeof d.bits === 'number') {
      currentBits = d.bits;
      updateDotsUI();
    }
    if (Date.now() >= swipePreviewHoldUntil && d.preview !== undefined) {
      document.getElementById('char-preview').innerText = d.preview || '~';
    }
  }
  
  renderFullText(
    d.fullText || "",
    d.cursor || 0,
    d.brailleArray || [],
    d.selStart || 0,
    d.selEnd || 0,
    d.displayText,
    d.displayCursor
  );

  if (d.bootId !== undefined) {
    if (currentBootId === null) {
      currentBootId = d.bootId;
    } else if (currentBootId !== d.bootId) {
      location.reload();
      return;
    }
  }
    
  if(d.wifiStatus) document.getElementById('wifi-status-label').innerText = d.wifiStatus;

  if (d.feedbackMode !== undefined) {
    currentFeedbackMode = d.feedbackMode;
  }

  if (d.ttsMode !== undefined) {
    currentTtsMode = d.ttsMode;
  }

  if (d.brightness !== undefined && document.activeElement !== document.getElementById('brightness-slider')) {
    currentBrightness = d.brightness;
    document.getElementById('brightness-slider').value = d.brightness;
    document.getElementById('brightness-val-label').innerText = d.brightness + '%';
  }

  if (d.lcdTimeout !== undefined) {
    currentLcdTimeout = parseInt(d.lcdTimeout, 10) || 0;
    const standbySelect = document.getElementById('lcd-standby-select');
    const standbyLabel = document.getElementById('lcd-standby-label');
    if (standbySelect && document.activeElement !== standbySelect) {
      standbySelect.value = String(currentLcdTimeout);
    }
    if (standbyLabel) {
      standbyLabel.innerText = formatStandbyLabel(currentLcdTimeout);
    }
  }

  if (d.volume !== undefined) {
    if (currentFeedbackMode === 0 && d.volume > 0) {
      currentVolume = d.volume;
    }
    if (document.activeElement !== document.getElementById('volume-slider')) {
      const displayVol = (currentFeedbackMode === 1) ? 0 : d.volume;
      document.getElementById('volume-slider').value = displayVol;
      document.getElementById('volume-val-label').innerText = (displayVol > 0) ? displayVol + '%' : 'MUTED (0%)';
    }
  }

  if (d.ttsLang !== undefined) {
    currentTtsLang = d.ttsLang || 'auto';
    localStorage.setItem('braillify_tts_lang', currentTtsLang);
    syncTtsLangUI(currentTtsLang);
  }

  if (d.autoUpdate !== undefined) {
    currentAutoUpdate = Boolean(d.autoUpdate);
    const autoUpdEl = document.getElementById('auto-update-toggle');
    if (autoUpdEl && document.activeElement !== autoUpdEl) {
      autoUpdEl.checked = currentAutoUpdate;
    }
  }

  if (typeof d.showBrailleLcd === 'boolean') {
    currentShowBrailleLcd = d.showBrailleLcd;
    const brailleLcdToggle = document.getElementById('brailleLcdModeToggle');
    if (brailleLcdToggle && document.activeElement !== brailleLcdToggle) {
      brailleLcdToggle.checked = currentShowBrailleLcd;
    }
  }
  if (d.banner0 || d.banner1) {
    localBanner0 = d.banner0;
    localBanner1 = d.banner1;
    localBannerUntil = Date.now() + 900;
  }

  currentFullText = d.fullText || "";
  currentCursorPos = d.cursor || 0;

  checkFlashcardAnswer(d);
}

let isUpdatingOta = false;
function resetOtaBtn(msg) {
  isUpdatingOta = false;
  const btn = document.getElementById('ota-btn');
  const statusEl = document.getElementById('ota-status');
  if (btn) {
    btn.disabled = false;
    btn.innerText = '⚡ Check & Update Firmware (GitHub OTA)';
  }
  if (statusEl && msg) {
    statusEl.innerText = msg;
  }
}

async function triggerOtaUpdate() {
  if (isUpdatingOta) return;
  const btn = document.getElementById('ota-btn');
  const statusEl = document.getElementById('ota-status');

  if (!confirm('Start firmware update directly from GitHub?')) return;

  isUpdatingOta = true;
  btn.disabled = true;
  btn.innerText = '⚡ Updating...';
  statusEl.innerText = 'Triggering OTA process...';

  try {
    const res = await fetch(withPin('/api/ota_update'));
    const data = await res.json();
    statusEl.innerText = data.status || 'OTA update initiated on ESP32!';
  } catch (err) {
    resetOtaBtn('❌ Connection lost or failed to initiate OTA update.');
  }
}
let hasAnnouncedConnect = false;
let isPolling = false;

async function pollState() {
  if (DEV_MODE) {
    updateState({
      fullText: 'Hello Braillify! 123',
      displayText: '^Hello ^Braillify! #123',
      brailleArray: [32, 19, 17, 7, 7, 21, 0, 32, 3, 23, 1, 10, 7, 7, 10, 11, 61, 22, 0, 60, 1, 3, 9],
      cursor: 20,
      displayCursor: 23,
      lcd1: 'Braillify! 123_ ',
      lcd0: 'Mode: AUTO      ',
      bits: 0,
      preview: '~',
      mode: 0,
      wifiConnected: true,
      rssi: -64,
      hasPin: false,
      setupDone: true
    });
    return;
  }
  if (isPolling || inFlightCmdCount > 0) {
    scheduleNextPoll();
    return;
  }

  isPolling = true;
  clearTimeout(pollTimer);
  const wasDisconnected = isDeviceDisconnected;

  try {
    const d = await apiFetch('/api/state', 4000, true);
    if (d) {
      updateState(d);
    }
  } catch (e) {
  } finally {
    isPolling = false;
    scheduleNextPoll();
  }
}

nextFlashcardTarget();
pollState();

const activeShortcutKeys = new Set();
const IS_MAC = /Mac|iPhone|iPad|iPod/i.test(navigator.platform || navigator.userAgent || '');

function triggerShortcutVisual(dataKey) {
  const btn = document.querySelector(`.key-btn[data-key="${CSS.escape(dataKey)}"]`);
  if (!btn) return;
  btn.style.transform = 'translate(2px, 2px)';
  btn.style.boxShadow = '0px 0px 0px var(--border)';
  setTimeout(() => {
    btn.style.transform = '';
    btn.style.boxShadow = '';
  }, 110);
}

function triggerButtonSelectorVisual(selector) {
  const btn = document.querySelector(selector);
  if (!btn) return;
  btn.style.transform = 'translate(2px, 2px)';
  btn.style.boxShadow = '0px 0px 0px var(--border)';
  setTimeout(() => {
    btn.style.transform = '';
    btn.style.boxShadow = '';
  }, 110);
}

function closeAnyDismissibleModal() {
  const activeModal = document.querySelector('.modal-overlay.active');
  if (!activeModal) return false;

  switch (activeModal.id) {
    case 'settings-modal':
      closeSettingsModal();
      return true;
    case 'flashcard-modal':
      closeFlashcardModal();
      return true;
    case 'camera-modal':
      closeCameraModal();
      return true;
    case 'ueb-cheat-modal':
      closeUebCheatModal();
      return true;
    case 'logs-modal':
      closeLogsModal();
      return true;
    default:
      return false;
  }
}

// Update button hover tooltips with OS-appropriate modifier labels (⌘ vs Ctrl)
(function applyShortcutTooltips() {
  const mod = IS_MAC ? '⌘' : 'Ctrl+';
  const alt = IS_MAC ? '⌥' : 'Alt+';
  const tipUpdates = [
    ['button[onclick="sendCmd(\'select_all\')"]', `Select All Text (${mod}A)`],
    ['button[onclick="sendCmd(\'select_word\')"]', `Select Current Word (${alt}W)`],
    ['button[onclick="pasteFromClipboard()"]', `Paste Text from Clipboard (${mod}V)`],
    ['button[onclick="confirmClearAll()"]', `Clear Entire Text Buffer (${mod}Backspace)`],
    ['button[onclick="setCursorPos(0)"]', `Move Cursor to Beginning (${IS_MAC ? '⌘←' : 'Home'})`],
    ['button[onclick="setCursorPos(currentFullText.length)"]', `Move Cursor to End (${IS_MAC ? '⌘→' : 'End'})`],
    ['button[onclick="sendCmd(\'word_left\')"]', `Jump One Word Left (${IS_MAC ? '⌥←' : 'Ctrl+←'})`],
    ['button[onclick="sendCmd(\'word_right\')"]', `Jump One Word Right (${IS_MAC ? '⌥→' : 'Ctrl+→'})`],
    ['#copy-btn', `Copy to Clipboard (${mod}C)`],
    ['#tts-btn', `Read Text Aloud (${alt}S)`],
    ['#tts-pause-btn', `Pause or Resume Speech (${alt}P)`],
    ['button[onclick="repeatLastSpeech()"]', `Repeat Last Spoken Text (${alt}R)`],
    ['button[onclick="openUebCheatModal()"]', `Browse & Search Contractions (${mod}K)`],
    ['button[onclick="cycleContractionLang()"]', `Switch Contraction Mode (${alt}C)`],
    ['button[onclick="downloadNoteFile(\'txt\')"]', `Download Plain Text .txt (${mod}E)`],
    ['button[onclick="downloadNoteFile(\'brf\')"]', `Download Braille Ready .brf (${mod}Shift+E)`],
    ['button[onclick="openSettingsModal(\'sound\')"]', `Open Device Settings (${mod},)`]
  ];

  tipUpdates.forEach(([selector, title]) => {
    const el = document.querySelector(selector);
    if (el) el.title = title;
  });
})();

document.addEventListener('keydown', (e) => {
  if (!isAuthenticated || isDeviceDisconnected) return;

  const tag = (document.activeElement && document.activeElement.tagName) || '';
  const isFormField = (tag === 'INPUT' || tag === 'TEXTAREA' || tag === 'SELECT');

  // Allow Escape to blur focused inputs or close active modals
  if (e.key === 'Escape') {
    if (isFormField) {
      document.activeElement.blur();
      return;
    }
    if (closeAnyDismissibleModal()) {
      e.preventDefault();
      return;
    }
    if (currentSelStart !== currentSelEnd) {
      e.preventDefault();
      setCursorPos(currentCursorPos);
      return;
    }
    if (ttsIsPaused || (window.speechSynthesis && window.speechSynthesis.speaking)) {
      e.preventDefault();
      stopTtsSpeech();
      return;
    }
  }

  if (isFormField) return;

  const activeModal = document.querySelector('.modal-overlay.active');
  // Block global shortcuts when non-flashcard modals (Settings, Logs, Search, Camera, Wizard) are open
  if (activeModal && activeModal.id !== 'flashcard-modal') return;

  const mod = e.ctrlKey || e.metaKey;
  const keyLower = e.key.toLowerCase();

  // 1. Primary Modifier Shortcuts: Ctrl (Windows/Linux) or Cmd (macOS)
  if (mod && !e.altKey) {
    // Select All: Ctrl+A / Cmd+A
    if (keyLower === 'a' && !e.shiftKey) {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'select_all\')"]');
      sendCmd('select_all');
      return;
    }

    // Copy: Ctrl+C / Cmd+C (copies active selection if present, otherwise full buffer)
    if (keyLower === 'c' && !e.shiftKey) {
      e.preventDefault();
      if (currentSelStart < currentSelEnd) {
        triggerButtonSelectorVisual('#sel-copy-btn');
        copySelection();
      } else {
        triggerButtonSelectorVisual('#copy-btn');
        copyFullText();
      }
      return;
    }

    // Cut: Ctrl+X / Cmd+X
    if (keyLower === 'x' && !e.shiftKey) {
      if (currentSelStart < currentSelEnd) {
        e.preventDefault();
        copySelection();
        deleteSelectionWeb();
      }
      return;
    }

    // Paste: Ctrl+V / Cmd+V
    if (keyLower === 'v' && !e.shiftKey) {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="pasteFromClipboard()"]');
      pasteFromClipboard();
      return;
    }

    // Undo: Ctrl+Z / Cmd+Z
    if (keyLower === 'z' && !e.shiftKey) {
      e.preventDefault();
      triggerShortcutVisual('1');
      sendKey('1');
      return;
    }

    // Save to Memory: Ctrl+S / Cmd+S
    if (keyLower === 's' && !e.shiftKey) {
      e.preventDefault();
      triggerShortcutVisual('A');
      sendKey('A');
      return;
    }

    // Load from Memory: Ctrl+O / Cmd+O
    if (keyLower === 'o' && !e.shiftKey) {
      e.preventDefault();
      triggerShortcutVisual('B');
      sendKey('B');
      return;
    }

    // Export .TXT (Ctrl/Cmd+E) or .BRF (Ctrl/Cmd+Shift+E)
    if (keyLower === 'e') {
      e.preventDefault();
      downloadNoteFile(e.shiftKey ? 'brf' : 'txt');
      return;
    }

    // Quick Contraction Search Modal: Ctrl+K / Cmd+K
    if (keyLower === 'k' && !e.shiftKey) {
      e.preventDefault();
      openUebCheatModal();
      return;
    }

    // Device Settings: Ctrl+, / Cmd+,
    if (e.key === ',' && !e.shiftKey) {
      e.preventDefault();
      openSettingsModal('sound');
      return;
    }

    // Clear All Buffer: Ctrl+Backspace / Cmd+Backspace
    if (e.key === 'Backspace' || e.key === 'Delete') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="confirmClearAll()"]');
      confirmClearAll();
      return;
    }

    // macOS Cmd+Left / Cmd+Right -> Start / End of buffer
    if (e.metaKey && e.key === 'ArrowLeft') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="setCursorPos(0)"]');
      setCursorPos(0);
      return;
    }
    if (e.metaKey && e.key === 'ArrowRight') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="setCursorPos(currentFullText.length)"]');
      setCursorPos(currentFullText.length);
      return;
    }

    // Windows/Linux Ctrl+Left / Ctrl+Right -> Jump by Word
    if (e.ctrlKey && !e.metaKey && e.key === 'ArrowLeft') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'word_left\')"]');
      sendCmd('word_left');
      return;
    }
    if (e.ctrlKey && !e.metaKey && e.key === 'ArrowRight') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'word_right\')"]');
      sendCmd('word_right');
      return;
    }

    return;
  }

  // 2. Alt / Option Shortcuts (uses e.code so macOS Option symbols work reliably)
  if (e.altKey && !mod) {
    // macOS Option+Left / Option+Right -> Jump by Word
    if (e.key === 'ArrowLeft') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'word_left\')"]');
      sendCmd('word_left');
      return;
    }
    if (e.key === 'ArrowRight') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'word_right\')"]');
      sendCmd('word_right');
      return;
    }

    // Select Current Word: Alt+W / Option+W
    if (e.code === 'KeyW') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="sendCmd(\'select_word\')"]');
      sendCmd('select_word');
      return;
    }

    // Speak Full Text or Selection: Alt+S / Option+S
    if (e.code === 'KeyS') {
      e.preventDefault();
      triggerButtonSelectorVisual('#tts-btn');
      speakFullTextOrSelection();
      return;
    }

    // Pause / Resume TTS: Alt+P / Option+P
    if (e.code === 'KeyP') {
      e.preventDefault();
      triggerButtonSelectorVisual('#tts-pause-btn');
      toggleTtsPauseResume();
      return;
    }

    // Repeat Last TTS Utterance: Alt+R / Option+R
    if (e.code === 'KeyR') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="repeatLastSpeech()"]');
      repeatLastSpeech();
      return;
    }

    // Toggle Braille Pattern LCD Mode: Alt+B / Option+B
    if (e.code === 'KeyB') {
      e.preventDefault();
      setBrailleLcdMode(!currentShowBrailleLcd);
      return;
    }

    // Cycle Contraction Language (UEB G2 / Filipino / G1): Alt+C / Option+C
    if (e.code === 'KeyC') {
      e.preventDefault();
      triggerButtonSelectorVisual('button[onclick="cycleContractionLang()"]');
      cycleContractionLang();
      return;
    }

    // Alt+1..4 -> Switch Decks | Alt+Shift+1..4 -> Select Memory Slots 1..4
    const digitMatch = e.code.match(/^Digit([1-4])$/);
    if (digitMatch) {
      e.preventDefault();
      const num = parseInt(digitMatch[1], 10);
      if (e.shiftKey) {
        selectMemorySlot(num);
      } else {
        goToDeck(num - 1);
      }
      return;
    }

    return;
  }

  // 3. Unmodified Navigation & Deck Shortcuts
  if (e.key === 'Home') {
    e.preventDefault();
    triggerButtonSelectorVisual('button[onclick="setCursorPos(0)"]');
    setCursorPos(0);
    return;
  }
  if (e.key === 'End') {
    e.preventDefault();
    triggerButtonSelectorVisual('button[onclick="setCursorPos(currentFullText.length)"]');
    setCursorPos(currentFullText.length);
    return;
  }
  if (e.key === '[') {
    e.preventDefault();
    stepDeck(-1);
    return;
  }
  if (e.key === ']') {
    e.preventDefault();
    stepDeck(1);
    return;
  }

  // 4. Primary 6-Dot Braille Keypad & Control Keys
  const keyMap = {
    '8': '2', 'f': '2', 'F': '2',
    '5': '5', 'd': '5', 'D': '5',
    '2': '8', 's': '8', 'S': '8',
    '9': '3', 'j': '3', 'J': '3',
    '6': '6', 'k': '6', 'K': '6',
    '3': '9', 'l': '9', 'L': '9',
    ' ': '0', '0': '0',
    'Enter': '#',
    'Backspace': 'D', 'Delete': 'D',
    'ArrowLeft': '7', '4': '7',
    'ArrowRight': 'C',
    'u': '1', 'U': '1', 'z': '1', 'Z': '1',
    'm': '4', 'M': '4',
    'Tab': '*', '*': '*',
    '1': 'A',
    '7': 'B'
  };

  const mappedKey = keyMap[e.key];
  if (!mappedKey) return;

  e.preventDefault();

  const repeatable = ['0', 'D', '7', 'C'].includes(mappedKey);
  if (e.repeat && !repeatable) return;

  activeShortcutKeys.add(e.key);
  triggerShortcutVisual(mappedKey);
  sendKey(mappedKey);
});

document.addEventListener('keyup', (e) => {
  activeShortcutKeys.delete(e.key);
});
</script>
</body>
</html>
)rawliteral";

#endif // WEB_PAGES_H
