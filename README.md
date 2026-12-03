# twodi

**twodi** adalah editor pixel 2D dengan pratinjau _3D Viewport_ berbasis tab/jendela mengambang serta ekspor mesh 3D (`.glb`, `.gltf`, dan `.obj`), dibangun menggunakan **C++17**, **Raylib**, **Dear ImGui**, dan **Xmake**.

## Fitur Utama

- **2D Editor sebagai Kanvas Utama**
  - Mode **Warna** (dengan palet warna dan dukungan impor/ekspor `.gpl`) serta mode **Depth** (`1–16`) lengkap dengan tampilan angka _depth_.
  - Tool **Brush**, **Eraser**, dan **Fill**, ditambah **Mirror X** dan **Mirror Y**.
  - **Zoom** (`0.25x` – `16.0x`, terpusat ke posisi kursor via _scroll wheel_ atau tombol `+`/`-`) dan **Pan** (_middle-click drag_ atau `Space + klik kiri`).
  - **Checkerboard background** serta garis grid dengan _viewport culling_ agar tetap mulus saat memperbesar gambar berukuran besar.
  - **Reference texture overlay** di mode _Depth_ beserta pengaturan _Ref Opacity_ untuk mempermudah penentuan kedalaman tiap bagian piksel.
  - **Undo / Redo** (`Ctrl+Z` / `Ctrl+Y` atau `Ctrl+Shift+Z`).
- **3D Viewport (Tab / Mengambang)**
  - Pratinjau mesh _real-time_ menggunakan _directional shader_, _wireframe toggle_, kontrol orbit kamera, dan hitung jumlah segitiga (_tris_).
  - Dapat diletakkan sebagai tab ter-dock atau ditarik keluar menjadi jendela mengambang.
- **Menu Bar & Dialog**
  - **File:** _New Grid..._ (popup ukuran grid dengan preset `16x16`, `32x32`, `64x64`, atau slider), _Import Image..._, _Import/Export Palette (.gpl)..._, dan ekspor model.
  - **Edit:** _Undo_, _Redo_, _Reset 2D Zoom & Pan_.
  - **Depth:** _Edge-Only Depth_, _Depth (Z)_, _Inner Depth_, _Depth Scale_, dan _Apply Edge-Only_.
  - **View:** _Show/Focus 3D Viewport Tab_, _Checkerboard Background_, _Pixel Grid Lines_, _Reset Dock Layout_, dan _Reset 3D Camera_.
  - **Export:** pilih format **GLB**, **GLTF**, atau **OBJ**, atur _Export Scale_, lalu simpan melalui dialog file.

## Build & Menjalankan

### Desktop (Linux / Xmake)

```bash
xmake
xmake run
```
