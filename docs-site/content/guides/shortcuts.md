+++
title = "Shortcuts and command palette"
description = "Ctrl+K command palette, global hotkeys, and every in-app shortcut with its default."
weight = 80
toc = true
+++

You do not need to memorise anything to use RebConnect well. One shortcut, **Ctrl+K**, finds every command and every setting by name. Everything else on this page is a speed-up for things you do often.

## Command palette {#palette}

Press **Ctrl+K** anywhere in the window. The palette searches every command and every labelled setting across Basic, Routing, Tun, Preset and Integration settings.

<figure class="shot">
  <img src="../../images/screens/palette.webp" alt="The command palette" loading="lazy">
  <figcaption>The command palette (Ctrl+K): type to find a command or a setting, Enter runs it.</figcaption>
</figure>

1. **Search settings**: type a command or setting name; `>` limits to commands, `@` to settings.
2. **Results**: each command with its shortcut; arrow keys move, Enter runs, Esc closes.
- Type words to filter; all words must match.
- `>` searches commands only, `@` settings only. With `@` and no text you can browse all settings.
- `Enter` runs the command, or opens the setting's dialog with the field highlighted.
- Checkable commands show their on/off state, and rows show their shortcut.

If a dialog is already open, entries that need it closed say so instead of failing silently.

### Palette walkthrough {#palette-walkthrough}

Say you want to turn on the kill switch but cannot remember where it lives:

1. Press **Ctrl+K**. The search box opens, ready for typing.
2. Type `kill`. Matching commands and settings narrow down as you type.
3. Use the arrow keys to highlight the entry you want.
4. Press `Enter`. If it is a command, it runs. If it is a setting, its dialog opens with the field highlighted, so you can change it immediately.
5. Press `Esc` instead if you only wanted to look.

Things worth trying in the palette:

| Type this | What happens |
| --- | --- |
| `language` | Finds the Language setting; Enter opens Basic Settings with it highlighted |
| `@` then nothing | Browses every setting, grouped — a good way to discover what exists |
| `@port` | Settings only, matching "port": listen port, DNS port, API ports |
| `>` then a word | Commands only, no settings in the results |
| `tun` | Everything Tun-related: mode toggle, Tun Settings fields |
| `backup` | Backup and restore entries without opening Basic Settings first |

<div class="example">

