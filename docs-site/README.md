# RebConnect documentation

Source of the RebConnect documentation site, in English and Persian (فارسی).
Built with [Hwaro](https://github.com/hahwul/hwaro); the theme comes from the
RebConnect documentation (GPL-3.0, see `LICENSE`).

| Path | What it holds |
| --- | --- |
| `content/<section>/<page>.md` | English pages; `<page>.fa.md` is the Persian translation |
| `data/sidebar_<lang>.yml` | The sidebar of each language |
| `i18n/<lang>.toml` | Interface strings used by the templates |
| `templates/`, `static/` | Theme |
| `scripts/check_docs.py` | Consistency checks (`python scripts/check_docs.py`, needs PyYAML) |

Build locally with `hwaro build` from this folder, or preview with `hwaro serve`. The published copy lives on the `gh-pages` branch.

Published at <https://rebeccapanel.github.io/RebConnect/>.
