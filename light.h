#pragma once

#include <stdint.h>

#include "vector.h"

typedef struct {
	Vector3D direction;
	float intensity;
} Light;

extern Light light_data;

uint32_t calculate_light_intensity(uint32_t base_color, float light_intensity);
