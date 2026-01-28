#include "light.h"

Light light_data = {
	.direction = { 0.0f, 0.0f, -1.0f },		// Directional light coming from top-left-front
	.intensity = 1.0f						// Full intensity
};

uint32_t calculate_light_intensity(uint32_t base_color, float light_intensity) {
	// Clamp light intensity between 0 and 1
	if (light_intensity < 0.0f) light_intensity = 0.0f;
	if (light_intensity > 1.0f) light_intensity = 1.0f;
	// Extract ARGB components
	uint8_t a = (base_color >> 24) & 0xFF;
	uint8_t r = (base_color >> 16) & 0xFF;
	uint8_t g = (base_color >> 8) & 0xFF;
	uint8_t b = base_color & 0xFF;
	// Apply light intensity to RGB components
	r = (uint8_t)(r * light_intensity);
	g = (uint8_t)(g * light_intensity);
	b = (uint8_t)(b * light_intensity);
	// Recombine ARGB components
	return (a << 24) | (r << 16) | (g << 8) | b;
}