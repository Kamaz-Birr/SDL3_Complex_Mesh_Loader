#define SDL_MAIN_USE_CALLBACKS

#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "setup.h"
#include "triangle.h"
#include "matrix.h"
#include "light.h"


// Initialize SDL and create a window
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
	if (SDL_Init(SDL_INIT_VIDEO) == false) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could Not Initialise SDL!", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	// Full screen dimensions can be obtained like this:
	const SDL_DisplayMode* display_mode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
	window_width = display_mode->w;
	window_height = display_mode->h;

	if (SDL_CreateWindowAndRenderer("SDL3 3D Mesh", window_width, window_height, 0, &window, &renderer) == false) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Could Not Create Window/Renderer!", SDL_GetError(), NULL);
		return SDL_APP_FAILURE;
	}

	setup();

	// initialisation successful
	return SDL_APP_CONTINUE;
}

// This function runs once per frame and is the heart of the program
SDL_AppResult SDL_AppIterate(void* appstate) {
	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
	SDL_RenderClear(renderer);

	// Draw here
	
	// Draw background points
	draw_bg_points(0xFFCCCCCC); // ARGB format

	// Loop all tringle faces

	// Update mesh rotation and scale
	mesh_data.rotation.x += 0.005f;
	mesh_data.rotation.y += 0.01f;
	mesh_data.rotation.z += 0.01f;
	// mesh_data.scale.x += 0.002f;
	// mesh_data.scale.y += 0.001f;
	// mesh_data.translation.x += 0.01f;
	mesh_data.translation.z = 5.0f; // Move the mesh away from the camera over time

	// Create a scale, rotation and translation matrix and apply to all vertices
	Matrix4x4 scale_matrix = matrix4x4_scale(mesh_data.scale.x, mesh_data.scale.y, mesh_data.scale.z);
	Matrix4x4 translation_matrix = matrix4x4_translate(mesh_data.translation.x, mesh_data.translation.y, mesh_data.translation.z);
	Matrix4x4 rotation_x_matrix = matrix4x4_rotate_x(mesh_data.rotation.x);
	Matrix4x4 rotation_y_matrix = matrix4x4_rotate_y(mesh_data.rotation.y);
	Matrix4x4 rotation_z_matrix = matrix4x4_rotate_z(mesh_data.rotation.z);

	int number_of_faces = triangle_count;
	for (int i = 0; i < number_of_faces; i++) {
		//// Rotate the vertices

		// Using matrix multiplication for transformations
		Vector4D v1_4d = convert_from_vector3d(triangle_renders[i].points[0]);
		Vector4D v2_4d = convert_from_vector3d(triangle_renders[i].points[1]);
		Vector4D v3_4d = convert_from_vector3d(triangle_renders[i].points[2]);

		// Note that the order of matrix multiplication is important - SCALE -> ROTATE X -> ROTATE Y -> ROTATE Z -> TRANSLATE
		v1_4d = matrix4x4_multiply_vector4d(scale_matrix, v1_4d);
		v1_4d = matrix4x4_multiply_vector4d(rotation_x_matrix, v1_4d);
		v1_4d = matrix4x4_multiply_vector4d(rotation_y_matrix, v1_4d);
		v1_4d = matrix4x4_multiply_vector4d(rotation_z_matrix, v1_4d);
		v1_4d = matrix4x4_multiply_vector4d(translation_matrix, v1_4d);
		v1_4d.z += 3.0f; // Adjust for camera position
		v2_4d = matrix4x4_multiply_vector4d(scale_matrix, v2_4d);
		v2_4d = matrix4x4_multiply_vector4d(rotation_x_matrix, v2_4d);
		v2_4d = matrix4x4_multiply_vector4d(rotation_y_matrix, v2_4d);
		v2_4d = matrix4x4_multiply_vector4d(rotation_z_matrix, v2_4d);
		v2_4d = matrix4x4_multiply_vector4d(translation_matrix, v2_4d);
		v2_4d.z += 3.0f; // Adjust for camera position
		v3_4d = matrix4x4_multiply_vector4d(scale_matrix, v3_4d);
		v3_4d = matrix4x4_multiply_vector4d(rotation_x_matrix, v3_4d);
		v3_4d = matrix4x4_multiply_vector4d(rotation_y_matrix, v3_4d);
		v3_4d = matrix4x4_multiply_vector4d(rotation_z_matrix, v3_4d);
		v3_4d = matrix4x4_multiply_vector4d(translation_matrix, v3_4d);
		v3_4d.z += 3.0f; // Adjust for camera position


		// Convert back to Vector3D and put in the transformed_vertices array for culling and projection
		Vector3D transformed_vertices[3] = {
			convert_to_vector3d(v1_4d),
			convert_to_vector3d(v2_4d),
			convert_to_vector3d(v3_4d)
		};

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// Check if the triangle is visible (back-face culling)
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//
		// A, B, C are the triangle vertices in 3D space for clockwise position monitoring
		Vector3D vector_a = transformed_vertices[0]; /*		A		*/
		Vector3D vector_b = transformed_vertices[1]; /*	  /   \		*/
		Vector3D vector_c = transformed_vertices[2]; /*	 C-----B	*/

		Vector3D vector_ab = vector3d_subtract(vector_b, vector_a); // Find the vector from A to B (B - A)
		Vector3D vector_ac = vector3d_subtract(vector_c, vector_a); // Find the vector from A to C (C - A)
		normalize_vector3d(&vector_ab); // Normalize vector AB
		normalize_vector3d(&vector_ac); // Normalize vector AC

		// Calculate the normal vector via the cross product of AB and AC
		Vector3D normal_vector = vector3d_cross_product(vector_ab, vector_ac);
		normalize_vector3d(&normal_vector); // Normalize the normal vector

		// Calculate the vector from the camera to vertex A
		Vector3D camera_ray = vector3d_subtract(camera_pos, vector_a); // Swapping these changes the direction of the vector (culling)

		// If the dot product of the normal vector and the camera ray is less than 0, bypass drawing this triangle
		if (cull_method == CULL_BACKFACE) {
			if (vector3d_dot_product(normal_vector, camera_ray) < 0) {
				continue; // Skip this triangle as it is not visible
			}
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

		// Project each vertex with Vector4D
		Vector4D projected_points[3];
		for (int j = 0; j < 3; j++) {

			// Using projection matrix for perspective divide
			projected_points[j] = matrix4x4_multiply_projection(projection_matrix, convert_from_vector3d(transformed_vertices[j]));

			// Scale the projected point in the view. SCALE FIRST BEFORE TRANSLATION
			projected_points[j].x *= window_width / 2.0;
			projected_points[j].y *= window_height / 2.0;

			// Translate the projected point to middle of the screen
			projected_points[j].x += window_width / 2.0;
			projected_points[j].y += window_height / 2.0;
		}

		// Calculate the average depth (z-value) of the triangle for painter's algorithm
		float average_depth = (transformed_vertices[0].z + transformed_vertices[1].z + transformed_vertices[2].z) / 3.0f;

		// Calculate the light intensity on the triangle via its normal and the light direction
		light_data.intensity = vector3d_dot_product(normal_vector, light_data.direction);

		// Calculate the triangle color based on light direction (angle).
		uint32_t triangle_color = calculate_light_intensity(triangle_renders[i].color, light_data.intensity);

		Triangle_t projected_triangle = {
			.points = {
				convert_to_vector2d(projected_points[0]),
				convert_to_vector2d(projected_points[1]),
				convert_to_vector2d(projected_points[2])
			},
			.color = triangle_color,
			.average_depth = average_depth
		};

		// Save the projected triangles to the triangles_to_render array for later sorting and rendering
		array_push(triangles_to_render, projected_triangle);
	}

	// Sort the triangles to render by average depth (painter's algorithm)
	int num_tiangles = array_length(triangles_to_render);
	for (int i = 0; i < num_tiangles - 1; i++) {
		for (int j = 0; j < num_tiangles - i - 1; j++) {
			if (triangles_to_render[j].average_depth < triangles_to_render[j + 1].average_depth) {
				// Swap
				Triangle_t temp = triangles_to_render[j];
				triangles_to_render[j] = triangles_to_render[j + 1];
				triangles_to_render[j + 1] = temp;
			}
		}
	}

	// Render the sorted triangles
	for (int i = 0; i < num_tiangles; i++) {
		Triangle_t tri = triangles_to_render[i];

		// Draw the filled triangle
		if (render_method == RENDER_FILLED_TRIANGLE || render_method == RENDER_FILLED_TRIANGLE_WIREFRAME) {
			// ! VARIADIC FUNCTION USAGE !
			// Usage: •	Call with explicit color: draw_filled_triangle(x0,y0,x1,y1,x2,y2, 1, 0xFF628141);
			//        •	Call with fallback color (white): draw_filled_triangle(x0,y0,x1,y1,x2,y2, 0);
			draw_filled_triangle(
				(int)tri.points[0].x, (int)tri.points[0].y,
				(int)tri.points[1].x, (int)tri.points[1].y,
				(int)tri.points[2].x, (int)tri.points[2].y,
				1,
				tri.color);
		}

		// Draw the triangle outline (wireframe)
		if (render_method == RENDER_WIREFRAME || render_method == RENDER_WIREFRAME_VERTEX || render_method == RENDER_FILLED_TRIANGLE_WIREFRAME) {
			draw_triangle(tri.points[0], tri.points[1], tri.points[2], 0xFFEBD5AB);
		}

		// Draw the triangle vertices
		if (render_method == RENDER_WIREFRAME_VERTEX) {
			for (int j = 0; j < 3; j++) {
				draw_rectangle((int)tri.points[j].x, (int)tri.points[j].y, 4, 4, 0xFFFFFF00);
			}
		}
	}

	// Clear the triangles_to_render array for the next frame
	array_free(triangles_to_render);
	triangles_to_render = NULL; // <- important: avoid dangling pointer, reset to NULL for next frame

	render_pixel_buffer();
	clear_pixel_buffer(0xFF000000); // ARGB format

	SDL_RenderPresent(renderer);

	return SDL_APP_CONTINUE;
}

// This function runs when a new event occurs
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	switch (event->type) {
	case SDL_EVENT_QUIT:
		return SDL_APP_SUCCESS;
	case SDL_EVENT_KEY_DOWN:
		if (event->key.key == SDLK_ESCAPE) {
			return SDL_APP_SUCCESS;
		}
		if (event->key.key == SDLK_1) {
			render_method = RENDER_WIREFRAME_VERTEX;
		}
		if (event->key.key == SDLK_2) {
			render_method = RENDER_WIREFRAME;
		}
		if (event->key.key == SDLK_3) {
			render_method = RENDER_FILLED_TRIANGLE;
		}
		if (event->key.key == SDLK_4) {
			render_method = RENDER_FILLED_TRIANGLE_WIREFRAME;
		}
		if (event->key.key == SDLK_C) {
			cull_method = CULL_BACKFACE;
		}
		if (event->key.key == SDLK_V) {
			cull_method = CULL_NONE;
		}
	default:
		break;
	}

	return SDL_APP_CONTINUE;
}

// This function runs once at shutdown
void SDL_AppQuit(void* appstate, SDL_AppResult result) {
	// SDL will clean up the window/renderer for us.
	free_display_resources();
}