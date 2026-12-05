
# DrawingCanvas
Drawing canvas implemented in C using raylib.
This project is part of the upcoming Neural Network project.
## Demo

<p align="center">
  <img src="assets/demos/drawing.gif" width="600" alt="DrawingCanvas demonstration">
</p>

Clicking the **Done** button exports the drawing as `img.png` in the program's current working directory.
## Usage

1. Launch the application.
2. Draw on the canvas using the left mouse button.
3. Click **Clear** to reset the canvas.
4. Click **Done** to export your drawing as `img.png`.


## Installation

### Dependencies

This project requires:

- **C compiler:** GCC
- **Raylib:** Graphics and window management library
- **pkg-config:** To automatically retrieve Raylib's compilation and linking flags (Linux only)


### 1. Clone the Repository

```bash
git clone https://github.com/PLEASENTIA/DrawingCanvas.git
cd DrawingCanvas
```

### 2. Linux

#### Install Dependencies

Install GCC, pkg-config, and Raylib using your distribution's package manager.

**Arch Linux:**

```bash
sudo pacman -S --needed gcc pkgconf raylib
```

**Fedora:**

```bash
sudo dnf install gcc pkgconf-pkg-config raylib-devel
```

**Debian / Ubuntu:**

Install the Raylib development package if it is available in your distribution's repositories:

```bash
sudo apt update
sudo apt install gcc pkg-config libraylib-dev
```

If your distribution does not provide a Raylib development package, refer to the [official Raylib Linux installation guide](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux).

#### Build

```bash
gcc main.c -o DrawingCanvas $(pkg-config --cflags --libs raylib)
```

#### Run

```bash
./DrawingCanvas
```

### 3. Windows

#### Install Dependencies

1. Download and extract [W64Devkit](https://github.com/skeeto/w64devkit/releases). It provides GCC and the MinGW-w64 toolchain.
2. Download the precompiled **Windows MinGW-w64** version of Raylib from the [official Raylib releases](https://github.com/raysan5/raylib/releases).
3. Extract Raylib somewhere accessible, for example:

```text
C:\raylib\
├── include\
│   └── raylib.h
└── lib\
    └── libraylib.a
```

Make sure the Raylib package matches your compiler architecture (64-bit MinGW-w64).

#### Build

Open the W64Devkit terminal, navigate to the cloned repository, and run:

```bash
gcc main.c -o DrawingCanvas.exe -I"C:/raylib/include" -L"C:/raylib/lib" -lraylib -lopengl32 -lgdi32 -lwinmm
```

Adjust the include and library paths if you extracted Raylib somewhere else.

#### Run

```bash
./DrawingCanvas.exe
```

For additional installation and configuration information, refer to the [official Raylib Windows installation guide](https://github.com/raysan5/raylib/wiki/Working-on-Windows).
