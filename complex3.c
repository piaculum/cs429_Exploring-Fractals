// Student:       Bayouth, Loren    lbayouth@pdx.edu
// Course:        cs429-001, Fall 2026, Dr. David Ely
// Prog. Name:    complex3.c
// Last modified: 08-December-2026
// Desc:          This program will graph three complex-number fractals,
//                colour-coordinated to show speed of divergence.
// Compile using: cc complex3.c -lm -lX11

/* The window is a 3 x 1 grid of square panels (each Pwidth x Wheight):
 *
 *      Mandelbrot  |  Julia   |  Mandelbar
 *
 * Black pixels are where z stays bounded; coloured pixels are where z diverges
 * (the colour shows how quickly).
 *
 * Controls in each panel:
 *    z        : zoom (click the new centre, then click a point on the new radius)
 *    1..9     : multiply iteration count by that number
 *    0        : halve iteration count
 *    space    : finish this panel and move on to the next
 *
 * Flow: Mandelbrot -> click a point to choose the Julia constant c -> Julia ->
 *       Mandelbar -> exit
 *
 * Notes: zooming in on an already-passed panel will redraw in the current panel.
 *        The Julia Set will be drawn so long as 'j' is entered by the user.
 *        The Mandlebar Set will be drawn so long as ' ' is entered by the user.
 *        If the user enters 'q', the program will quit.
 */

#include <complex.h>
#include <math.h>
#include <stdio.h>
#include "FPToolkit.c"

double Pwidth  = 800  ;         // width of one panel
double Wheight = 800  ;         // window height (keep = 2*Wheight)
double Wwidth  = 2400 ;         // window width (keep = 3*Pwidth)

#define MANDELBROT  0
#define JULIA       1
#define MANDELBAR   2
#define NPANELS     3
#define NCOLORS     11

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

// current view of the Mandelbrot panel (used to turn a click into the Julia constant c)
double mxc = -0.75 , myc = 0 , mrad = 1.5 ;


/******************************************************************************
 #                   Supporting Function Declarations
 ******************************************************************************/
void get_rgb(double sf, double *r, double *g, double *b)
{
  int i ;
  double t ;

  for (i = 0; i < NCOLORS-1; ++i) {
    if (sf <= colours[i+1][0]) {
       t = (sf - colours[i][0])/(colours[i+1][0] - colours[i][0]) ;
      *r =  colours[i][1] + t*(colours[i+1][1] - colours[i][1]) ;
      *g =  colours[i][2] + t*(colours[i+1][2] - colours[i][2]) ;
      *b =  colours[i][3] + t*(colours[i+1][3] - colours[i][3]) ;
      return ;
    }
  }
  *r = colours[NCOLORS-1][1] ;  *g = colours[NCOLORS-1][2] ;  *b = colours[NCOLORS-1][3] ;
}


// left edge / bottom edge (in pixels) of a panel
double panel_x0(int panel) { return (panel % 3) * Pwidth ; }


// pixel -> complex plane, for a given panel
double px_to_re(double x, int panel, double xc, double rad)
{
  return (2*rad/Pwidth)*(x - panel_x0(panel) - Pwidth/2) + xc ;
}


double px_to_im(double y, int panel, double yc, double rad)
{
  return (2*rad/Wheight)*(y - Wheight/2) + yc ;
}


// one step of the iteration for each kind of fractal
double complex calc(int panel, double complex z, double complex c, int exp)
{
  double complex zz;

  if (panel == MANDELBAR) { 
    return cpow(conj(z), exp) + c ;
  }
  return z*z + c ;      // else if panel == MANDELBROT or panel == JULIA
}


// draw window panels (and their respective fractals)
void draw_panel(int panel, double complex cfix, double xc, double yc, double rad, int its)
{
  int x, y, k ;
  int xs = panel_x0(panel) ;
  double complex c, z, pt ;
  double r, g, b ;         // red, green, and blue values for drawing
  double sf ;              // scale factor
  double esc = 100;           // escape parameter
  int exp = 0;
  
  for (x = xs; x < xs + Pwidth; ++x) {
    for (y = 0; y < Wheight; ++y) {
      pt = px_to_re(x, panel, xc, rad) + px_to_im(y, panel, yc, rad)*I ;

      if (panel == JULIA) { z = pt ; c = cfix ; }
      else                { z = 0  ; c = pt ;   }

		if (panel == MANDELBAR) {
        while (exp < 2 || exp > 10) {
	       fprintf(stdout, "Enter an integer 2-10 (inclusive): ");
	       scanf("%d", &exp);
		  }
      }

      for (k = 0; k < its; ++k) {
        z = calc(panel, z, c, exp) ;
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
	 G_display_image();  // display image column-by-column; idea from Grant
  }
}


// draw a panel, then let the user zoom / change iterations until space is pressed
int fractal_movie(int panel, double complex cfix, double xc, double yc, double rad)
{
  int key, its = 200 ;
  double p[2] , q[2] ;
  double x1,y1 , x2,y2 ;

  while(1) {

    draw_panel(panel, cfix, xc, yc, rad, its) ;

    key = G_wait_key() ;
	 if (key == 'q') { exit(EXIT_SUCCESS); }
    else if (key == 'z') {       // Zoom mode
      G_wait_click(p) ;         // Zoom centre
										  
		G_rgb(1, 1, 1);
		G_circle(p[0], p[1], 2);    // show zoom centre, credits to Grant (PhD student)
		G_circle(p[0], p[1], Pwidth/4.0);  // show zoom circle, credits to Grant (PhD student)

      x1 = px_to_re(p[0], panel, xc, rad) ;
      y1 = px_to_im(p[1], panel, yc, rad) ;

      G_wait_click(q) ;         // Zoom radius
      x2 = px_to_re(q[0], panel, xc, rad) ;
      y2 = px_to_im(q[1], panel, yc, rad) ;

      rad = sqrt((x1-x2)*(x1-x2) + (y1-y2)*(y1-y2)) ;
      if (rad < 1e-12) { rad = 1e-12 ; }
      xc = x1 ;
      yc = y1 ;

      if (panel == MANDELBROT) {
			mxc = xc ; myc = yc ; mrad = rad ;
		}
    }
    else if (key >= '1' && key <= '9') { its = (key - '0')*its ; }
    else if (key == '0') { its = its/2 ;  if(its < 1) { its = 1 ; } }
	 else { return key; }
  }
}


/******************************************************************************
 #                            Main Function
 ******************************************************************************/
int main()
{
  double pnt[2] ;
  double complex c = 0 ;
  int key ;

  G_init_graphics(Wwidth, Wheight) ;
  G_rgb(0,0,0) ;
  G_clear() ;

  key = fractal_movie(MANDELBROT, 0, mxc, myc, mrad) ;

  // pick the Julia constant by clicking a point
  while (key == 'j') {
     G_wait_click(pnt) ;
     c = px_to_re(pnt[0], MANDELBROT, mxc, mrad) 
	      + px_to_im(pnt[1], MANDELBROT, myc, mrad)*I ;
     fprintf(stderr, "Julia c = %lf + %lfi\n", creal(c), cimag(c)) ;
     key = fractal_movie(JULIA, c, 0.0, 0.0, 2.0) ;
  }

  while (key == ' ') {
     key = fractal_movie(MANDELBAR, 0, -0.3, 0.0, 2.0) ;
  }
  return 0 ;
}
