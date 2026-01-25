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

Vector4D matrix4x4_multiply_vector4d(Matrix4x4 matrix, Vector4D v) {
	Vector4D result;
	result.x = matrix.m[0][0] * v.x + matrix.m[0][1] * v.y + matrix.m[0][2] * v.z + matrix.m[0][3] * v.w;
	result.y = matrix.m[1][0] * v.x + matrix.m[1][1] * v.y + matrix.m[1][2] * v.z + matrix.m[1][3] * v.w;
	result.z = matrix.m[2][0] * v.x + matrix.m[2][1] * v.y + matrix.m[2][2] * v.z + matrix.m[2][3] * v.w;
	result.w = matrix.m[3][0] * v.x + matrix.m[3][1] * v.y + matrix.m[3][2] * v.z + matrix.m[3][3] * v.w;
	return result;
}