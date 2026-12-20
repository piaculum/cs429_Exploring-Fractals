// Student:       Bayouth, Loren    lbayouth@pdx.edu
// Course:        cs429-001, Fall 2026, Dr. David Ely
// Prog. Name:    leaf_clover.c
// Last modified: 10-December-2026
// Desc:          This program will create and colour a Barnsley Fern using an
//                IFS. Background 'clovers' and white lines (both IFS) are also
//                generated for artistic enhancement.
// Compile using: cc leaf_clover.c -lm -lX11

#include "FPToolkit.c"
#include <math.h>

#define WINDOW  1000
#define KMAX 1000000
#define NCOLOURS   6
#define FERN       0
#define CLOVER     1
#define DEG 180.0/M_PI

double x = 0, y = 0;    // point
double mama_deg = atan2(100, 27);
double r = 0;      // rule
double s = 0.85;    // scale

double colours[NCOLOURS][3] = { 
   {0.30, 0.82, 0.98},   // cyan
   {0.35, 0.58, 0.95},   // sky/royal blue
   {0.66, 0.54, 0.95},   // violet
   {0.90, 0.58, 0.88},   // orchid
   {0.99, 0.64, 0.74},   // pink
   {1.00, 0.82, 0.68}    // peach
};


/******************************************************************************
 #                   Supporting Function Declarations
 ******************************************************************************/
void get_rgb(double t)
{
   if (t < 0) t = 0;
   if (t > 1) t = 1;
   double p = t*(NCOLOURS-1);
   int i = (int)p;
   if (i >= NCOLOURS-1) i = NCOLOURS-2;
   double f = p - i;
   G_rgb(colours[i][0] + f*(colours[i+1][0]-colours[i][0]),
         colours[i][1] + f*(colours[i+1][1]-colours[i][1]),
         colours[i][2] + f*(colours[i+1][2]-colours[i][2]));
}

void translate(double dx, double dy)
{
	x += dx;
	y += dy;
	return;
}

void scale(double sx, double sy)
{
	x *= sx;
	y *= sy;
	return;
}

void rotate(double deg)
{
	double rad, t, co, si;
	rad = deg*(M_PI/180.0);
	co = cos(rad);
	si = sin(rad);
	
	t = co*x - si*y;   // calculate new x & store in temporary variable
	y = si*x + co*y;   // calculate new y & update old y to new y
	x = t;           // update old x to new x

	return;
}

void foliage(int mode, int cmove_x, int cmove_y) 
{
	x = 0;  y = 0;
	for (int k = 0; k < KMAX; ++k) {
		r = drand48();
		if (r >= 0.85) {   // draw the first right-leaf 
			scale(0.30, -0.30);
			rotate(90*DEG);
			translate(0.00, 0.44);
			G_rgb(0.99, 0.62, 0.72);  // pink
		}
		else if (r >= 0.7) {   // draw the first left-leaf
			scale(0.34, 0.34); 
			rotate(45*DEG);
			translate(0.00, 1.60);
			G_rgb(0.62, 0.50, 0.95);  // violet
		}
		else if (r >= 0.16) {   // draw the main leaves
			scale(s, s);
			if (mode == FERN) { rotate(atan2(-4.0, 85.0) * DEG); }
			else { rotate(mama_deg*DEG); }
			translate(0.00, 1.60);
			get_rgb(y/10.0);
		}
		else if (r < 0.16) {   // draw the stem
			scale(0, 0.16);
			G_rgb(0.40, 0.72, 0.98);  // sky blue
		}
		if (mode == FERN) {
			G_point(WINDOW*x/10.0 + WINDOW/2.0, WINDOW*y/10.0);
		}
		else {
			G_point(WINDOW*x/10.0 + WINDOW/2.0 + cmove_x, WINDOW*y/10.0 + cmove_y);
		}
	}
}

/******************************************************************************
 #                            Main Function
 ******************************************************************************/
int main()
{
   G_init_graphics(WINDOW, WINDOW);     // initiate drawing window
   G_rgb (0.0, 0.0, 0.0) ; G_clear();   // set colour to black

	// draw background
	for (int k = 0; k < KMAX; ++k) {
		r = floor(4*drand48());
		if (r == 0) { 
			translate(-0.5, 0);
			scale(s, s);
			rotate(atan2(31,24));
		   scale(-1,1);	
			translate(0.5, 0.04);
			G_rgb(0.99, 0.99, 0.99); 
		}
		else if (r == 1) { 
			translate(-0.5, 0);
			scale(0.85, 0.85); 
			rotate(atan2(48,100));
			translate(0.5, 1.6);
			G_rgb(1, 1, 1);
		}
		else if (r == 2) {
			translate(-0.5, 0);
			scale(s, s);
			rotate(mama_deg);
			translate(0.5, 0.16);
			G_rgb(0.90, 0.90, 1.00);
		}
		else if (r == 3) {
			scale(0.00000001, 0.16);
			G_rgb(0.85, 0.85, 0.85); 
		}
		G_point(WINDOW*x/10, WINDOW*y/10);	
	}

	foliage(FERN, 0, 0);
	foliage(CLOVER, -250,  50);
	foliage(CLOVER, -250, 750);
	foliage(CLOVER,  400,  50);
	foliage(CLOVER,  400, 750);

	G_wait_key();
	return 0;
}
