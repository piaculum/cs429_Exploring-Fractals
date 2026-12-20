// Student:       Bayouth, Loren    lbayouth@pdx.edu
// Course:        cs429-001, Fall 2026, Dr. David Ely
// Prog. Name:    pi_complex.c
// Last modified: 08-December-2026
// Desc:          This program will graph the complex-number fractal pi^z + c,
//                colour-coordinated to show speed of divergence.
// Compile using: cc pi_complex.c -lm -lX11

/*
 * Black pixels are where z stays bounded; coloured pixels are where z diverges
 * (the colour shows how quickly).
 *
 * Controls in each panel:
 *    z        : zoom (click the new centre, then click a point on the new radius)
 *    1..9     : multiply iteration count by that number
 *    0        : halve iteration count
 *    space    : finish this panel and move on to the next
 *
 * Note: zooming in on an already-passed panel will redraw in the current panel.
 */

#include <complex.h>
#include <math.h>
#include <stdio.h>
#include "FPToolkit.c"

#define PI_EXP  0
#define NCOLORS 11

double Wwidth  = 1000 ;
double Wheight = 1000 ;

double colours[NCOLORS][4] = {
  {0.00, 0.00, 0.02, 0.25},   // dark navy
  {0.20, 0.02, 0.06, 0.55},   // dark royal blue
  {0.34, 0.15, 0.10, 0.85},   // blue-violet
  {0.46, 0.85, 0.10, 0.95},   // magenta
  {0.54, 0.45, 0.03, 0.40},   // dark plum
  {0.61, 0.95, 0.10, 0.10},   // red
  {0.70, 1.00, 0.55, 0.00},   // orange
  {0.79, 1.00, 0.95, 0.20},   // yellow
  {0.88, 0.10, 0.90, 0.60},   // green/teal
  {0.95, 0.15, 0.45, 1.00},   // cyan-blue
  {1.00, 0.03, 0.10, 0.55}    // deep blue edge
};


/******************************************************************************
 #                   Supporting Function Declarations
 ******************************************************************************/
void get_rgb(double sf, double *r, double *g, double *b)
{
  int i ;
  double t ;

  for (i = 0; i < NCOLORS - 1; ++i) {
    if (sf <= colours[i+1][0]) {
       t = (sf - colours[i][0])/(colours[i+1][0] - colours[i][0]) ;
      *r = colours[i][1] + t*(colours[i+1][1] - colours[i][1]) ;
      *g = colours[i][2] + t*(colours[i+1][2] - colours[i][2]) ;
      *b = colours[i][3] + t*(colours[i+1][3] - colours[i][3]) ;
      return ;
    }
  }
  *r = colours[NCOLORS-1][1] ;
  *g = colours[NCOLORS-1][2] ;
  *b = colours[NCOLORS-1][3] ;
}


// pixel -> complex plane, for a given panel
double px_to_re(double x, double xc, double rad)
{
  return (2*rad/Wwidth)*(x - Wwidth/2) + xc ;
}


double px_to_im(double y, double yc, double rad)
{
  return (2*rad/Wheight)*(y - Wheight/2) + yc ;
}


// draw window panels (and their respective fractals)
void draw_panel(double complex cfix, double xc, double yc, double rad, int its)
{
  int x, y, k ;
  double complex c, z ;
  double vx, vy ;
  double r, g, b ;         // red, green, and blue values for drawing
  double sf ;              // scale factor
  double esc = 50;         // escape parameter
  
  for (x = 0; x < Wwidth; ++x) {
    for (y = 0; y < Wheight; ++y) {
 
		 z = 0 + 0*I;
		 vx = (4/Wwidth)*(x - Wwidth/2) ;
		 vy = (4/Wheight)*(y - Wheight/2) ;
		 c = px_to_re(x, xc, rad) + px_to_im(y, yc, rad)*I ;

      for (k = 0; k < its; ++k) {
        z = cpow(M_PI,z) + c ;
		  if (cabs(z) >= esc) { break ; }   // diverged
      }
      if (k >= its) {            // did not diverge
        r = 0 ; g = 0 ; b = 0 ;
      }
		else {
        sf = log(1.0 + k) / log(1.0 + its) ;
        get_rgb(sf, &r, &g, &b) ;
      }
      G_rgb(r,g,b) ;
      G_point(x,y) ;
    }
	 G_display_image();  // display image column-by-column
  }
}


// draw a panel, then let the user zoom / change iterations until space is pressed
void fractal_movie(int panel, double complex cfix, double xc, double yc, double rad)
{
  int key , its = 200 ;
  double p[2] , q[2] ;
  double x1,y1 , x2,y2 ;

  while(1) {

    draw_panel(cfix, xc, yc, rad, its) ;

    key = G_wait_key() ;
    if (key == 'q') { exit(EXIT_SUCCESS) ; }
    else if(key == 'z') {       // Zoom mode
      G_wait_click(p) ;         // Zoom centre
										  
		G_rgb(1, 1, 1);
		G_circle(p[0], p[1], 2);    // show zoom centre, credits to Grant (PhD student)
		G_circle(p[0], p[1], Wwidth/4.0);  // show zoom circle, credits to Grant (PhD student)

      x1 = px_to_re(p[0], xc, rad) ;
      y1 = px_to_im(p[1], yc, rad) ;

      G_wait_click(q) ;         // Zoom radius
      x2 = px_to_re(q[0], xc, rad) ;
      y2 = px_to_im(q[1], yc, rad) ;

      rad = sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2)) ;
      if (rad < 1e-12) { rad = 1e-12 ; }
      xc = x1 ;
      yc = y1 ;

    }
    else if (key >= '1' && key <= '9') { its = (key - '0')*its ; }
    else if (key == '0') { 
		 its = its/2 ;
		 if (its < 1) { its = 1 ; } }
  }
}


/******************************************************************************
 #                            Main Function
 ******************************************************************************/
int main()
{
  double pnt[2] ;
  double complex c = 0 ;

  G_init_graphics(Wwidth, Wheight) ;
  G_rgb(0,0,0) ;
  G_clear() ;

  fractal_movie(PI_EXP, 0, 0.0, 0.0, 3.5) ;
  
  return 0 ;
}
