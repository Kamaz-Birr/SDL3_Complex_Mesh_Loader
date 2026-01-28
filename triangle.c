#include "triangle.h"
#include "display.h"
#include "mesh.h"

void int_swap(int* a, int* b) {
	int tmp = *a;
	*a = *b;
	*b = tmp;
}

// Draw a filled triangle with a flat bottom
void fill_flat_bottom_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
	////////////////////////////////////////////////////////////////////////////////////////////////
	// 
	// 					(x0,y0)
	//					  /	\
	//                   /   \
	//                  /     \
	//                 /       \
	//                /         \
	//            (x1,y1)-----(x2,y2)
	//
	////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Find the two slopes (the two triangle legs)
	float inverse_slope1 = (float)(x1 - x0) / (float)(y1 - y0);
	float inverse_slope2 = (float)(x2 - x0) / (float)(y2 - y0);

	// Start x_start and x_end from the top vertex (x0, y0)
	float x_start = (float)x0;
	float x_end = (float)x0;

	// Loop all scan lines from top to bottom
	for (int y = y0; y <= y2; y++) {
		// Draw a horizontal line from x_start to x_end
		draw_line_DDA((int)x_start, y, (int)x_end, y, color);

		// Increment x_start and x_end by their respective slopes
		x_start += inverse_slope1;
		x_end += inverse_slope2;
	}
}

// Draw a filled triangle with a flat top
void fill_flat_top_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
	////////////////////////////////////////////////////////////////////////////////////////////////
	// 
	//            (x0,y0)-----(x1,y1)
	//               \_           \
	//                  \_         \
	//                     \_       \
	//                        \_     \
	//                           \_   \
	//                              \_ \
	//                                  \
	//                               (x2,y2)
	//
	////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Find the two slopes (the two triangle legs)
	float inverse_slope1 = (float)(x2 - x0) / (float)(y2 - y0);
	float inverse_slope2 = (float)(x2 - x1) / (float)(y2 - y1);

	// Start x_start and x_end from the bottom vertex (x2, y2)
	float x_start = (float)x2;
	float x_end = (float)x2;

	// Loop all scan lines from bottom to top
	for (int y = y2; y >= y0; y--) {
		// Draw a horizontal line from x_start to x_end
		draw_line_DDA((int)x_start, y, (int)x_end, y, color);

		// Decrement x_start and x_end by their respective slopes
		x_start -= inverse_slope1;
		x_end -= inverse_slope2;
	}
}

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, int argc, ...) {

	////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw a filled triangle with the flat-top/flat-bottom method
	// We split the original triangle in two, half flat-bottom and half flat-top
	////////////////////////////////////////////////////////////////////////////////////////////////
	//
	//					(x0,y0)
	//					  /	\
	//                   /   \
	//                  /     \   ---> Flat-bottom triangle
	//                 /       \
	//                /         \
	//            (x1,y1)-----(mx,my)
	//               \_           \
	//                  \_         \
	//                     \_       \   ---> Flat-top triangle
	//                        \_     \
	//                           \_   \
	//                              \_ \
	//                                  \
	//                               (x2,y2)
	//
	////////////////////////////////////////////////////////////////////////////////////////////////

	/* Varargs handling:
	   - argc == 1 : caller supplied a uint32_t color (read from varargs)
	   - otherwise  : use fallback color (white)
	*/
	uint32_t color = mesh_data.faces[0].color; // default to first triangle face color
	if (argc == 1) {
		va_list ap;
		va_start(ap, argc);
		color = (uint32_t)va_arg(ap, unsigned int); // promote uint32_t to unsigned int in varargs
		va_end(ap);
	}

	// Sort the vertices by ascending y-coordinates. (y0 < y1 < y2)
	if (y0 > y1) {
		int_swap(&y0, &y1);
		int_swap(&x0, &x1);
	}
	if (y1 > y2) {
		int_swap(&y1, &y2);
		int_swap(&x1, &x2);
	}
	if (y0 > y1) {
		int_swap(&y0, &y1);
		int_swap(&x0, &x1);
	}

	if(y1 == y2) {
		// Handle the case of a flat-bottom triangle
		fill_flat_bottom_triangle(x0, y0, x1, y1, x2, y2, color);
		return;
	}
	else if (y0 == y1) {
		// Handle the case of a flat-top triangle
		fill_flat_top_triangle(x0, y0, x1, y1, x2, y2, color);
		return;
	}
	else {
		// Calculate vertices (mx,my) using the Similar Triangles method
		int my = y1;
		int mx = (int)(((float)((x2 - x0) * (y1 - y0)) / (float)(y2 - y0)) + (float)x0);

		// Draw flat bottom triangle
		fill_flat_bottom_triangle(x0, y0, x1, y1, mx, my, color);
		// Draw flat top triangle
		fill_flat_top_triangle(x1, y1, mx, my, x2, y2, color);
	}
}