# cub3D

<p>
  <img src="https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/graphics-MiniLibX-4c1?style=flat-square" alt="MiniLibX">
</p>

*This project has been created as part of the 42 curriculum by lmouta-g, agoram.*

---

## Description

`cub3D` is a small first-person 3D maze renderer written in C with the
miniLibX, inspired by Wolfenstein 3D. The 3D view is built with **ray-casting**:
for every column of the window a ray is cast through a 2D grid map, the
distance to the first wall gives the height of the wall slice, and the slice is
drawn with the texture of the wall face that was hit.

It supports:

- A `.cub` scene file describing four wall textures (`NO`, `SO`, `WE`, `EA`),
  the floor (`F`) and ceiling (`C`) colors and the map.
- A different texture for each wall orientation (north, south, east, west).
- Smooth movement with `W` `A` `S` `D`, looking around with the `←` `→` arrows.
- Movement speed independent from the frame rate (`gettimeofday`).
- Clean exit with `ESC` or the red cross of the window.
- In the bonus version, wall collisions keep the player inside walkable cells.
- A strict parser: any misconfiguration prints `Error` followed by an explicit
  message and the program exits cleanly.

## Instructions

On Linux, install Make, a C compiler and the X11 and Xext development headers and libraries. Running the renderer requires an X11 display.

```sh
make        # build libft, the miniLibX and ./cub3D
make clean  # remove object files
make fclean # remove objects, libraries and both binaries
make re     # rebuild from scratch
make bonus  # build ./cub3D_bonus with wall collisions
```

```sh
./cub3D assets/maps/subject.cub
./cub3D_bonus assets/maps/subject.cub  # after make bonus
```

| Key       | Action              |
| --------- | ------------------- |
| `W` / `S` | move forward / back |
| `A` / `D` | strafe left / right |
| `←` / `→` | look left / right   |
| `ESC`     | quit                |

### Scene file format

```
NO ./assets/textures/north.xpm
SO ./assets/textures/south.xpm
WE ./assets/textures/west.xpm
EA ./assets/textures/east.xpm

F 220,100,0
C 225,30,0

111111
100101
101001
1100N1
111111
```

## Project structure

- `inc/`: the project header (structs, macros, prototypes).
- `libs/`: the libft (helpers and the arena allocator) and the miniLibX.
- `src/parser/`: reads the scene file, parses elements and validates the map.
- `src/init/`: connects to X, loads textures, places the player.
- `src/render/`: ray-casting (DDA) and textured column drawing.
- `src/events/`: hooks, keys and player movement.
- `src/utils/`: errors, cleanup and small helpers.

## Resources

- Lode Vandevenne, *Raycasting* tutorial:
  https://lodev.org/cgtutor/raycasting.html
- **libft**: the project relies on my own libft, available here:
  https://github.com/dop42/libft

## Use of AI

AI was used during the project for the following tasks:

- Helping write test scene files covering the parser error cases and checking
  the program under `valgrind`.
