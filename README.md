# FlappyBall

A 2D game built with **C++** and the **Raylib** library.

## 🛠️ Built With
- **Language:** C++
- **Graphics Library:** [Raylib](https://www.raylib.com/)
- **OS:** Fedora Linux
- **Editor:** Neovim (LazyVim)

## 📦 Installation & Setup

### 1. Prerequisites
You need a **C++ compiler (g++)** and **Raylib** development files.

| **Fedora** | `sudo dnf install raylib-devel gcc-c++` |
| **Ubuntu/Debian** | `sudo apt install libraylib-dev g++` |
| **Arch Linux** | `sudo pacman -S raylib gcc` |

### 2. Compilation
Clone the repository and compile using the following command from the root directory:
```bash
g++ src/main.cpp -o flappyball -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
