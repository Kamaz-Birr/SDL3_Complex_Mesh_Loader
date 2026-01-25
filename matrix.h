#pragma once

#include "vector.h"

typedef struct {
	float m[4][4];
} Matrix4x4;

Matrix4x4 matrix4x4_identity(void);
Matrix4x4 matrix4x4_scale(float sx, float sy, float sz);
Vector4D matrix4x4_multiply_vector4d(Matrix4x4 matrix, Vector4D v);
