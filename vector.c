#include "vector.h"
#include "mesh.h"

#include <math.h>

float scale_factor = 512.0f;

Vector3D camera_pos = { 0.0f, 0.0f, 0.0f };


// Vector2D operations //////////////////////////////////////////////////////////////////////////////////////////////////////////////

float vector2d_magnitude(Vector2D v) {
	return sqrtf(v.x * v.x + v.y * v.y);
}

Vector2D vector2d_add(Vector2D v1, Vector2D v2) {
	Vector2D result;
	result.x = v1.x + v2.x;
	result.y = v1.y + v2.y;
	return result;
}

Vector2D vector2d_subtract(Vector2D v1, Vector2D v2) {
	Vector2D result;
	result.x = v1.x - v2.x;
	result.y = v1.y - v2.y;
	return result;
}

Vector2D vector2d_scale(Vector2D v, float scale_factor) {
	Vector2D result;
	result.x = v.x * scale_factor;
	result.y = v.y * scale_factor;
	return result;
}

float vector2d_dot_product(Vector2D v1, Vector2D v2) {
	return v1.x * v2.x + v1.y * v2.y;
}

void normalize_vector2d(Vector2D* v) {
	float mag = sqrtf(v->x * v->x + v->y * v->y);
	if (mag != 0) {
		v->x /= mag;
		v->y /= mag;
	}
}

Vector2D project(Vector3D point3D) {
	// Simple perspective projection
	Vector2D point2D;
	point2D.x = (point3D.x * scale_factor) / point3D.z;
	point2D.y = (point3D.y * scale_factor) / point3D.z;

	return point2D;
}

Vector2D project_flatten(Vector3D point3D) {
	// Use this function to flatten and rotate the 3D points. Cubes will become planes
	Vector3D rotated_point = vector3d_rotate_y(point3D, mesh_data.rotation.y);// Rotate the point around the cube's rotation angles
	rotated_point.z -= camera_pos.z; // Adjust for camera position

	// Simple perspective projection, project the rotated 3D points to the 2D plane
	Vector2D point2D;
	point2D.x = (rotated_point.x * scale_factor) / point3D.z;
	point2D.y = (rotated_point.y * scale_factor) / point3D.z;

	return point2D;
}


// Vector3D operations ////////////////////////////////////////////////////////////////////////////////////////////////////////////

float vector3d_magnitude(Vector3D v) {
	return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vector3D vector3d_add(Vector3D v1, Vector3D v2) {
	Vector3D result;
	result.x = v1.x + v2.x;
	result.y = v1.y + v2.y;
	result.z = v1.z + v2.z;
	return result;
}

Vector3D vector3d_subtract(Vector3D v1, Vector3D v2) {
	Vector3D result;
	result.x = v1.x - v2.x;
	result.y = v1.y - v2.y;
	result.z = v1.z - v2.z;
	return result;
}

Vector3D vector3d_scale(Vector3D v, float scale_factor) {
	Vector3D result;
	result.x = v.x * scale_factor;
	result.y = v.y * scale_factor;
	result.z = v.z * scale_factor;
	return result;
}

Vector3D vector3d_cross_product(Vector3D v1, Vector3D v2) {
	Vector3D result;
	result.x = v1.y * v2.z - v1.z * v2.y;
	result.y = v1.z * v2.x - v1.x * v2.z;
	result.z = v1.x * v2.y - v1.y * v2.x;
	return result;
}

float vector3d_dot_product(Vector3D v1, Vector3D v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

void normalize_vector3d(Vector3D* v) {
	float mag = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
	if (mag != 0) {
		v->x /= mag;
		v->y /= mag;
		v->z /= mag;
	}
}

Vector3D vector3d_rotate_x(Vector3D v, float angle) {
	Vector3D result;
	result.x = v.x;
	result.y = v.y * cosf(angle) - v.z * sinf(angle);
	result.z = v.y * sinf(angle) + v.z * cosf(angle);
	return result;
}

Vector3D vector3d_rotate_y(Vector3D v, float angle) {
	Vector3D result;
	result.x = v.x * cosf(angle) - v.z * sinf(angle);
	result.y = v.y;
	result.z = v.x * sinf(angle) + v.z * cosf(angle);
	return result;
}

Vector3D vector3d_rotate_z(Vector3D v, float angle) {
	Vector3D result;
	result.x = v.x * cosf(angle) - v.y * sinf(angle);
	result.y = v.x * sinf(angle) + v.y * cosf(angle);
	result.z = v.z;
	return result;
}

// Vector4D operations ///////////////////////////////////////////////////////////////////////////////////////////////////////////

Vector4D convert_from_vector3d(Vector3D v) {
	Vector4D result;
	result.x = v.x;
	result.y = v.y;
	result.z = v.z;
	result.w = 1.0f; // Homogeneous coordinate
	return result;
}

Vector3D convert_to_vector3d(Vector4D v) {
	Vector3D result;
	result.x = v.x;
	result.y = v.y;
	result.z = v.z;
	return result;
}

Vector2D convert_to_vector2d(Vector4D v) {
	Vector2D result;
	result.x = v.x;
	result.y = v.y;
	return result;
}