#include <math.h>
#include "setup.h"

TriangleRender* triangle_renders = NULL;
Triangle_t* triangles_to_render = NULL;
int triangle_count = 0;
const float PI = 3.1415927f;
Matrix4x4 projection_matrix = { {{0.0f}} };

void setup(void) {
	// Any setup code can go here
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pixel_buffer = (uint32_t*)SDL_malloc(window_width * window_height * sizeof(uint32_t));

	// Initialise render mode and triangle culling mode
	render_method = RENDER_WIREFRAME;
	cull_method = CULL_BACKFACE;

	// Create the texture that we will use to render the pixel buffer to the screen
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, window_width, window_height);

	load_obj_file_data("assets/f22.obj");

	// Populate the triangle mesh array with vertex information
	triangle_count = array_length(mesh_data.faces);
	triangle_renders = (TriangleRender*)array_hold(triangle_renders, triangle_count, sizeof(TriangleRender));
	for (int i = 0; i < triangle_count; i++) {
		TriangleFace face = mesh_data.faces[i];
		// printf("Processing Face %d: Indices(%d, %d, %d)\n", i, face.a, face.b, face.c);

		// Get the vertices of the triangle
		Vector3D face_vertices[3];
		face_vertices[0] = mesh_data.vertices[face.a - 1];
		face_vertices[1] = mesh_data.vertices[face.b - 1];
		face_vertices[2] = mesh_data.vertices[face.c - 1];


		// Populate the triangle render structure
		triangle_renders[i].points[0] = face_vertices[0];
		triangle_renders[i].points[1] = face_vertices[1];
		triangle_renders[i].points[2] = face_vertices[2];

		// Set the triangle color
		triangle_renders[i].color = face.color;
	}

	// Initialise the perspective projection matrix
	float fov = PI / 3.0f; // 60 degrees field of view in radians
	float aspect_ratio = (float)window_width / (float)window_height;
	float znear = 0.1f;
	float zfar = 1000.0f;
	projection_matrix = matrix4x4_perspective(fov, aspect_ratio, znear, zfar);
}