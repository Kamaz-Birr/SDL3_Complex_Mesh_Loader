#pragma once

#include <stdint.h>

#include "vector.h"

typedef struct {
	int a;
	int b;
	int c;
	uint32_t color;
} TriangleFace;

typedef struct {
	Vector3D points[3];
	uint32_t color;
	float average_depth;
} TriangleRender;

typedef struct {
	Vector2D points[3];
	uint32_t color;
	float average_depth;
} Triangle_t;

/* Variadic draw: pass an extra int `argc` before the varargs:
   - argc == 0 : use fallback color (white)
   - argc == 1 : one vararg (uint32_t color) provided
*/
void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, int argc, ...);