# miniRT

A small ray tracer written in **C** with MiniLibX. It reads a scene file and renders a 3D image, one ray per pixel.

This is the *miniRT* project from the 42 curriculum (1337 school), built by a team of two.

![Demo: several scenes rendered by miniRT](demo/miniRT.gif)

*Every image in this demo was computed by miniRT. [Video version (MP4)](demo/miniRT.mp4).*

## Features

- Three shapes: **sphere**, **plane** and **cylinder** (limited height, with caps)
- Ambient and diffuse light, with coloured light
- Hard shadows
- Camera with position, direction and field of view
- Any number of objects in a scene
- Scene parser that prints `Error` and frees its memory on a wrong file
- Close with `ESC` or the window cross

| | |
|---|---|
| ![Tree](demo/tree.png) | ![Friends](demo/friends.png) |
| ![Room](demo/room.png) | ![Mixed scene](demo/scene6.png) |

## Build and run

The project runs on **Linux**. You need `make`, a C compiler, the X11 libraries and [MiniLibX for Linux](https://github.com/42Paris/minilibx-linux).

On Debian or Ubuntu:

```bash
sudo apt install build-essential libx11-dev libxext-dev libbsd-dev
```

The Makefile looks for MiniLibX in `/usr/include/minilibx-linux`. If yours is in another folder, compile it there, then give its path:

```bash
make LMLX="-I/path/to/minilibx-linux -L/path/to/minilibx-linux -lmlx_Linux -lX11 -lXext"
```

Otherwise:

```bash
make
```

Then open a scene:

```bash
./miniRT scene/tree.rt
```

The image appears when the whole scene is computed. Most scenes take a few seconds; `scene/42.rt` and `scene/friends.rt` take longer.

## Scene file

One element per line. `A`, `C` and `L` must each appear exactly once, with at least one object.

```
A   0.2          255,255,255                     # ratio, color
C   0,1,-10      0,0,1        70                 # position, direction, field of view
L   0,5,-8       0.7          255,255,255        # position, brightness, color
sp  0,0,20       10           255,0,0            # center, diameter, color
pl  0,-5,0       0,1,0        200,200,200        # point, normal, color
cy  5,0,20       0,1,0        8    15  0,0,255   # center, axis, diameter, height, color
```

The comments above are only explanations: a real `.rt` file cannot contain comments. More examples are in [`scene/`](scene).

## How it works

1. The parser reads the `.rt` file and stores the camera, the lights and the objects.
2. For each pixel, a ray leaves the camera and goes through the screen.
3. The program solves the intersection with every object and keeps the closest one.
4. A second ray goes from that point to the light. If something blocks it, the point is in shadow.
5. The final color is the ambient light plus the diffuse light, which depends on the angle between the surface and the light.

| Folder | Role |
|---|---|
| `parssing/` | Reads and checks the scene file |
| `send_ray/` | Camera, intersections, light, shadows and window |
| `libft/`, `gnl/` | Our own C library and line reader |
| `scene/` | Example scenes |

## Known limitations

- Comments (`#`) are not supported, so `scene/plan.rt` is refused.
- One light per scene, and no specular highlight.
- The window has a fixed size (800 x 800), set in `miniRT.h`.

## Authors

- [Lallasb](https://github.com/Lallasb)
- [HalimaElAhrami](https://github.com/HalimaElAhrami)
