*This project has been created as part of the 42 curriculum by olshklya, mguilber.*

# cub3D

## Description

cub3D is a small 3D engine written in C with the MiniLibX graphics library. It renders a first-person view of a maze, in the spirit of Wolfenstein 3D, using the **raycasting** technique. The maze is described in a `.cub` file given as an argument.

The goal of the project is to learn the basics of real-time graphics programming: window and event management, a rendering loop, and the mathematics of raycasting (vectors, rotations, perspective projection), while respecting the 42 Norm and handling memory and errors carefully.

### Features

- Raycasting engine using the DDA algorithm, with perspective and no fish-eye effect.
- Textured walls, with a different texture for each orientation (north, south, east, west).
- Configurable floor and ceiling colors.
- Smooth movement and rotation with simultaneous key presses, and collisions with walls.
- Complete validation of the `.cub` file, with explicit error messages.
- Clean exit with `ESC` or by closing the window, with no memory leaks.

### How it works, in short

1. The `.cub` file is parsed and validated: textures, colors, and the map (which must be closed and contain exactly one player).
2. For each column of the screen, a ray is cast from the player. Its direction is `dir + plane * camera_x`.
3. The DDA algorithm moves the ray from cell to cell until it hits a wall.
4. The perpendicular distance to the wall gives the height of the vertical line to draw (`WIN_H / perp_dist`).
5. The exact hit position on the wall selects the column of the texture to display.
6. The whole image is recomputed at every frame from the player's position and direction.

## Instructions

### Requirements

- Linux with X11 (the MiniLibX needs `libx11-dev` and `libxext-dev`).
- `cc`, `make`, and the math library.

### Compilation

```bash
make        # builds libft, the MiniLibX and cub3D
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean followed by all
```

### Execution

```bash
./cub3D maps/valid/basic.cub
```

### Controls

| Key | Action |
| --- | --- |
| `W` / `S` | Move forward / backward |
| `A` / `D` | Move left / right |
| `←` / `→` | Rotate the camera left / right |
| `ESC` or window cross | Quit |

### Map file format

A `.cub` file contains the configuration, then the map. Each identifier must appear exactly once.

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 135,206,235

111111111
100000001
10N000001
111111111
```

- `NO`, `SO`, `WE`, `EA`: paths to the XPM textures of each wall orientation.
- `F` and `C`: floor and ceiling colors as `R,G,B`, each value between 0 and 255.
- The map uses `0` (empty), `1` (wall), and one of `N`, `S`, `E`, `W` for the player's starting position and orientation. Spaces are allowed outside the playable area.
- The map must be surrounded by walls and be the last element of the file.

If any rule is broken, the program prints `Error` followed by a message on the standard error output and exits without opening a window.

### Project structure

```
.
|── Makefile
|── includes/   headers (cub3d.h, color.h)
|── src/
|──	|── gnl/
|──	|── init/      data, MiniLibX and texture initialization
|──	|── parsing/   .cub file parsing and validation
|──	|── raycast/   raycasting, DDA, drawing, movement
|──	|── render/    frame rendering
|──	|── hooks/     keyboard and window events
|──	|── utils/     clean exit
|── libft/
|── mlx/
|── maps/       valid and invalid test maps
|── textures/   XPM textures
```

## Resources

### References

- Lode Vandevenne, *Raycasting* tutorial, Lode's Computer Graphics Tutorial: https://lodev.org/cgtutor/raycasting.html
- Permadi, *Ray-Casting Tutorial For Game Development And Other Purposes*: https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/
- 42 Docs, *MiniLibX*: https://harm-smits.github.io/42docs/libs/minilibx
- *A Fast Voxel Traversal Algorithm for Ray Tracing*, Amanatides and Woo (the origin of the DDA traversal).
- The 42 Norm and the `norminette` tool.

### Use of AI

An AI assistant (Claude, by Anthropic) was used as a learning and support tool.