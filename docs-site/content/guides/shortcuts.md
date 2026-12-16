+++
title = "Shortcuts and command palette"
description = "Ctrl+K command palette, global hotkeys, and every in-app shortcut with its default."
weight = 80
toc = true
+++

You can use RebConnect well without memorising a single key. One shortcut, **Ctrl+K**, finds every command and every setting by name; learn that one and you can reach anything. The rest of this page is for speed: the handful of shortcuts worth learning first, hotkeys that work while RebConnect sits in the background, and a complete reference of the defaults.

## Command palette {#palette}

Goal: run a command or open a setting without knowing where it lives. Press **Ctrl+K** anywhere in the window and start typing. The palette searches every command and every labelled setting across the Basic, Routing, Tun, Preset and Integration settings, narrowing the list as you type.

<figure class="shot">
  <img src="../../images/screens/palette.webp" alt="The command palette" loading="lazy">
  <figcaption>The command palette (Ctrl+K): type to find a command or a setting, Enter runs it.</figcaption>
</figure>

1. **Search settings**: type a command or setting name; `>` limits to commands, `@` to settings.
2. **Results**: each command with its shortcut; arrow keys move, Enter runs, Esc closes.
- Type words to filter the list; every word you type must match, so adding a word only ever narrows the results.
- Begin with `>` to search commands only, or `@` to search settings only. Typing `@` with nothing after it lets you browse all settings, which is a good way to discover what exists.
- Press `Enter` to run the highlighted command, or to open the highlighted setting's dialog with its field already highlighted, ready to change.
- Commands that toggle something show their current on/off state in the list, and rows display their keyboard shortcut when they have one.

If a dialog is already open and an entry needs it closed first, the palette says so instead of failing silently — close the dialog and try again.

### Palette walkthrough {#palette-walkthrough}

Suppose you want the kill switch on, but you cannot remember which section holds it. You do not need to remember:

1. Press **Ctrl+K**. A search box opens, already focused and ready for typing.
2. Type `kill`. The list narrows to matching commands and settings with each keystroke.
3. Move through the results with the arrow keys until the entry you want is highlighted.
4. Press `Enter`. A command runs immediately; a setting opens its dialog with the field highlighted, so you can change it on the spot.
5. If you only wanted to look, press `Esc` instead and nothing changes.

A few searches worth trying, to get a feel for what the palette can do:

| Type this | What happens |
| --- | --- |
| `language` | Finds the Language setting; Enter opens Basic Settings with it highlighted |
| `@` then nothing | Browses every setting, grouped — a good way to discover what exists |
| `@port` | Settings only, matching "port": listen port, DNS port, API ports |
| `>` then a word | Commands only, no settings in the results |
| `tun` | Everything Tun-related: mode toggle, Tun Settings fields |
| `backup` | Backup and restore entries without opening Basic Settings first |

<div class="example">

