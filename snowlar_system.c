// Student:       Bayouth, Loren    lbayouth@pdx.edu
// Course:        cs429-001, Fall 2026, Dr. David Ely
// Prog. Name:    snowlar_sytem.c
// Last modified: 20-December-2026
// Desc:          This program will create a model solar system containing
//                Koch Snowflakes using a recursive algorithm.
// Compile using: cc snowlar-system.c -lm -lX11

#include "FPToolkit.c"
#include <math.h>
#include <stdlib.h>

#define width  1500       // display window width
#define height 1500       // display window height
#define SUNR    180       // radius of the sun, in pixels
#define NSTAR   200       // number of stars
#define NSPOT    12       // number of spots per astral body
#define NBODY     5       // number of major astral bodies (sun + 4 planets)
#define NTRAIL    8       // snowflakes in the trail (along planet 3's orbit)
#define TRAIL_STEP 0.15   // angular gap between flakes in trail, in radians
#define FLAKE_R      30   // circumradius of the first flake, in pixels
#define FLAKE_DEPTH   3   // koch curve recursion depth
#define FLAKE_PNTS  500	  // number of points in each koch snowflake; will 
								  // need to be increased if FLAKE_DEPTH increases

double X[FLAKE_PNTS], Y[FLAKE_PNTS];  // point arrays for drawing koch snowflakes

typedef struct Body { 
	double x, y, z, r;     // xyz cordinates and radius, in pixels
	double red, grn, blu;  // rgb values
	int id;                // planet id (sun = 0)
} Body;          // Major Astral Bodies


/******************************************************************************
 #                   Supporting Function Declarations
 ******************************************************************************/
// Name+Args: koch(double, double, double, double, int, int )
// Desc:      This function will recusively call itself to create a Koch Curve.
// Input:     none
// Output:    none 
// Return:    integer n or integer ++n, representing the number of points in
//            the newly created Koch Curve.
int koch(double x0, double y0, double x1, double y1, int depth, int n)
{
   if (depth == 0) {
		X[n] = x0;
		Y[n] = y0;
		return ++n;
	}
   
   double dx = x1 - x0, dy = y1 - y0; 
   double mid_x = (x0 + x1)/2, mid_y = (y0 + y1)/2;
   double x_1third = x0 + dx/3, y_1third = y0 + dy/3;
   double x_2third = x1 - dx/3, y_2third = y1 - dy/3;
   double sf = sqrt(3)/6;
   double x2 = mid_x - sf*dy, y2 = mid_y + sf*dx;
   
   n = koch(x0, y0, x_1third, y_1third, depth - 1, n);
   n = koch(x_1third, y_1third, x2, y2, depth - 1, n); 
   n = koch(x2, y2, x_2third, y_2third, depth - 1, n); 
   n = koch(x_2third, y_2third, x1, y1, depth - 1, n); 

	return n;
}


// Name+Args: snowflake(double, double, double, double, int, )
// Desc:      This function will create a Koch Snowflake of circumradius cs 
//            centred at (cx, cy) by calling koch(...) three times and rotating
//            the output of the second and third calls by rot. Vertices (ie,
//            points) are stored in arrays in clockwise-order.
// Input:     none
// Output:    none 
// Return:    none (void) 
void snowflake(double cx, double cy, double cs, double rot, int depth)
{
   double x[3], y[3];
   int i, n = 0;
   for (i  = 0; i < 3; ++i) {
      double a = rot - i*2*M_PI/3;
      x[i] = cx + cs*cos(a);
      y[i] = cy + cs*sin(a);
   }
   for (i = 0; i < 3; ++i) {
      n = koch(x[i], y[i], x[(i+1)%3], y[(i+1)%3], depth, n);
	}
   G_fill_polygon(X, Y, n);
   G_rgb(0.85, 0.95, 1);
	G_polygon(X, Y, n);
	for (i = 0; i < n; ++i) {
		X[i] = cx + 0.5*(X[i] - cx);
		Y[i] = cy + 0.5*(Y[i] - cy);
	}
   G_rgb(1, 1, 1);
	G_polygon(X, Y, n);
}


// Name+Args: draw_trail(double, double, double, double, int, )
// Desc:      This function will create a trail of Koch Snowflakes by calling 
//            snowflake(...) and filling in the generated polygon with a colour
//            based on the distance each flake is from the start of the trail.
//            If front == 0 (z <= 0), flakes are drawn behind the sun; 
//            if front == 1 (z > 0), flakes are drawn in front of the sun. 
// Input:     none
// Output:    none 
// Return:    none (void) 
void draw_trail(double half, double R3, double th3, double rot, int front)
{
	double th, z;
	double fade, cs;

   for (int k = 1; k <= NTRAIL; k++) {
      th = th3 - k*TRAIL_STEP;        // "behind" = smaller angle
      z  = R3*sin(th);
      if ((z > 0) != front) continue;

      fade = 1.0 - (double)k/(NTRAIL+1);   // 1 -> 0 down the trail
      cs   = FLAKE_R * fade * (1 + z/1000.0);  // smaller + same depth scaling as planets
		fade = fade*1.25;
      
		G_rgb(0.85*fade, 0.95*fade, 1.0*fade);       // icy blue, dimmer further back
      snowflake(half + R3*cos(th), half, cs, rot + k*0.4, FLAKE_DEPTH);
   }
}


