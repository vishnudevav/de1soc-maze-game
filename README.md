# Maze Game on the DE1-SoC (ARM Cortex-A9)

A maze game in embedded C running bare-metal on the **ARM Cortex-A9 (HPS)** of the Terasic **DE1-SoC**, drawn on an **LT24 240×320 LCD**.

> University of Leeds · ELEC5620M (Embedded Microprocessor System Design) · Mini-project, Group 27 · 2025

<!-- Add a photo or short GIF of the game running on the board here:
![Demo](docs/demo.gif) -->

## Features

- **Randomised mazes**: a new layout is generated every game (`srand(time(NULL))` + shuffle in `Maze.c`)
- **Two levels** with their own movement and collision rules
- **Push-button control**: `KEY3` up, `KEY2` down, `KEY1` left, `KEY0` right, with edge detection so one press moves one step
- **Collision detection** against the maze walls before every move
- **Timer** shown as MM:SS on the 7-segment displays `HEX3`–`HEX0`
- **Win sound** through the WM8731 audio codec
- **Restart** without reloading the program

## Code structure

| File | Role |
|---|---|
| `src/Main.c` | Start screen ("MAZE" title, text rendering), game loop, timer, level flow |
| `src/Maze.c` / `Maze.h` | Maze generation and drawing |
| `src/player.c` / `player.h` | Key input, player movement and collision checks |
| `src/audio.c` / `audio.h` | WM8731 audio set-up and win tone |

## Building

The code uses the University of Leeds **ELEC5620M driver library**, which is not included here because it is course material:
`DE1SoC_LT24`, `DE1SoC_SevenSeg`, `DE1SoC_WM8731`, `HPS_GPIO`, `HPS_I2C`, `FPGA_PIO`, `BasicFont`, `Util`.

1. Create a bare-metal Cortex-A9 project in Arm Development Studio and add the driver library to the include path.
2. Add the files from `src/`.
3. Build, load onto the DE1-SoC, and run with the LT24 connected.

## Future improvements

- One shared generator and movement function for all levels instead of per-level code
- More levels with level selection
- Best-time tracking saved to non-volatile memory

## Team

Group project by **Ganashree Kalyana Umesh, Jenisha Sharon Dsouza, Shaun Prajwal Goveas, Suma Belakavadi Lokesh and Vishnudeva Govindarajan**.

Originally developed in the course repository for ELEC5620M at the University of Leeds and republished here as a portfolio copy.
