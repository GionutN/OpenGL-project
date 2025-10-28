	Overview
	This project demonstrates a basic rendering engine written in C++ using modern OpenGL. It renders multiple meshes with lighting and shading, serving as a learning platform for OpenGL concepts.

	Requirements
	Requires Visual Studio 2022 and an OpenGL 3.3 compatible GPU.

	Project description
	The code in this project follows the contents of the book Learn OpenGL by Joey de Vries. The intent is to learn modern OpenGL (version 3.3+), starting from the basics and progressing to advanced topics.

This project covers the following chapters of the book: "Getting Started", "Lighting", and "Advanced OpenGL".

	This project covers the following chapters of the book: "Getting started", "Lighting" and "Advanced OpenGL".

	Third-Party Libraries
	The following third-party libraries are used:
- GLFW - 3.4
	- Repo: https://github.com/glfw/glfw
	- License: zlib/libpng
	- Purpose: window/context creation and input.

- GLEW - 2.2.0
	- Repo: https://github.com/nigels-com/glew
	- License: BSD-Style
	- Purpose: OpenGL extension loading.

- GLM - 1.0.1
	- Repo: https://github.com/g-truc/glm
	- License: MIT
	- Purpose: header-only math (vec/mat/quaternion).

- STB - 2.3
	- Repo: https://github.com/nothings/stb
	- License: Public Domain
	- Purpose: image loading from various formats

	Building the project
	To get the project up and running, download the zip archive, open the .sln file and compile the solution.

	Architecture overview
	While the overall logic of the code is mainly the same as the one in the book, the architecture here is somewhat different. Instead of having the game loop inside the main function, I wrote an Application class that takes care of the initialization of OpenGL and GLFW during construction.
	The only accessible method is the Run method, which encapsulates the game loop along with its 4 main steps:
	- BeginFrame - clears the color, depth and stencil buffers
	- UpdateFrame - handles object logic, input processing and stencil buffers
	- DrawFrame - renders all meshes in the scene according to the updated logic
	- EndFrame - swaps buffers and checks for window closure
	The class also owns every mesh, light, texture and shader used.

	Features
	-Classes for various types of lights
	-A "window-type" (fixed-screen projection) shader, similar to the ones used in some 2000s animated shows.
	-Sphere generation with any numbers of rings and segments using spherical coordinates.
	-A window shader that samples texels from the image by treating the viewport as a quad with texture coordinates (0,0), (0,1), (1,0), and (1,1).
	-Support for world-aligned billboards, useful for optimizing distant or small objects.

	Planned Features
	The main goals for future development are:
	-Instancing
	-Support for cubemaps and normal maps
	-Shadow rendering
	After completing these, I plan to develop a small 2D game that demonstrates how the implemented techniques can be applied in a real-world scenario, rather than just simple tech demos.

	License
	This project is provided for educational purposes. All third-party libraries retain their original licenses.
