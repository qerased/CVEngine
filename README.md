# CVEngine - 3D Game Engine on OpenCV

## What is it?

This is a 3D game engine written in C++ that uses **OpenCV** for all graphics rendering.

The engine features:
- **3D perspective rendering** using OpenCV's perspective transformation
- **Texture mapping** with alpha channel support
- **Z-buffer sorting** for proper depth rendering
- **Hit detection** with pixel-perfect accuracy
- **Level loading system** with custom DSL
- **Entity-component architecture**
- **Simple UI system**

## The Game

CVEngine includes a **Time Crisis-style** rail shooter game:
- Multiple levels with different enemy patterns
- Score system and HUD
- Menu system
- Camera shake effects
- Enemies with popup mechanics

![hippo](https://media1.giphy.com/media/v1.Y2lkPTc5MGI3NjExZW1kYXV5bmE0MGRmYnB5eG52bHI3YWpmZHhuOTVrZzFtMG9vd3p5OSZlcD12MV9pbnRlcm5hbF9naWZfYnlfaWQmY3Q9Zw/6NV06PpSEeS4kYWq4o/giphy.gif)

## Architecture

```
engine/           # Core engine modules
├── core/         # Math, platform abstraction
├── gfx/          # Rendering system
├── scene/        # Entity system, transforms
└── ui/           # UI components

game/             # Game-specific code
├── src/          # Game logic
├── inc/          # Game headers
└── level_loader/ # Level loading system

resources/        # Assets
├── levels/       # Level files (.level)
└── *.png, *.jpg  # Textures
```

## How to Build

### Prerequisites
- **CMake 4.0+**
- **C++20 compatible compiler**
- **OpenCV 4.x** with development headers

### Building
```bash
git clone https://github.com/qerased/CVEngine.git
cd VirtualOn
mkdir build && cd build
cmake ..
make
```

**Controls:**
- **Mouse** - Look around (in debug mode)
- **Left Click** - Shoot
- **R** - Restart level
- **ESC** - Return to menu

## How It Works

### 3D Rendering with OpenCV

Instead of using OpenGL, this engine uses OpenCV's `cv::warpPerspective()` to transform 3D quads to screen space:

```cpp
// Transform 3D quad to screen coordinates
cv::Mat transform = cv::getPerspectiveTransform(src_points, dst_points);
cv::warpPerspective(texture, output, transform, screen_size);
```

### Quad-Based Rendering

Everything is rendered as textured quads:
- **Geometry** - Static level geometry
- **UI Elements** - HUD and buttons

### Z-Sorting

Objects are sorted by average Z-depth for proper rendering order:
```cpp
std::sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
    return a.zavg < b.zavg;  // Back to front
});
```

### Hit Detection

Pixel-perfect hit detection using inverse perspective transformation:
```cpp
cv::perspectiveTransform(mouse_pos, texture_coords, inverse_transform);
// Check alpha channel at texture coordinates
```

## Level Format

Levels are defined in a simple text format:

```ini
# Camera waypoints
wp x=0 y=1.0 z=0 yaw=0 pitch=0 speed=4 hold=1.0

# Enemies
enemy x=6.0 y=-0.5 z=0.0 at=2 w=1.5 h=2

# Geometry
quad x=5.5 y=0 z=0 w=2 h=2 axis=yz tex=Bush.png

# UI Buttons
btn x=425 y=200 w=420 h=60 text=LVL1 action=load:levels/1.level
```

## Adding Content

### New Textures
1. Add image files to `resources/`
2. Reference in level files: `tex=YourImage.png`

### New Levels
1. Create `.level` file in `resources/levels/`
2. Define waypoints, enemies, and geometry
3. Add menu button to `menu.level`

### New Entity Types
1. Inherit from `eng::scene::entity`
2. Implement `update()` and `gather()` methods
3. Add to level loader if needed

## Known General Issues

- **Performance**: OpenCV rendering is very slow
- **No lighting**: Only texture-based rendering
- **Limited animation**: Basic transform animations only
- **No physics**: Collision detection is basic
- **Limited rendering**: bigger quads are heavy to render.
Tried to make dynamic tiling, but it works as bad, as basic rendering.
*Also* quads, that are nearly parallel to camera are rendering poorly. *And last* one 
is that quad is only rendered if all of its vertices project directly to camera view.

## Some smaller issues

- **No save system** on an engine side. There is a level loader in game,
but it would be better to have it on engine side with capabilities of
storing & loading any type user want to.
- **Shaking**: when camera on shoot it changes its pos a lot & not resetting it
until next waypoint.
- **Alpha**: rendering images with alpha has a lot of visual bugs due to image tranformations
- **Texture**: we can delete textures at runtime which can cause errors