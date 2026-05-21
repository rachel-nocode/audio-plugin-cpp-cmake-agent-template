---
version: alpha
name: Audio Plugin Agent Template Visual System
description: Visual rules for the human-facing audio plugin C++/CMake agent template.
colors:
  primary: "#6E7BFF"
  secondary: "#38D39F"
  accent: "#FFB86C"
  surface: "#101116"
  surface-container: "#191C24"
  on-surface: "#F7F3EA"
  muted: "#AAB1C2"
  outline: "#303545"
typography:
  headline-lg:
    fontFamily: Inter, system-ui, sans-serif
    fontSize: 56px
    fontWeight: 800
    lineHeight: 1
    letterSpacing: 0em
  headline-md:
    fontFamily: Inter, system-ui, sans-serif
    fontSize: 28px
    fontWeight: 800
    lineHeight: 1.15
    letterSpacing: 0em
  body-md:
    fontFamily: Inter, system-ui, sans-serif
    fontSize: 16px
    fontWeight: 400
    lineHeight: 1.5
    letterSpacing: 0em
  label-sm:
    fontFamily: Inter, system-ui, sans-serif
    fontSize: 12px
    fontWeight: 800
    lineHeight: 1
    letterSpacing: 0.08em
spacing:
  xs: 4px
  sm: 8px
  md: 16px
  lg: 24px
  xl: 40px
rounded:
  sm: 4px
  md: 8px
  lg: 12px
  full: 9999px
components:
  setup-card:
    backgroundColor: "{colors.surface-container}"
    textColor: "{colors.on-surface}"
    rounded: "{rounded.lg}"
    padding: "{spacing.lg}"
  primary-button:
    backgroundColor: "{colors.primary}"
    textColor: "{colors.surface}"
    rounded: "{rounded.full}"
  success-chip:
    backgroundColor: "{colors.secondary}"
    textColor: "{colors.surface}"
    rounded: "{rounded.full}"
  caution-chip:
    backgroundColor: "{colors.accent}"
    textColor: "{colors.surface}"
    rounded: "{rounded.full}"
  quiet-chip:
    backgroundColor: "{colors.outline}"
    textColor: "{colors.muted}"
    rounded: "{rounded.full}"
---

## Overview

Dark, useful, music-tech focused. Feels like a premium audio plugin control room, not a generic coding template.

## Colors

Use violet for primary actions, green for working audio/build success, amber for caution and QA risk.

## Typography

Keep headings bold and readable on screen. Use compact labels for folders, checks, and prompts.

## Layout

Human-facing guide is one self-contained HTML page. Agent-facing docs stay Markdown.

## Do's and Don'ts

Do make C++/CMake and audio QA obvious. Do keep the template framework-neutral.

Don't include finished plugin source. Don't clone another company's UI or brand.
