# Solitaire (Harpan)

A Klondike Solitaire game built with C++20 and Qt 6 Widgets.

## Requirements

An installed C++20 compiler, CMake, Ninja, and Qt 6 development components
Widgets, Test, Core, Gui, and LinguistTools. No network access is required when
these build dependencies are already installed. Qt 6 runtime libraries are
needed to run the application; the installed executable is not a bundled,
standalone Qt distribution.

## Build and test

Run from the project root:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

CTest runs three suites: `test_engine`, `test_gui`, and `test_pip_count`.
GUI tests use Qt's offscreen platform; they are not tests on a physical desktop
compositor.

## Run

```sh
./build/Solitaire
```

## Install (project-local example)

This example installs under the project, without requiring a system prefix or
administrator privileges:

```sh
cmake --install build --prefix "$PWD/.local-work/install-user"
"$PWD/.local-work/install-user/bin/Solitaire"
```

The install includes `bin/Solitaire`, the compiled Swedish translation, a
desktop entry under `share/applications`, and icons under
`share/icons/hicolor/<size>/apps/`. The desktop entry launches `Solitaire` by
name, so its executable must be discoverable through `PATH` when using a
launcher. Icon lookup is through the desktop environment's icon theme and
XDG data directories (such as `XDG_DATA_DIRS`), not through `PATH`. Desktop
launcher and icon-theme discovery depend on the user's environment and are not
certified on every desktop.

## Rules

**Goal:** Move all 52 cards to the four foundation piles, building each suit
from Ace through King.

**Tableau:** Build downward in alternating colors. Only Kings may be placed on
empty columns.

**Stock and waste:** Choose draw-1 or draw-3 for a game. Each click draws up to
that many cards from the stock, one at a time, onto the waste. When stock is
empty, clicking recycles the waste (all cards go face-down back to stock)
**and immediately draws** up to drawCount cards from the fresh stock in the
same action. The first card drawn after recycle is the former waste bottom
(card that was deepest in the waste pile). This counts as one move and costs
-20 points. The waste fan draws the current draw packet as a fan of at most
three visible cards (16 px offset per card). The packet count is metadata: it
decrements with each waste move (including waste→foundation), never exceeds
the cards remaining in the waste, and resets to 0 on newGame.

**Foundation:** Build upward by suit from Ace through King. Foundations are
positioned at fixed X coordinates (228, 300, 372, 444) so they never overlap.
A foundation's top card may be moved back to the tableau when legal.

**Sequences:** Drag a face-up tableau card to move it together with the
face-up cards above it.

**Undo:** Use Ctrl+Z or File > Undo. Undo restores the previous board, score,
and move count, as well as the waste packet metadata. Undo is disabled after
a win; start a new game to continue.

## Scoring

| Action | Points |
|---|---:|
| Draw from stock | 0 |
| Recycle a non-empty waste into an empty stock | -20 per recycle action |
| Waste to tableau | +5 |
| Tableau to tableau | 0 |
| One card to a foundation | +10 |
| Foundation to tableau | -15 |
| Reveal a face-down card | +5 |
| Undo | Restores the previous score and move count |

## Controls and display

| Action | Control |
|---|---|
| Draw | Click the stock, or press Space |
| Move cards | Drag a face-up card or sequence |
| Auto-move a card to a foundation | Double-click the card (waste top or tableau top) |
| Undo | Ctrl+Z (disabled after win) |
| Stop win animation | Click canvas or press Esc |
| New draw-1 game | Ctrl+N |
| New draw-3 game | Ctrl+Shift+N |
| Zoom | Ctrl+mouse wheel or View > Scale menu |
| Card-back style | Card Back menu (exclusive toggle, 4 themes) |
| Language | Language > English/Svenska |
| Statistics | Game > Statistics |

Zoom uses the five supported scales: 1×, 1.5×, 2×, 2.5×, and 3×. The selected
scale is saved in application settings. Larger boards can be scrolled; the board
height dynamically shrinks back to the 420-pixel base when a new game is dealt.
Rendering uses nearest-neighbor scaling.

## Language and statistics

The Language menu switches between English and Swedish; the system locale is
used as the initial language when available. The language choice is saved.
Statistics track games started, wins, best time, and best score in persistent
application settings. A new deal counts as a game started; a win is credited
once when the game is won.

## Architecture and art

- **Engine:** Game rules, moves, undo, scoring, and statistics are in
  `src/engine/`. The engine is independent of the GUI but uses Qt Core value
  types; it is not a standard-library-only C++ component.
- **GUI:** Qt 6 Widgets rendering and interaction are in `src/gui/`. Full
  English/Swedish localization via Qt Linguist (`lupdate`/`lrelease`).
- **Tests:** QtTest suites are in `tests/` — `test_engine`, `test_gui`
  (offscreen platform), and `test_pip_count`. An optional `ENABLE_SANITIZER`
  CMake option builds with AddressSanitizer + UndefinedBehaviorSanitizer.
- **Artwork:** The original pixel deck (52 card faces at 64×88 with 7×7 suit
  pip motifs, and 4 card-back themes) is generated deterministically by the
  Python deck-master generator `assets/deck-v2/generate.py` (Pillow only; no
  fonts or external assets), which also emits the SVG masters and the 13×5
  atlas; project-local C++ tools (`tools/atlas_gen.cpp`, `tools/icon_gen.cpp`)
  support atlas and application-icon generation. This description is not a
  legal originality or licensing certification.
- **Win animation:** Bouncing card sprites on game completion (bounded 300
  frames, gravity, floor bounce, x-clamp). Non-modal, stops on click/Esc/new
  game.

## Known limitations and verification scope

- Draw-1 or draw-3 is chosen per game, not per round.
- Win animation runs non-modally on game completion (cards bounce);
  the animation can be stopped by any click, Escape, or new game.
  It finishes with a hard stop, no fade-out.
- Functional delivery was verified on Linux with Qt 6.12, including offscreen
  tests and installed/build application checks; this does not certify other
  Qt/platform combinations.
- Physical KDE, Wayland, and X11 desktop behavior, desktop launcher/icon-theme
  discovery, and fractional operating-system DPI behavior have not been
  verified. The offscreen screenshots do not establish compositor behavior.
- No Microsoft Solitaire pixel-perfect equivalence or legal art-provenance
  determination is claimed.

**Current status: PASS** for the assigned functional acceptance tested on
Linux with Qt 6.12 in the Qt offscreen environment. The independent
verification report, delivery instructions, and launch wrapper used for that
acceptance are retained in a local evidence directory that is intentionally
not published in this repository (the directory is excluded via `.gitignore`);
no public report URL is claimed, and this README makes no certification
beyond the tested scope stated above.

Clone users can reproduce the documented build, test, and run experience with
the standard commands from the sections above:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/Solitaire
```

Native KDE/X11/Wayland compositor behavior and other desktop/platform limits
remain unverified; offscreen testing does not establish native GUI behavior.
