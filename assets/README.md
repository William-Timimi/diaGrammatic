# assets/

Third-party and bundled visual assets for the app.

## lucide/ — Lucide icon library

- **Library:** [Lucide](https://lucide.dev) (`lucide-static`)
- **Version:** 1.20.0
- **License:** ISC (see `lucide/LICENSE`) — permissive; attribution preserved.
- **Not checked in:** `lucide/` is git-ignored and fetched on demand by
  `scripts/fetch_icons.cmake` (downloads `lucide-static@1.20.0` from the npm
  registry, extracts `icons/`, `tags.json`, `icon-nodes.json`, `LICENSE`, and
  `package.json`→`lucide-package.json`). It uses only CMake built-ins, so no
  extra tooling is needed. The build runs this automatically; the script touches
  `.lucide.stamp` at the repo root once the fetch succeeds. Run it manually with
  `cmake -P scripts/fetch_icons.cmake` (or `mingw32-make icons`; add
  `-DFORCE=ON` to re-download).
- **Contents:** `lucide/icons/*.svg` (1,985 stroke icons, 24×24, `viewBox="0 0 24 24"`,
  `stroke="currentColor"` so they inherit the widget palette), plus `tags.json`
  and `icon-nodes.json` for lookup/searching.

All icons share the same line-art style (2px stroke, round caps/joins).

All resource wiring is in `resources.qrc` (repo root). Stroke colour is applied
at load time by `SvgIconLoader` (substitutes `currentColor`).

### Icons used by the ToolBar (`:/icons/*.svg`)
| Tool   | SVG                                                |
|--------|----------------------------------------------------|
| Select | `lucide/icons/mouse-pointer-2.svg` (arrow pointer) |
| Pan    | `lucide/icons/grab.svg` (grabbing hand)            |
| Link   | `custom/link-nodes.svg` (line with two end nodes)  |

> Note: Lucide has no exact "two nodes joined by a single line" glyph, hence the
> custom `custom/link-nodes.svg`.

### Icons used by the Component palette (`:/icons/components/*.svg`)
Each is rendered tinted in that component's signature colour (see
`ComponentIconGenerator`).
| Component       | Lucide SVG                  |
|-----------------|-----------------------------|
| Class           | `table-properties.svg`      |
| Interface       | `plug.svg`                  |
| Actor           | `user.svg`                  |
| Use Case        | `target.svg`                |
| State           | `circle-dot.svg`            |
| Activity        | `activity.svg`              |
| Sequence Object | `rectangle-horizontal.svg`  |
| Component       | `puzzle.svg`                |
| Group           | `folder.svg`                |
