#include <math.h>
#include "matrix.h"

Matrix4x4 matrix4x4_identity(void) {
	// | 1 0 0 0 |
	// | 0 1 0 0 |
	// | 0 0 1 0 |
	// | 0 0 0 1 |

	Matrix4x4 matrix;
	int row, col;
	for (row = 0; row < 4; row++) {
		for (col = 0; col < 4; col++) {
			if (row == col) {
				matrix.m[row][col] = 1.0f;
			} else {
				matrix.m[row][col] = 0.0f;
			}
		}
	}
	return matrix;
}

Matrix4x4 matrix4x4_scale(float sx, float sy, float sz) {
	// | sx 0  0  0 |
	// | 0  sy 0  0 |
	// | 0  0  sz 0 |
	// | 0  0  0  1 |

	Matrix4x4 matrix = matrix4x4_identity();
	matrix.m[0][0] = sx;
	matrix.m[1][1] = sy;
	matrix.m[2][2] = sz;
	return matrix;
}

Matrix4x4 matrix4x4_translate(float tx, float ty, float tz) {
	// | 1 0 0 tx |
	// | 0 1 0 ty |
	// | 0 0 1 tz |
	// | 0 0 0 1  |
	Matrix4x4 matrix = matrix4x4_identity();
	matrix.m[0][3] = tx;
	matrix.m[1][3] = ty;
	matrix.m[2][3] = tz;
	return matrix;
}

Matrix4x4 matrix4x4_rotate_x(float angle) {
	// | 1      0           0        0 |
	// | 0   cos(angle)  -sin(angle) 0 |
	// | 0   sin(angle)   cos(angle) 0 |
	// | 0      0           0        1 |
	Matrix4x4 matrix = matrix4x4_identity();
	matrix.m[1][1] = cosf(angle);
	matrix.m[1][2] = -sinf(angle);
	matrix.m[2][1] = sinf(angle);
	matrix.m[2][2] = cosf(angle);
	return matrix;
}

Matrix4x4 matrix4x4_rotate_y(float angle) {
	// | cos(angle)  0  sin(angle) 0 |
	// |     0       1      0      0 |
	// | -sin(angle) 0  cos(angle) 0 |
	// |     0       0      0      1 |
	Matrix4x4 matrix = matrix4x4_identity();
	matrix.m[0][0] = cosf(angle);
	matrix.m[0][2] = sinf(angle);
	matrix.m[2][0] = -sinf(angle);
	matrix.m[2][2] = cosf(angle);
	return matrix;
}

Matrix4x4 matrix4x4_rotate_z(float angle) {
	// | cos(angle) -sin(angle) 0	0 |
	// | sin(angle)  cos(angle) 0	0 |
	// |     0           0      1	0 |
	// |     0           0      0	1 |
	Matrix4x4 matrix = matrix4x4_identity();
	matrix.m[0][0] = cosf(angle);
	matrix.m[0][1] = -sinf(angle);
	matrix.m[1][0] = sinf(angle);
	matrix.m[1][1] = cosf(angle);
	return matrix;
}

Vector4D matrix4x4_multiply_vector4d(Matrix4x4 matrix, Vector4D v) {
	Vector4D result;
	result.x = matrix.m[0][0] * v.x + matrix.m[0][1] * v.y + matrix.m[0][2] * v.z + matrix.m[0][3] * v.w;
	result.y = matrix.m[1][0] * v.x + matrix.m[1][1] * v.y + matrix.m[1][2] * v.z + matrix.m[1][3] * v.w;
	result.z = matrix.m[2][0] * v.x + matrix.m[2][1] * v.y + matrix.m[2][2] * v.z + matrix.m[2][3] * v.w;
	result.w = matrix.m[3][0] * v.x + matrix.m[3][1] * v.y + matrix.m[3][2] * v.z + matrix.m[3][3] * v.w;
	return result;
}

Matrix4x4 matrix4x4_multiply(Matrix4x4 a, Matrix4x4 b) {
	Matrix4x4 result;
	int row, col, k;
	for (row = 0; row < 4; row++) {
		for (col = 0; col < 4; col++) {
			result.m[row][col] = 0.0f;
			for (k = 0; k < 4; k++) {
				result.m[row][col] += a.m[row][k] * b.m[k][col];
			}
		}
	}
	return result;
}

Matrix4x4 matrix4x4_perspective(float fov, float aspect_ratio, float znear, float zfar) {
	// Perspective projection matrix
	// | 1/(aspect*tan(fov/2))     0					0							0               |
	// |        0				1/tan(fov/2)			0							0               |
	// |        0                  0        -(zfar+znear)/(zfar-znear)  -2*znear*zfar/(zfar-znear)	|
	// |        0                  0					-1							0               |
	Matrix4x4 matrix = { {{0.0f}} }; // Initialize all elements to 0.0f
	float f = 1.0f / tanf(fov / 2.0f);
	matrix.m[0][0] = f / aspect_ratio;
	matrix.m[1][1] = f;
	matrix.m[2][2] = -(zfar + znear) / (zfar - znear);
	matrix.m[2][3] = -2.0f * znear * zfar / (zfar - znear);
	matrix.m[3][2] = -1.0f;
	
	return matrix;
}

Vector4D matrix4x4_multiply_projection(Matrix4x4 matrix, Vector4D v) {
	Vector4D result = matrix4x4_multiply_vector4d(matrix, v);

	// Perform perspective divide
	if (result.w != 0.0f) {
		result.x /= result.w;
		result.y /= result.w;
		result.z /= result.w;
	}
	return result;
}