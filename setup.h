#pragma once

#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "d_array.h"
#include "triangle.h"
#include "matrix.h"

extern TriangleRender* triangle_renders;
extern Triangle_t* triangles_to_render;
extern int triangle_count;
extern const float PI;
extern Matrix4x4 projection_matrix;
void setup(void);