#pragma once

extern float scale_factor;

typedef struct {
	float x;
	float y;
} Vector2D;

typedef struct {
	float x;
	float y;
	float z;
} Vector3D;

typedef struct {
	float x, y, z, w;
} Vector4D;

Vector3D camera_pos;

// Vector2D operations
float vector2d_magnitude(Vector2D v);
// TODO: vector2d_add, vector2d_subtract, vector2d_multiply, vector2d_scale, etc.
Vector2D vector2d_add(Vector2D v1, Vector2D v2);
Vector2D vector2d_subtract(Vector2D v1, Vector2D v2);
Vector2D vector2d_scale(Vector2D v, float scale_factor);
float vector2d_dot_product(Vector2D v1, Vector2D v2);
void normalize_vector2d(Vector2D* v);
Vector2D project(Vector3D point3D);
Vector2D project_flatten(Vector3D point3D);

// Vector3D operations
float vector3d_magnitude(Vector3D v);
// TODO: vector3d_add, vector3d_subtract, vector3d_multiply, vector3d_scale, etc.
Vector3D vector3d_add(Vector3D v1, Vector3D v2);
Vector3D vector3d_subtract(Vector3D v1, Vector3D v2);
Vector3D vector3d_scale(Vector3D v, float scale_factor);
Vector3D vector3d_cross_product(Vector3D v1, Vector3D v2);
float vector3d_dot_product(Vector3D v1, Vector3D v2);
void normalize_vector3d(Vector3D* v);
Vector3D vector3d_rotate_x(Vector3D v, float angle);
Vector3D vector3d_rotate_y(Vector3D v, float angle);
Vector3D vector3d_rotate_z(Vector3D v, float angle);

// Vector4D operations
Vector4D convert_from_vector3d(Vector3D v);
Vector3D convert_to_vector3d(Vector4D v);
Vector2D convert_to_vector2d(Vector4D v);