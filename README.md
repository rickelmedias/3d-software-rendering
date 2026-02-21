# 3D Software Rendering Study

This project is a software-based 3D renderer developed in C. It is based on the educational series by [Tsoding Daily](https://youtu.be/maSIQg8IFRI?si=ARFGUcH0A-1RAC9P), exploring low-level graphics.

## Project Philosophy: Why Submodules?

This project utilizes the `nob.h` build system. To keep this repository organized and following learning by _Tsoding_ video, I have opted to use **Git Submodules** for external dependencies.

By using submodules, this repository contains only my study source code. It points to specific commits of external libraries rather than hosting a copy of their source code. This ensures:

1. **Clean Commit History**: No third-party code cluttering the diffs.
2. **Easy Updates**: The ability to stay synchronized with the upstream `nob.h` repository easily.
3. **Respect for Authorship**: Keeping the dependency in its original context.

## Prerequisites

To build and run this project on a Linux system (like Ubuntu), you will need:

* `cc` (GCC or Clang)
* `libX11` development files
* `git`

On Ubuntu/Debian, you can install dependencies with:

```bash
sudo apt install libx11-dev
```

## Setup and Installation

Since this project uses submodules, you must initialize them after cloning.

### 1. Clone the repository

```bash
git clone --recursive <your-repo-url>
```

*If you already cloned without `--recursive`, run:*

```bash
git submodule update --init --recursive
```

### 2. Build the "Nob" tool

The project uses the `nob.c` bootstrapping system. First, compile the build tool itself:

```bash
cc -o nob nob.c
```

### 3. Run the Build and Execute

The `nob` binary to compile the game engine and the main application.

This will generate the `main` executable. You can then run it:

```bash
./nob && ./main
```

## Project Structure

```
.
├── lib/
│   └── nob/                # Git Submodule: Official nob.h repository
│       └── nob.h           # Build system library (Single Header)
├── main.c                  # Entry point: X11 window management and pixel display
├── game.c                  # Engine logic: Video/audio buffers and FPS calculations
├── game.h                  # Definitions: Game structure and function prototypes
├── nob.c                   # Build script: Compilation flags and linking (-lX11)
├── .gitignore              # Git rules: Ignores generated binaries (main, nob, nob.old)
└── .gitmodules             # Git config: Reference for the lib/nob submodule
```

## Credits

This study is heavily inspired by and follows the implementation techniques shared by Alexey Kutepov (tsoding) in his "3D Software Renderer" series.

---

### Pro-tip for Developers

If you modify `nob.c`, the system will automatically detect the changes and rebuild itself next time you run `./nob`, thanks to the `NOB_GO_REBUILD_URSELF` technology.