/******************************************************************************
 #                            Main Function
 ******************************************************************************/
int main()
{
   double half = width/2.0;      // half of the image-screen's width
   int i, j, k;                  // for-loop counters
	int count = 0;
	char fname[200];
   
	// barycenter orbit settings around the sun
   double RBC   = 450;             // barycenter's orbit radius around the sun
   double alpha = 45*(M_PI/180.0); // 45 degree slant of the sun orbit on screen
   double tilt  = 0.3;             // how "open" the ellipses look (0 = flat line)
   double thBC  = 0;               // barycenter angle around the sun
   double phi   = 0;               // planets' angle around the barycenter

   // twin-planet masses and sizes
   double m1  = 2, m2 = 1;         // masses for planet 1 and 2
   double r0  = 45;                // base radius of twin-planets
   double r1  = r0 * cbrt(m1);     // base radius of planet 1
   double r2  = r0 * cbrt(m2);     // base radius of planet 2

   // third planet (standard flat orbit)
   double R3  = 645;               // orbit radius of planet 3 around the sun
   double r3  = 38;                // base radius of planet 3
   double th3 = 0;                 // planet 3's  angle around the sun
   double flakeRot = 0;   // spin angle of the snowflakes

   // fourth planet (vertical orbit, x never changes)
   double R4  = 555;               // orbit radius of planet 4 around the sun
   double r4  = 68;                // base radius of planet 4
   double th4 = 90*(M_PI/180.0);   // planet 4's angle around the sun

   // twin-planet separation relative to planet size
   double gap = 2.0;               // gap ratio bewteen planets
   double D   = gap * (r1 + r2);
   double d1  = D * m2/(m1+m2);
   double d2  = D * m1/(m1+m2);

   // masses (same scale as m1, m2: mass = (radius/r0)^3)
   double mass[NBODY];
   mass[0] = pow(SUNR/r0, 3);   // sun
   mass[1] = 2;                // twin A (i.e., first planet)
   mass[2] = 1;                // twin B (i.e., second planet)
   mass[3] = pow(r3/r0, 3);     // third planet
   mass[4] = pow(r4/r0, 3);     // fourth planet

   // spin (heavier bodies spin slower: rate = SPIN_C / cbrt(mass) )
   double SPIN_C = 0.02 * cbrt(mass[0]);   // spin constant
   double spin[NBODY], spinRate[NBODY];    // current spin speeds & spin rates
	double roll[NBODY];    // current axis lean per body, in degrees (xy-plane)
	double pitch[NBODY];   // current body tilt toward/away from viewer (z-plane)
	double rollDeg[NBODY]  = {  0, 23.5, -15,  60, 100 };  // constant leans
	double pitchDeg[NBODY] = {  0, 20,    10, -30,  35 };  // constant pitches

	for (i = 0; i < NBODY; i++) {
		roll[i]  = rollDeg[i]  * M_PI/180.0;
		pitch[i] = pitchDeg[i] * M_PI/180.0;
	}
   for (i = 0; i < NBODY; i++) {
      spin[i]     = 0;                        // starting spin speed
      spinRate[i] = SPIN_C / cbrt(mass[i]);   // body's spin rate
   }

   // surface spots (size is relative to the body's current radius)
   double slon[NBODY][NSPOT], slat[NBODY][NSPOT], ssz[NBODY][NSPOT];
   Body b[NBODY];

   // generate random star locations
   double sx[NSTAR], sy[NSTAR], sb[NSTAR];   // star x, y, brightness
   srand(time(NULL));
   for (i = 0; i < NSTAR; i++) {
      sx[i] = rand() % width;
      sy[i] = rand() % height;
      sb[i] = 0.3 + 0.7*(rand() / (double)RAND_MAX);   // 0.3 to 1.0
   }
   for (i = 0; i < NBODY; i++) {
      for (k = 0; k < NSPOT; k++) {
         slon[i][k] = 2*M_PI*(rand() / (double)RAND_MAX);      // longitude
         slat[i][k] = -1.0 + 2.0*(rand() / (double)RAND_MAX);  // latitude, about -57 to +57 degrees
         ssz[i][k]  = 0.07 + 0.09*(rand() / (double)RAND_MAX); // spot size / body radius
      }
   }

	// draw solar system
   G_init_graphics(width, height);
   do
   {
      G_rgb(0, 0, 0);  G_clear();  // reset screen
      
		// draw stars as koch snowflakes
      for (i = 0; i < NSTAR; i++) {
         G_rgb(sb[i], sb[i], sb[i]);
         snowflake(sx[i], sy[i], 2 + 4*sb[i], flakeRot + i, 1);
      }

      draw_trail(half, R3, th3, flakeRot, 0);   // flakes behind the sun's plane
      
		// barycenter: build the ellipse, then rotate it by alpha
      double u   = RBC*cos(thBC);
      double v   = tilt*RBC*sin(thBC);
      double xBC = half + u*cos(alpha) - v*sin(alpha);
      double yBC = half + u*sin(alpha) + v*cos(alpha);
      double zBC = RBC*sin(thBC);          // + = toward viewer

      // twin-planets orbit each other (via barycenter)
      double xOrbit = cos(phi);
      double yOrbit = tilt*sin(phi);
      double zOrbit = sin(phi);

      // sun, x fixed & y fixed
      b[0] = (Body){ half, half, 0, SUNR, 0.99, 0.86, 0.13, 0 };

      // twin-planets: angled orbit around the sun, x changes & y changes
      b[1] = (Body){ xBC + d1*xOrbit, yBC + d1*yOrbit, zBC + d1*zOrbit,
			            0, 0.75, 0.25, 0.25, 1 };
      b[2] = (Body){ xBC - d2*xOrbit, yBC - d2*yOrbit, zBC - d2*zOrbit,
			            0, 0.00, 0.75, 0.50, 2 };

      // third planet: flat orbit around the sun, x changes & y fixed
      b[3] = (Body){ half + R3*cos(th3), half, R3*sin(th3), 0, 0.00, 0.50, 0.75, 3 };

      // fourth planet: vertical orbit, x fixed & y changes
      b[4] = (Body){ half, half + R4*cos(th4), R4*sin(th4), 0, 0.30, 0, 0.43, 4 };

      // planet size by depth (nearer = bigger)
      b[1].r = r1 * (1 + b[1].z/1000.0);
      b[2].r = r2 * (1 + b[2].z/1000.0);
      b[3].r = r3 * (1 + b[3].z/1000.0);
      b[4].r = r4 * (1 + b[4].z/1000.0);

      // sort planets back to front (smallest z first)
      for (i = 0; i < NBODY-1; i++)
         for (j = 0; j < NBODY-1-i; j++)
            if (b[j].z > b[j+1].z) { Body t = b[j]; b[j] = b[j+1]; b[j+1] = t; }

      // draw astral bodies (except distant stars)
      for (i = 0; i < NBODY; i++) {
         int id = b[i].id;
         G_rgb(b[i].red, b[i].grn, b[i].blu);
         G_fill_circle(b[i].x, b[i].y, b[i].r);
         draw_trail(half, R3, th3, flakeRot, 1);   // flakes in front of everything
         
			// spots: the sun's are orange, planets get a darker shade of their own color
         if (id == 0) { G_rgb(0.99, 0.65, 0); }
         else         { G_rgb(b[i].red*0.7, b[i].grn*0.7, b[i].blu*0.7); }

			for (k = 0; k < NSPOT; k++) {
				double a = slon[id][k] + spin[id];

				// point on a unit sphere, spinning about its own vertical axis
				double x = cos(slat[id][k]) * sin(a);
				double y = sin(slat[id][k]);
				double z = cos(slat[id][k]) * cos(a);       // + = facing viewer

				// tip the axis toward/away from the viewer (pitch)
				double y_tip = y*cos(pitch[id]) - z*sin(pitch[id]);
				double z_tip = y*sin(pitch[id]) + z*cos(pitch[id]);

				// lean the axis in the screen plane (roll)
				double x_roll = x*cos(roll[id]) - y_tip*sin(roll[id]);
				double y_roll = x*sin(roll[id]) + y_tip*cos(roll[id]);

				if (z_tip > 0) {
					G_fill_circle(b[i].x + b[i].r*x_roll, b[i].y + b[i].r*y_roll, 
							ssz[id][k] * b[i].r * z_tip);   // spots shrink near the edge
				}
			}
      }

		// calculate planet orbital angels
      thBC  += 0.05;     // slow: twin-planets orbits the sun
      phi   += 0.20;     // fast: twin-planets orbit each other
      th3   += 0.03;     // third planet orbits the sun
      th4   += 0.06;     // fourth planet orbits the sun
		flakeRot += 0.05;  // snowflake rotation

      // calculate individual astral body spins proportional to mass
      for (i = 0; i < NBODY; i++) {
			spin[i] += spinRate[i];
		}

		// create .bmp image files for movie
		/*
		sprintf(fname, "solar%04d.bmp",count) ;
      G_save_to_bmp_file(fname) ;
      ++count;*/

   } while (G_wait_key() != 'q');

   return 0;
}
