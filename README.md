# Cursor Painting
Interactive OpenGL-based canvas that transforms cursor movement into real-time digital art using Stencil Buffer masking.
## Resources used
* GLAD:

*Used to retrieve OpenGL function pointers from the GPU driver.*

* GLFW:

*Provides a cross-platform API for window creation, contexts, and input handling.*

* GLM:

*Provides convenient work with different mathematical objects like vectors and matrices.*

* STB_IMAGE:

*Used to load images.*
****
## Description
This project uses techniques of modern OpenGL like compute shader and shader storage buffer.
* **Double checking of cursor position**: To avoid cursors' flow off the screen we conduct two-level check: first in compute shader and next in the host program. Having only the first level check won't ensure cursors' presence on the screen when exceeding some speed.
* **Stencil test**: Picture fragments appear only in the places where stencil value equals 1. In the same time stencil value is replaced to 1 only when cursor passes this fragment. 
* **Background removal in initial cursor picture**: By putting fragments' color check in the fragment shader we ensure that initial background in cursors' picture will be eliminated.
* **SSBO (Shader Storage Buffer Objects)**: Used for efficient data transfer between the CPU and Compute Shaders to track cursor state.
****
## Introduction to Cursor Painting
<table border="0">
  <tr>
    <td width="250" valign="top">
      <img src="CursorPainting.gif" width="250">
    </td>
    <td valign="top">
      <strong>Cursor Painting in Motion</strong><br>
      This is an example of Cursor Painting work. As you can see picture reveals only after cursors sweep.
    </td>
  </tr>
</table>

****
## Installation
To install Cursor Painting on your device all you need to write in **bash (Linux)** or **cmd (Windows)** is this:
* Cloning repository to your computer and entering needed directory:
```bash
git clone https://github.com/vladyslav-vlasenko/CursorPainting.git
cd CursorPainting
```
* Generating files, installing libs, linking and compiling files (this project is available in Release version):
```bash
cmake -S . -B build
cmake --build build --config=Release
```
* Launching program:
```
bash
```
```bash
cd build/Release
./CursorPainting
``` 
or for Windows:
```
cmd
```
```bash
cd build\Release
CursorPainting.exe
```
****
## References
You can more reviews and explanations on the work principals of this app on my social media channels:
* **YouTube**: https://youtube.com/@gcoding?si=zIiAphIP12LJ_GQc
* **Instagram**: https://www.instagram.com/glcl.coding/