**Example:** a friend says "turn on Remember last profile". Instead of asking where, press **Ctrl+K**, type `remember`, press `Enter`, flip the switch. The palette is also the fastest answer to "where is X" for anything in [Settings](@/guides/settings.md#finder).

</div>

## Learn these five first {#learn-first}

If you learn only a handful, learn these. They cover the daily loop: add, test, connect, fix.

| Shortcut | Why it earns its place |
| --- | --- |
| Ctrl+K | Find any command or setting by name |
| Ctrl+V | Paste a config or subscription link and import it |
| Enter | Start the selected profile |
| Ctrl+Shift+G | URL-test the whole group to see what is alive |
| Ctrl+. | Stop a test that is taking too long |

Everything below is reference. Come back when a specific action starts feeling repetitive.

## Global hotkeys {#global-hotkeys}

Global hotkeys work while RebConnect is in the background — even when the window is hidden in the tray and another program has focus. All start unbound, so nothing is taken from your other programs until you choose it. Set them in `Settings` → `General` → `Integration Settings` → `Global Hotkeys`.

<figure class="shot">
  <img src="../../images/screens/integration-settings.webp" alt="Global hotkeys settings" loading="lazy">
  <figcaption>Integration Settings, Global Hotkeys: assign system-wide keys for the main window, proxy mode and Tun mode.</figcaption>
</figure>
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

### Set a global hotkey, step by step {#set-hotkey}

A good first hotkey is `Trigger main window`: one chord brings RebConnect forward from anywhere, the same chord hides it again.

1. Open `Settings` → `General` → `Integration Settings` and select the `Global Hotkeys` tab.
2. Find the `Trigger main window` row and click its binding field.
3. Press the chord you want, for example **Ctrl+Alt+R**. It must include Ctrl, Alt or Meta, unless it is an F-key.
4. If the chord is already used by another global or in-app shortcut, it is rejected — pick a different one rather than fighting over it.
5. Confirm the dialog to apply.
6. Switch to another program and press your chord. The RebConnect window should appear. Press it again to hide it.

<div class="verify">

**Check it worked:** with another program focused, your chord shows and hides the RebConnect window. If nothing happens on Linux, check the note on the tab: some Wayland sessions do not allow global hotkeys at all, and no binding will fix that.

</div>

<div class="mistakes">

**Common mistakes:**

- Picking a chord another program owns, like a screenshot or clipboard shortcut. The first program to grab it wins, and the loser looks broken.
- Expecting a plain letter or **Ctrl+R**-style chord without enough modifiers to be accepted everywhere. Use Ctrl+Alt or an F-key for global hotkeys; they collide far less.
- Setting `Toggle Tun mode` or `Start/Stop Profile` to something you might hit by accident. A tunnel toggling silently is confusing; choose chords you press on purpose.

</div>

## In-app shortcuts {#in-app}

These work while the RebConnect window has focus. Defaults below; almost all can be rebound or cleared in Integration Settings → `Shortcuts`. Clearing a binding unbinds it.

<figure class="shot">
  <img src="../../images/screens/shortcuts-page.webp" alt="Keyboard shortcuts settings" loading="lazy">
  <figcaption>Integration Settings, Shortcuts tab: every in-app action and its current keys.</figcaption>
</figure>

1. **Tabs**: **Global Hotkeys**, **Shortcuts**, **RebConnect API** and **Core APIs** in Integration Settings.
2. **Shortcut list**: every in-app action and its keys; click a row to rebind it.
### Everyday actions {#everyday}

| Shortcut | Action |
| --- | --- |
| Ctrl+K | Command palette |
| Ctrl+N | New profile |
| Ctrl+V | Paste and import from clipboard |
| Ctrl+O | Import from file |
| Ctrl+Shift+Q | Scan QR code |
| Enter | Start selected profile |
| Ctrl+S | Stop profile |
| Ctrl+H | Hide window |
| Ctrl+F | Toggle table filter |
| Esc | Close search, filter or selection mode |

### Working with profiles {#program-profiles}

| Shortcut | Action |
| --- | --- |
| Ctrl+D | Clone profile |
| Ctrl+R | Reset traffic |
| Ctrl+E | Export config |
| Ctrl+C | Copy share link |
| Ctrl+Alt+C | Copy deep link |
| Del | Delete selected profiles |
| Ctrl+A | Select all |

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

### Cleaning up {#cleanup}

| Shortcut | Action |
| --- | --- |
| Ctrl+Shift+D | Remove duplicates |
| Ctrl+Shift+R | Remove unavailable |
| Ctrl+Alt+I | Remove invalid |
| Ctrl+Shift+I | Resolve domains |

Settings dialogs, group actions, OTP Manager, Traffic Statistics, the web dashboard, route lookup, restart core, update rule-sets, Block ads and Toggle WARP have no default binding and can be given one.

### Rebind a shortcut {#rebind}

1. Open `Settings` → `General` → `Keyboard shortcuts`. This opens Integration Settings on the `Shortcuts` tab.
2. Find the action in the list. There are many; think of the action's name, not the keys.
3. Click its binding and press the new chord. To remove a binding entirely, clear it — the action stays available in menus and the palette.
4. Confirm the dialog, then try the new chord in the main window.

If a chord is rejected, it conflicts with an existing global or in-app shortcut. Either free the other binding first or choose a different chord. When in doubt, leave defaults alone: documentation, screenshots and other people's advice all assume them.
