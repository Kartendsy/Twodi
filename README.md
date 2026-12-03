# Twodi

**Twodi** is a lightweight C++17 2D pixel art editor with real-time 3D depth-extrusion preview and 3D mesh export, built with **raylib**, **Dear ImGui** (Docking), and **Xmake**.

---

## Key Features

### 2D Pixel & Depth Canvas

- **Dual Editing Modes:** Switch seamlessly between **Color Mode** (palette-driven painting) and **Depth Mode** (`1–16` per-cell depth values with numeric depth overlays).
- **Drawing Tools & Symmetry:** Includes **Brush**, **Eraser**, and **Fill** tools with **Mirror X** and **Mirror Y** toggles.
- **Reference Texture Overlay:** Overlay a reference image in _Depth Mode_ with adjustable **Ref Opacity** to sculpt pixel depth accurately against source artwork.
- **Smooth Navigation & Culling:** Cursor-centered zoom (`0.25x` – `16.0x`), panning (`Middle-drag` or `Space + Left-drag`), checkerboard transparency background, and viewport-culled pixel grid lines for high performance on zoomed-in canvases.
- **History:** Full snapshot **Undo / Redo** (`Ctrl+Z` / `Ctrl+Y` or `Ctrl+Shift+Z`).

### Real-Time 3D Viewport

- **Dockable & Detachable Workspace:** Integrated as a tab alongside the 2D canvas or undocked into a floating window via ImGui Docking.
- **Interactive Mesh Preview:** Real-time extruded voxel-style mesh generation with directional lighting shader, wireframe toggle, triangle count readout, and orbit camera controls.
- **Edge-Only Depth Shaping:** Automatically extrude outer edges while keeping inner regions recessed using configurable **Depth (Z)**, **Inner Depth**, and **Depth Scale** parameters.

### Import & Export

- **Image Import:** Load `.png`, `.jpg`, `.jpeg`, `.bmp`, and `.tga` files directly into the pixel grid with optional automatic grid resizing.
- **Palette Management:** Import and export standard GIMP Palette (`.gpl`) files.
- **3D Mesh Export:** Export vertex-colored 3D models to **GLB** (`.glb`), **glTF** (`.gltf`), and **Wavefront OBJ** (`.obj`) with customizable export scale.

---

## Controls & Shortcuts

| Action                | Shortcut / Input                             |
| :-------------------- | :------------------------------------------- |
| **Draw / Apply Tool** | `Left Click` / `Drag`                        |
| **Zoom Canvas**       | `Mouse Wheel` (cursor-centered) or `+` / `-` |
| **Pan Canvas**        | `Middle Mouse Drag` or `Space + Left Drag`   |
| **Undo**              | `Ctrl + Z`                                   |
| **Redo**              | `Ctrl + Y` or `Ctrl + Shift + Z`             |
| **Orbit 3D Camera**   | `Left Mouse Drag` (inside 3D Viewport)       |
| **Zoom 3D Camera**    | `Mouse Wheel` (inside 3D Viewport)           |

---

## Project Structure

```text
twodi/
├── xmake.lua
├── README.md
├── LICENSE
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── app_state.hpp
│   │   └── web_io.hpp
│   ├── ui/
│   │   ├── ui_theme.hpp
│   │   ├── main_menu.hpp
│   │   ├── editor_2d.hpp
│   │   └── viewport_3d.hpp
│   ├── core/
│   │   ├── project.hpp
│   │   └── mesh_builder.hpp
│   └── io/
│       ├── image_importer.hpp
│       ├── palette_gpl.hpp
│       ├── exporter_obj.hpp
│       └── exporter_gltf.hpp
└── libs/
    ├── imgui/                 # Dear ImGui (docking branch submodule)
    ├── rlimgui/               # raylib + Dear ImGui backend
    ├── tinygltf/              # glTF / GLB writer
    └── portable-file-dialogs.h
```
