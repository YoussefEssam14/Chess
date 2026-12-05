# Chess Master (C & SDL2)

A two-player Chess game implemented in C with both an **SDL2 graphical interface** and a **console interface**, supporting full FIDE chess rules.

## Summary

- **Full Chess Rules:** Legal move validation, check, checkmate, stalemate, castling, en passant, pawn promotion, fifty-move rule, insufficient material, and threefold repetition (Zobrist hashing).
- **GUI Mode (`ChessGUI`):** Drag-and-drop piece movement, valid-move and check highlights, sound effects & background music, move history panel, captured pieces & material count, 37 board/piece themes, and 8 save/load slots (`cfg/`).
- **Console Mode (`ChessConsole`):** Text-based board display, algebraic move input (`e2e4`), undo/redo, and save/load support.

**Developed by:** Youssef Essam ElDeen & Abdelwahhab Khaled (Computer Programming I Final Project, supervised by Prof. Dr. Marwan Torki & Eng. Karim Alaa).

## Demo

[Watch Gameplay Demo](demo/demo.mp4)

## Project Structure

```text
Chess-Master-CSED28-/
├── src/
│   ├── Common/     # Core chess logic, Zobrist hashing, undo/redo stacks, save/load
│   ├── Gui/        # SDL2 graphical interface
│   └── Console/    # Terminal interface
├── include/        # Header files
├── assets/         # Piece themes, UI textures, fonts, sound effects
├── cfg/            # Binary save slots (slot_1.bin - slot_8.bin)
├── demo/           # Gameplay demo video
├── makefile        # Cross-platform build configuration
└── README.md
```

## Build & Run

### Linux (Ubuntu/Debian)

1. **Install dependencies:**
   ```bash
   sudo apt update
   sudo apt install build-essential pkg-config libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
   ```

2. **Build and run:**
   ```bash
   make            # Builds both ChessGUI and ChessConsole
   make run-GUI    # Build and run the GUI version
   make run-Console # Build and run the Console version
   make clean      # Remove build artifacts
   ```

### Windows (MinGW)

1. **Requirements:** `gcc` (MinGW-w64) and `make`.
2. **SDL2 dependencies:** Place `SDL2-2.24.0`, `SDL2_image-2.7.1`, `SDL2_ttf-2.24.0`, and `SDL2_mixer-2.8.1` inside a `thirdparty/` folder in the project root, and copy `SDL2.dll`, `SDL2_image.dll`, `SDL2_ttf.dll`, and `SDL2_mixer.dll` into the root directory next to the `.exe`.
3. **Build and run:**
   ```bash
   make            # Builds ChessGUI.exe and ChessConsole.exe
   make run-GUI    # Build and run ChessGUI.exe
   make run-Console # Build and run ChessConsole.exe
   make clean      # Remove build artifacts
   ```
