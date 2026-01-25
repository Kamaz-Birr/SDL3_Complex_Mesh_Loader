#pragma once

#include "vector.h"
#include "triangle.h"
#include "d_array.h"

typedef struct {
	Vector3D* vertices;		// Dynamic array of vertices
	TriangleFace* faces;	// Dynamic array of faces
	Vector3D rotation;		// Rotation the mesh with x, y and z values
	Vector3D scale;			// Scale the mesh with x, y and z values
	Vector3D translation;	// Translate the mesh with x, y and z values
} Mesh;

extern Mesh mesh_data;

void load_obj_file_data(const char* filename);
void free_display_resources(void);