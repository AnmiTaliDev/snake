# Snake

Classic snake game written in C with raylib.

## Features

- Three difficulty levels (grid size)
- Power-ups: gold apple, rotten apple, speed boost
- Dark and light theme
- High score persisted between sessions
- Cheats: wrap-around walls, no self-crash
- Arrow keys or WASD
- Localization via gettext (EN / RU)

## Building

### Dependencies

- [raylib](https://www.raylib.com/) ≥ 5.0
- meson ≥ 0.60
- ninja
- gettext (`msgfmt`)

Arch Linux:

```
sudo pacman -S raylib meson ninja gettext
```

Ubuntu / Debian:

```
sudo apt install libraylib-dev meson ninja-build gettext
```

macOS (Homebrew):

```
brew install raylib meson ninja gettext
```

### Build and run

```
meson setup build
ninja -C build
./build/snake
```

In debug builds, translations are compiled into `build/locale/` automatically — no install step needed.

### Install

```
meson setup --buildtype=release build
ninja -C build
sudo ninja -C build install
```

Default prefix is `/usr/local`. To change it:

```
meson setup --prefix=/usr --buildtype=release build
```

## Controls

| Key | Action |
|---|---|
| Arrows / WASD | Move |
| Escape | Pause |
| Enter | Confirm / Resume |
| M | Main menu |
| Q | Quit (from menu) |

## License

GNU General Public License v3.0. See `LICENSE`.
