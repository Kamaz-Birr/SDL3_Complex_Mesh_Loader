#pragma once

#include <stdint.h>

#include "vector.h"

typedef struct {
	int a;
	int b;
	int c;
} TriangleFace;

typedef struct {
	Vector3D points[3];
} TriangleRender;

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);