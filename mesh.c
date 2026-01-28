#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "mesh.h"
#include "setup.h"

Mesh mesh_data = {
	.vertices = NULL,
	.faces = NULL,
	.rotation = { 0.0f, 0.0f, 0.0f },
	.scale = { 1.0f, 1.0f, 1.0f },
	.translation = { 0.0f, 0.0f, 0.0f }
};

//void load_obj_file_data(const char* filename) {
//	FILE* file = fopen(filename, "r");
//	if (file == NULL) {
//		printf("Error: Could not open OBJ file %s\n", filename);
//		return;
//	}
//	char line[512];
//	while (fgets(line, sizeof(line), file)) {
//		// printf("Read line: %s", line);
//		if (line[0] == 'v' && line[1] == ' ') {
//			Vector3D vertex;
//			sscanf_s(line, "v %f %f %f", &vertex.x, &vertex.y, &vertex.z);
//			array_push(mesh_data.vertices, vertex);
//		}
//		else if (line[0] == 'f' && line[1] == ' ') {
//			TriangleFace face;
//			int vertex_indices[3];
//			int texture_indices[3];
//			int normal_indices[3];
//			sscanf_s(line, "f %d/%d/%d %d/%d/%d %d/%d/%d", 
//				&vertex_indices[0], &texture_indices[0], &normal_indices[0],
//				&vertex_indices[1], &texture_indices[1], &normal_indices[1],
//				&vertex_indices[2], &texture_indices[2], &normal_indices[2]
//			);
//			// printf("Parsed face: v(%d, %d, %d)\n", vertex_indices[0], vertex_indices[1], vertex_indices[2]);
//			face.a = vertex_indices[0];
//			face.b = vertex_indices[1];
//			face.c = vertex_indices[2];
//			face.color = 0xFFFFFFFF; // Default white color
//			array_push(mesh_data.faces, face);
//		}
//	}
//	fclose(file);
//}

void load_obj_file_data(const char* filename) {
	// Implementation of OBJ file loading goes here
	// This is a placeholder function
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		printf("Error: Could not open OBJ file %s\n", filename);
		return;
	}
	char line[1024];
	while (fgets(line, sizeof(line), file)) {
		// printf("Read line: %s", line);

		// Skip any leading whitespace
		char* p = line;
		while (*p && isspace((unsigned char)*p)) p++;

		// Use strncmp to check for vertex and face prefixes (safer than indexing)
		if (strncmp(p, "v ", 2) == 0) {
			Vector3D vertex;
			// sscanf_s reads from the trimmed pointer so leading spaces won't matter
			sscanf_s(p, "v %f %f %f", &vertex.x, &vertex.y, &vertex.z);
			array_push(mesh_data.vertices, vertex);
		}
		if (strncmp(p, "f ", 2) == 0) {
			TriangleFace face;
			int vertex_indices[3];
			int texture_indices[3];
			int normal_indices[3];

			// Keep existing parsing but read from the trimmed pointer.
			// This will still match "f v/t/n ..." lines.
			sscanf_s(p, "f %d/%d/%d %d/%d/%d %d/%d/%d",
				&vertex_indices[0], &texture_indices[0], &normal_indices[0],
				&vertex_indices[1], &texture_indices[1], &normal_indices[1],
				&vertex_indices[2], &texture_indices[2], &normal_indices[2]
			);

			// printf("Parsed face: v(%d, %d, %d)\n", vertex_indices[0], vertex_indices[1], vertex_indices[2]);
			face.a = vertex_indices[0];
			face.b = vertex_indices[1];
			face.c = vertex_indices[2];
			face.color = 0xFFFFFFFF; // Default white color
			array_push(mesh_data.faces, face);
		}
	}
	fclose(file);
}

void free_display_resources(void) {
	array_free(mesh_data.faces);
	array_free(mesh_data.vertices);

	// Free triangle renders if allocated
	if(triangle_renders) {
		array_free(triangle_renders);
		triangle_renders = NULL;
	}
}