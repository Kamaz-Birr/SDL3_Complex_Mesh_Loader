#include <stdio.h>

#include "mesh.h"
#include "setup.h"

Mesh mesh_data = {
	.vertices = NULL,
	.faces = NULL,
	.rotation = { 0.0f, 0.0f, 0.0f },
	.scale = { 1.0f, 1.0f, 1.0f },
	.translation = { 0.0f, 0.0f, 0.0f }
};

void load_obj_file_data(const char* filename) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		printf("Error: Could not open OBJ file %s\n", filename);
		return;
	}
	char line[512];
	while (fgets(line, sizeof(line), file)) {
		// printf("Read line: %s", line);
		if (line[0] == 'v' && line[1] == ' ') {
			Vector3D vertex;
			sscanf_s(line, "v %f %f %f", &vertex.x, &vertex.y, &vertex.z);
			array_push(mesh_data.vertices, vertex);
		}
		else if (line[0] == 'f' && line[1] == ' ') {
			TriangleFace face;
			int vertex_indices[3];
			int texture_indices[3];
			int normal_indices[3];
			sscanf_s(line, "f %d/%d/%d %d/%d/%d %d/%d/%d", 
				&vertex_indices[0], &texture_indices[0], &normal_indices[0],
				&vertex_indices[1], &texture_indices[1], &normal_indices[1],
				&vertex_indices[2], &texture_indices[2], &normal_indices[2]
			);
			// printf("Parsed face: v(%d, %d, %d)\n", vertex_indices[0], vertex_indices[1], vertex_indices[2]);
			face.a = vertex_indices[0];
			face.b = vertex_indices[1];
			face.c = vertex_indices[2];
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