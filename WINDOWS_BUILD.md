# Cat Clicker - Windows Compilation Guide

## Option 1: Using MinGW with pre-compiled SDL2

### Step 1: Download SDL2
1. Go to https://www.libsdl.org/download-2.0.php
2. Download "SDL2-devel-2.x.x-mingw.tar.gz" (MinGW version)
3. Extract to a known location, e.g., `C:\SDL2`

### Step 2: Compile
Open Command Prompt or PowerShell in the game directory and run:

```cmd
gcc -Wall -Wextra -O2 cat_clicker.c -o cat_clicker.exe -LC:\SDL2\lib -IC:\SDL2\include -lSDL2 -lSDL2main
```

Replace `C:\SDL2` with your actual SDL2 installation path.

### Step 3: Copy SDL2 DLL
Copy `C:\SDL2\bin\SDL2.dll` to the same directory as `cat_clicker.exe`

### Step 4: Run
```cmd
cat_clicker.exe
```

---

## Option 2: Using MSVC (Visual Studio)

### Step 1: Download SDL2 MSVC libraries
1. Download "SDL2-devel-2.x.x-VC.zip" from SDL2 website
2. Extract to a location, e.g., `C:\SDL2-VC`

### Step 2: Create Visual Studio Project
1. Create a new empty C console project
2. Add cat_clicker.c to the project
3. Go to Project Properties → VC++ Directories
4. Add Include path: `C:\SDL2-VC\include`
5. Add Library path: `C:\SDL2-VC\lib\x64` (for 64-bit) or `x86`
6. Go to Linker → Input → Additional Dependencies
7. Add: `SDL2.lib SDL2main.lib`
8. Build and run

### Step 3: Copy DLL
Copy `C:\SDL2-VC\lib\x64\SDL2.dll` to your output directory

---

## Option 3: Using Chocolatey (Package Manager)

If you have Chocolatey installed:

```powershell
choco install sdl2
```

Then compile with:
```cmd
gcc cat_clicker.c -o cat_clicker.exe -lSDL2 -lSDL2main
```

---

## Option 4: Using MSYS2 (Recommended for MinGW)

### Step 1: Install MSYS2
Download from https://www.msys2.org/

### Step 2: Install SDL2
Open MSYS2 terminal and run:
```bash
pacman -S mingw-w64-x86_64-SDL2
```

### Step 3: Compile
```bash
gcc cat_clicker.c -o cat_clicker.exe `pkg-config --cflags --libs SDL2`
```

### Step 4: Run
```bash
./cat_clicker.exe
```

---

## Option 5: WSL (Windows Subsystem for Linux)

If you prefer Linux environment on Windows:

### Step 1: Open WSL2 terminal

### Step 2: Install SDL2
```bash
sudo apt-get update
sudo apt-get install libsdl2-dev
```

### Step 3: Compile
```bash
gcc -Wall -Wextra -O2 cat_clicker.c -o cat_clicker `sdl2-config --cflags --libs`
```

### Step 4: Run (with X11 display)
```bash
./cat_clicker
```

---

## Quick Start Script

Create `build.bat`:
```batch
@echo off
REM Windows batch script to compile Cat Clicker
REM Edit SDL2_PATH to match your installation

set SDL2_PATH=C:\SDL2
set CC=gcc
set CFLAGS=-Wall -Wextra -O2
set LDFLAGS=-lSDL2 -lSDL2main

echo Compiling Cat Clicker...
%CC% %CFLAGS% cat_clicker.c -o cat_clicker.exe -L%SDL2_PATH%\lib -I%SDL2_PATH%\include %LDFLAGS%

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Running game...
    cat_clicker.exe
) else (
    echo Build failed! Check SDL2_PATH and compiler installation.
)

pause
```

Run by double-clicking `build.bat` or executing `build.bat` in Command Prompt.

---

## Troubleshooting

### Error: Cannot find SDL2
- Verify SDL2 installation path is correct
- Check that `-I` (include) path points to the headers
- Check that `-L` (lib) path points to the libraries

### Error: SDL2.dll not found
- Copy SDL2.dll to the same directory as cat_clicker.exe
- Or add SDL2 bin directory to your Windows PATH

### Error: undefined reference to SDL functions
- Make sure `-lSDL2` and `-lSDL2main` are in link flags
- Check library path with `-L`

### Black window appears but nothing displays
- SDL might be initializing but not rendering
- Check console output for error messages

### Building from Visual Studio Code
1. Install C/C++ extension by Microsoft
2. Create `.vscode/tasks.json`:
```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "build",
            "type": "shell",
            "command": "gcc",
            "args": [
                "-Wall", "-Wextra", "-O2",
                "cat_clicker.c",
                "-o", "cat_clicker.exe",
                "-LC:\\SDL2\\lib",
                "-IC:\\SDL2\\include",
                "-lSDL2", "-lSDL2main"
            ],
            "problemMatcher": ["$gcc"]
        }
    ]
}
```

Then press Ctrl+Shift+B to build.

---

## Recommended Setup for Windows Developers

1. **Use MSYS2** - Most straightforward for MinGW
   - Package manager automatically handles dependencies
   - Unix-like environment on Windows
   - Easy to use

2. **Alternative: Use WSL2**
   - Full Linux development environment
   - No Windows-specific path issues
   - Better compilation experience

3. **Or: Visual Studio + MSVC**
   - Professional IDE
   - Good debugging support
   - Requires downloaded SDKs

---

Have fun developing with SDL2 on Windows! 🎮
