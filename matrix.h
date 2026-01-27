#pragma once

#include "vector.h"

typedef struct {
	float m[4][4];
} Matrix4x4;

Matrix4x4 matrix4x4_identity(void);
Matrix4x4 matrix4x4_scale(float sx, float sy, float sz);
Matrix4x4 matrix4x4_translate(float tx, float ty, float tz);
Matrix4x4 matrix4x4_rotate_x(float angle);
Matrix4x4 matrix4x4_rotate_y(float angle);
Matrix4x4 matrix4x4_rotate_z(float angle);
Matrix4x4 matrix4x4_multiply(Matrix4x4 a, Matrix4x4 b);
Matrix4x4 matrix4x4_perspective(float fov, float aspect_ratio, float znear, float zfar);

Vector4D matrix4x4_multiply_vector4d(Matrix4x4 matrix, Vector4D v);
Vector4D matrix4x4_multiply_projection(Matrix4x4 matrix, Vector4D v);
