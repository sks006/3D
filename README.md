

## 3D Gallery Room: Portrait of Nusrat Jahan Jonaki

This project is a modern OpenGL application that renders an interactive, 3D art gallery environment. It features a procedurally colored portrait mesh, a furnished interior, and a fly-through camera system.

### 🖼️ Project Overview
The application creates a virtual space consisting of a room with realistic material colors, a custom-modeled sofa, and a framed portrait. The portrait itself is dynamically processed from an image file, using pixel brightness to determine a stylized color palette.

---

### 🚀 Key Features
*   **Dynamic Portrait Generation:** Converts a 2D image (`.svg` or `.png`) into a 3D vertex mesh.
*   **Artistic Shading:** Implements a three-tier brightness thresholding system:
    *   *Shadows:* Deep charcoal tones.
    *   *Mid-tones:* Retained natural colors.
    *   *Highlights:* Warm cream/amber hues.
*   **3D Environment:** Includes a floor, ceiling, three walls, skirting boards, and a mahogany-style picture frame.
*   **Furniture Modeling:** A low-poly navy blue sofa built using geometric primitives.
*   **Interactive Camera:** Standard FPS-style controls (WASD + Mouse) for full room exploration.



---

### 🛠️ Technical Stack
*   **Language:** C++
*   **Graphics API:** OpenGL 3.3 (Core Profile)
*   **Windowing/Input:** GLFW
*   **Extension Loader:** GLEW
*   **Math Library:** GLM (OpenGL Mathematics)
*   **Image Loading:** `stb_image`

---

### 🎮 Controls
| Key/Input | Action |
| :--- | :--- |
| **W / S** | Move Forward / Backward |
| **A / D** | Strafe Left / Right |
| **Q / E** | Move Up / Down |
| **Mouse** | Look around (Yaw / Pitch) |
| **Scroll** | Adjust Field of View (Zoom) |
| **ESC** | Exit Application |

---

### 🏗️ Setup & Installation

#### 1. Prerequisites
Ensure you have a C++ compiler (GCC/Clang or MSVC) and the following libraries installed:
*   **GLFW 3**
*   **GLEW**
*   **GLM**

#### 2. Project Structure
*   `main.cpp`: The core logic, mesh generation, and render loop.
*   `camera.h`: Camera class for view matrix calculations.
*   `shader.h`: Helper for shader management.
*   `stb_image.h`: Single-header library for image loading.
*   `Nusrat Jahan Jonaki.svg`: The source image for the portrait.

#### 3. Compilation (Example using G++)
```bash
g++ main.cpp -o GalleryRoom -lGL -lglfw -lGLEW -lGLU
```

---

### 📐 How it Works: The Geometry Pipeline
1.  **Vertex Processing:** Objects are defined as a series of $x, y, z$ coordinates paired with $r, g, b$ color data.
2.  **Transformation:** 
    *   The **Model Matrix** positions objects in the room.
    *   The **View Matrix** represents the camera’s position/direction.
    *   The **Projection Matrix** creates the 3D perspective effect.
3.  **Fragment Shading:** The GPU calculates the final color of every pixel on your screen based on the vertex data passed from the application.This README provides a comprehensive overview of the **3D Gallery Room** project, detailing its features, technical architecture, and setup instructions.

---

## 3D Gallery Room: Portrait of Nusrat Jahan Jonaki

This project is a modern OpenGL application that renders an interactive, 3D art gallery environment. It features a procedurally colored portrait mesh, a furnished interior, and a fly-through camera system.

### 🖼️ Project Overview
The application creates a virtual space consisting of a room with realistic material colors, a custom-modeled sofa, and a framed portrait. The portrait itself is dynamically processed from an image file, using pixel brightness to determine a stylized color palette.

---

### 🚀 Key Features
*   **Dynamic Portrait Generation:** Converts a 2D image (`.svg` or `.png`) into a 3D vertex mesh.
*   **Artistic Shading:** Implements a three-tier brightness thresholding system:
    *   *Shadows:* Deep charcoal tones.
    *   *Mid-tones:* Retained natural colors.
    *   *Highlights:* Warm cream/amber hues.
*   **3D Environment:** Includes a floor, ceiling, three walls, skirting boards, and a mahogany-style picture frame.
*   **Furniture Modeling:** A low-poly navy blue sofa built using geometric primitives.
*   **Interactive Camera:** Standard FPS-style controls (WASD + Mouse) for full room exploration.



---

### 🛠️ Technical Stack
*   **Language:** C++
*   **Graphics API:** OpenGL 3.3 (Core Profile)
*   **Windowing/Input:** GLFW
*   **Extension Loader:** GLEW
*   **Math Library:** GLM (OpenGL Mathematics)
*   **Image Loading:** `stb_image`

---

### 🎮 Controls
| Key/Input | Action |
| :--- | :--- |
| **W / S** | Move Forward / Backward |
| **A / D** | Strafe Left / Right |
| **Q / E** | Move Up / Down |
| **Mouse** | Look around (Yaw / Pitch) |
| **Scroll** | Adjust Field of View (Zoom) |
| **ESC** | Exit Application |

---

### 🏗️ Setup & Installation

#### 1. Prerequisites
Ensure you have a C++ compiler (GCC/Clang or MSVC) and the following libraries installed:
*   **GLFW 3**
*   **GLEW**
*   **GLM**

#### 2. Project Structure
*   `main.cpp`: The core logic, mesh generation, and render loop.
*   `camera.h`: Camera class for view matrix calculations.
*   `shader.h`: Helper for shader management.
*   `stb_image.h`: Single-header library for image loading.
*   `Nusrat Jahan Jonaki.svg`: The source image for the portrait.

#### 3. Compilation (Example using G++)
```bash
g++ main.cpp -o GalleryRoom -lGL -lglfw -lGLEW -lGLU
```

---

### 📐 How it Works: The Geometry Pipeline
1.  **Vertex Processing:** Objects are defined as a series of $x, y, z$ coordinates paired with $r, g, b$ color data.
2.  **Transformation:** 
    *   The **Model Matrix** positions objects in the room.
    *   The **View Matrix** represents the camera’s position/direction.
    *   The **Projection Matrix** creates the 3D perspective effect.
3.  **Fragment Shading:** The GPU calculates the final color of every pixel on your screen based on the vertex data passed from the application.pkill -f "/home/seam/Desktop/CSE 4211 4288/project/3D/MyApp" 2>/dev/null; sleep 1; cd "/home/seam/Desktop/CSE 4211 4288/project/3D" && ./MyApp