**Example:** a friend tells you to "turn on Remember last profile". Instead of asking where that lives, press **Ctrl+K**, type `remember`, press `Enter`, and flip the switch in the dialog that opens. The palette is also the fastest answer to "where is X?" for anything listed in [Settings](@/guides/settings.md#finder).

</div>

## Learn these five first {#learn-first}

If you learn only a handful of shortcuts, make it these five. Together they cover the daily loop: bring something in, check what is alive, connect, and stop a test that is dragging.

| Shortcut | Why it earns its place |
| --- | --- |
| Ctrl+K | Find any command or setting by name |
| Ctrl+V | Paste a config or subscription link and import it |
| Enter | Start the selected profile |
| Ctrl+Shift+G | URL-test the whole group to see what is alive |
| Ctrl+. | Stop a test that is taking too long |

Everything below this section is reference material. Come back to it when a particular action starts feeling repetitive, rather than trying to absorb it all now.

## Global hotkeys {#global-hotkeys}

Global hotkeys work while RebConnect is in the background — even with its window hidden in the tray and another program focused. That power is opt-in: every hotkey starts unbound, so nothing is taken away from your other programs until you assign a chord yourself. Assign them in `Settings` → `General` → `Integration Settings` → `Global Hotkeys`.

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

Each hotkey is a single chord, and it must include Ctrl, Alt or Meta — unless it is an F-key, which may stand alone. A chord already used by another global or in-app shortcut is rejected rather than silently stolen. Whether global hotkeys work at all depends on your session: Windows, macOS, Linux X11 and KDE/Wayland support them, while other Wayland sessions may not, and the tab tells you when that is the case.

### Set a global hotkey, step by step {#set-hotkey}

Goal: one chord that summons RebConnect from anywhere and hides it again. `Trigger main window` is the best first hotkey to set.

1. Open `Settings` → `General` → `Integration Settings` and select the `Global Hotkeys` tab. You see the list of actions, each with an empty binding field.
2. Find the `Trigger main window` row and click its binding field.
3. Press the chord you want, for example **Ctrl+Alt+R**. It must include Ctrl, Alt or Meta, unless you choose an F-key.
4. If the chord is already taken by another global or in-app shortcut, RebConnect rejects it. Pick a different chord instead of fighting over the same keys.
5. Confirm the dialog to apply the binding.
6. Switch to another program and press your chord: the RebConnect window should come forward. Press the same chord again to hide it.

<div class="verify">

**Check it worked:** with a different program focused, your chord shows the RebConnect window, and pressing it again hides it. If nothing happens on Linux, read the note on the `Global Hotkeys` tab: some Wayland sessions do not permit global hotkeys at all, and no binding can fix that.

</div>

<div class="mistakes">

**Common mistakes:**

- Choosing a chord another program already owns, such as a screenshot or clipboard shortcut. Whichever program grabs it first wins, and the other looks broken.
- Expecting a plain letter, or a light chord in the style of **Ctrl+R**, to be accepted everywhere. For global hotkeys, prefer Ctrl+Alt combinations or an F-key; they collide far less with everyday typing and application shortcuts.
- Binding `Toggle Tun mode` or `Start/Stop Profile` to keys you might hit by accident. A tunnel toggling silently is genuinely confusing, so choose chords you only ever press on purpose.

</div>

## In-app shortcuts {#in-app}

These shortcuts work while the RebConnect window has focus. The tables below give the defaults; almost all of them can be rebound or cleared in Integration Settings → `Shortcuts`, and clearing a binding simply unbinds that action.

<figure class="shot">
  <img src="../../images/screens/shortcuts-page.webp" alt="Keyboard shortcuts settings" loading="lazy">
  <figcaption>Integration Settings, Shortcuts tab: every in-app action and its current keys.</figcaption>
</figure>

1. **Tabs**: **Global Hotkeys**, **Shortcuts**, **RebConnect API** and **Core APIs** in Integration Settings.
2. **Shortcut list**: every in-app action and its keys; click a row to rebind it.
### Everyday actions {#everyday}

The keys for the actions you perform constantly: importing, starting, stopping and tidying the window.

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

Once profiles exist, these act on the ones you have selected — cloning, copying links out, resetting counters, deleting.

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

Updating subscriptions and measuring what works, from a single profile up to a whole group.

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

Housekeeping for lists that have grown stale: duplicates, dead entries, invalid profiles and unresolved domains.

| Shortcut | Action |
| --- | --- |
| Ctrl+Shift+D | Remove duplicates |
| Ctrl+Shift+R | Remove unavailable |
| Ctrl+Alt+I | Remove invalid |
| Ctrl+Shift+I | Resolve domains |

Some actions ship with no default binding at all: the settings dialogs, group actions, OTP Manager, Traffic Statistics, the web dashboard, route lookup, restart core, update rule-sets, Block ads and Toggle WARP. Any of them can be given a shortcut if you use it often.

### Rebind a shortcut {#rebind}

Goal: move an action to keys that suit your hands, or remove its binding entirely.

1. Open `Settings` → `General` → `Keyboard shortcuts`. Integration Settings opens on the `Shortcuts` tab, listing every in-app action with its current keys.
2. Find the action by name. The list is long, so think of what the action is called rather than the keys it currently uses.
3. Click its binding and press the new chord. To remove a binding entirely, clear it instead — the action itself stays available in the menus and in the command palette.
4. Confirm the dialog, then return to the main window and try the new chord to make sure it does what you expect.

If RebConnect rejects a chord, it conflicts with an existing global or in-app shortcut: either free the other binding first, or choose different keys. When in doubt, leave the defaults alone — this documentation, the screenshots and other people's advice all assume them, and **Ctrl+K** reaches everything anyway.
