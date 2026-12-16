+++
title = "Shortcuts and command palette"
description = "Ctrl+K command palette, global hotkeys, and every in-app shortcut with its default."
weight = 80
toc = true
+++

## Command palette {#palette}

Press **Ctrl+K** anywhere in the window. The palette searches every command and every labelled setting across Basic, Routing, Tun, Preset and Integration settings.

- Type words to filter; all words must match.
- `>` searches commands only, `@` settings only. With `@` and no text you can browse all settings.
- `Enter` runs the command, or opens the setting's dialog with the field highlighted.
- Checkable commands show their on/off state, and rows show their shortcut.

If a dialog is already open, entries that need it closed say so instead of failing silently.

## Global hotkeys {#global-hotkeys}

Global hotkeys work while RebConnect is in the background. All start unbound; set them in `Settings` → `General` → `Integration Settings` → `Global Hotkeys`.

| Hotkey | Action |
| --- | --- |
| Trigger main window | Show or hide the window |
| Manage groups | Open the group manager |
| Open Routing Settings | Open DNS, WARP and IP lists |
| Proxy mode | Pop up the System Proxy / Tun Mode menu |
| Toggle system proxy | Switch System Proxy |
| Start/Stop Profile | Start or stop the selected profile |
| Toggle Tun mode | Switch Tun Mode |

A hotkey is a single chord and must include Ctrl, Alt or Meta, unless it is an F-key. Duplicates, against global or in-app shortcuts, are rejected. Support depends on the session: Windows, macOS, Linux X11 and KDE/Wayland work; other Wayland sessions may not, and the tab says so.

## In-app shortcuts {#in-app}

Defaults below; almost all can be rebound or cleared in Integration Settings → `Shortcuts`. Clearing a binding unbinds it.

### Program and profiles {#program-profiles}

| Shortcut | Action |
| --- | --- |
| Ctrl+N | New profile |
| Ctrl+V | Paste and import from clipboard |
| Ctrl+O | Import from file |
| Ctrl+Shift+Q | Scan QR code |
| Ctrl+H | Hide window |
| Enter | Start selected profile |
| Ctrl+S | Stop profile |
| Ctrl+D | Clone profile |
| Ctrl+R | Reset traffic |
| Ctrl+E | Export config |
| Ctrl+C | Copy share link |
| Ctrl+Alt+C | Copy deep link |
| Del | Delete selected profiles |
| Ctrl+A | Select all |
| Ctrl+F | Toggle table filter |
| Esc | Close search, filter or selection mode |

### Groups and tests {#groups-tests}

| Shortcut | Action |
| --- | --- |
| Ctrl+U | Update subscription |
| Ctrl+G | Go to group |
| Ctrl+Shift+G | URL test, whole group |
| Ctrl+Alt+P | Speed test, whole group |
| Ctrl+Shift+S | URL test, selected profiles |
| Ctrl+Shift+P | Speed test, selected profiles |
| F6 | Speed test current connection |
| Ctrl+. | Stop testing |
| Ctrl+Shift+C | Clear test results |
| Ctrl+Shift+D | Remove duplicates |
| Ctrl+Shift+R | Remove unavailable |
| Ctrl+Alt+I | Remove invalid |
| Ctrl+Shift+I | Resolve domains |

Settings dialogs, group actions, OTP Manager, Traffic Statistics, the web dashboard, route lookup, restart core, update rule-sets, Block ads and Toggle WARP have no default binding and can be given one.
