# C++ Circle and Ellipse Fitting Assignment

## Overview

This project implements interactive circle drawing, best-fit circle calculation, and best-fit ellipse fitting using C++, OpenGL, and GLUT.

## Features

### Problem 1: Interactive Circle Drawing
- Displays a 20 × 20 grid of points.
- Allows the user to draw a circle by clicking and dragging.
- Highlights grid points near the circle's circumference.
- Displays the original circle in blue.
- Displays inner and outer circles in red.
- Supports drawing a new circle by resetting the previous selection.

### Problem 2: Best-Fit Circle
- Allows users to select and deselect grid points.
- Calculates a best-fit circle using a least-squares approach.
- Uses Gaussian elimination with partial pivoting.
- Handles insufficient and degenerate point selections.

### Extra Credit: Best-Fit Ellipse
- Calculates a best-fit ellipse from selected grid points.
- Supports rotated ellipses.
- Uses normalized coordinates and least-squares fitting.
- Displays the ellipse in green.
- Validates the fitted ellipse parameters.

## Technologies Used

- C++
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Visual Studio

## Controls

| Key / Action | Function |
|---|---|
| `1` | Switch to Problem 1 |
| `2` | Switch to Problem 2 |
| Left mouse click and drag | Draw a circle in Problem 1 |
| Left mouse click | Select or deselect a grid point in Problem 2 |
| `G` | Calculate the best-fit circle |
| `E` | Calculate the best-fit ellipse |
| `C` | Clear selected points and fitted shapes |
| `ESC` | Exit the application |

## How to Build and Run

1. Clone or download this repository.
2. Open `Assignment.sln` in Visual Studio.
3. Ensure the project is configured for the Win32 platform.
4. Build the solution.
5. Ensure `glut32.dll` is available in the executable's output directory.
6. Run the application.

## Project Structure

- `main.cpp` – Application entry point.
- `Canvas.h` / `Canvas.cpp` – Canvas and OpenGL framework.
- `MyCanvas.h` / `MyCanvas.cpp` – Grid, circle, ellipse, and interaction logic.
- `glut.h` – GLUT header.
- `glut32.lib` – GLUT library.
- `glut32.dll` – GLUT runtime library.
- `Assignment.sln` – Visual Studio solution.
- `Assignment.vcxproj` – Visual Studio project configuration.

## Author

Sudhakar Bollam