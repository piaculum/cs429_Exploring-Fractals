// Student:       Bayouth, Loren    lbayouth@pdx.edu
// Course:        cs429-001, Fall 2026, Dr. David Ely
// Prog. Name:    wireframe_d20.c
// Last modified: 08-December-2026
// Desc:          Using the wireframe skeleton outline from Dr. David Ely, this
//                program will a three-dimensional regular icosahedron whose
//                faces are each a Sierpinski Triangle (made via an L-system).
// Compile using: cc wireframe.c -lm -lX11

#include "FPToolkit.c"

#define M 70000
#define DEPTH 5 
#define BUF_SIZE 100
#define MAX_RULE_NUM 3
#define ZOOM_FAC 1.05
#define ZOOM_MIN  0.1
#define ZOOM_MAX 20.0

typedef struct Production
{
   char var;               // holds "left-part" of production rule (before ->)
   char axiom[BUF_SIZE];   // holds starting variable
   char rule[BUF_SIZE];    // holds "right-part" of production rule (after ->)
} Production;

char u[1000000];
char v[1000000];
double Wsize = 1000  ; // window size ... choose 600 for repl
double X[M],Y[M],Z[M] ;
double Xplot[M],Yplot[M] ;
double CR[M], CG[M], CB[M] ;            // color of each stored point
double r = 1, g = 1, b = 1;   // current colors
int N = 0 ;
double zoom = 1.0;
Production prd[10];

/******************************************************************************
 #                   Supporting Function Declarations
 ******************************************************************************/
int save_line(double xs, double ys, double zs,
	      double xe, double ye, double ze)
{
  // about to add items at slots N and N+1 :
  if (N+1 >= M) {
    //printf("full\n") ;
    return 0 ;
  }
  
  X[N] = xs ; Y[N] = ys ; Z[N] = zs ; 
  CR[N] = r ; CG[N] = g ; CB[N] = b ; N++ ;

  X[N] = xe ; Y[N] = ye ; Z[N] = ze ;
  CR[N] = r ; CG[N] = g ; CB[N] = b ; N++ ;

  return 1 ;
}


void str_interp(const double a[3], const double b[3], const double c[3], int depth)
{
   double turn_angle = 120*(M_PI/180);   // turn angle for the Sierpinski L-system
   double curr_angle = 0;              // current angle, measured from e1 toward e2
   double e1[3], e2[3], ac[3];
   double pos[3], nxt[3];
   double len, dot, step;
   int i, k;

   // e1: unit vector along a -> b
   len = 0;
   for (k = 0; k < 3; k++) { e1[k] = b[k] - a[k]; len += e1[k]*e1[k]; }
   len = sqrt(len);
   for (k = 0; k < 3; k++) e1[k] /= len;

   // e2: unit vector in the triangle's plane, perpendicular to e1,
   //     pointing AWAY from c (so a right turn, i.e. negative turn_angle, heads toward c)
   dot = 0;
   for (k = 0; k < 3; k++) {
		ac[k] = c[k] - a[k];
		dot += ac[k]*e1[k];
	}
   double len2 = 0;
   for (k = 0; k < 3; k++) {
		e2[k] = -(ac[k] - dot*e1[k]);
		len2 += e2[k]*e2[k];
	}
   len2 = sqrt(len2);
   for (k = 0; k < 3; k++) {
		e2[k] /= len2;
	}

   step = len / (double)(1 << depth);
   for (k = 0; k < 3; k++) {
		pos[k] = a[k];
	}

   i = 0;
   while (u[i] != '\n' && u[i] != '\0')
   {
      switch (u[i]) {
         case 'F':
         case 'f':
            for (k = 0; k < 3; k++) {
               nxt[k] = pos[k] + step*(cos(curr_angle)*e1[k] + sin(curr_angle)*e2[k]);
            }
            save_line(pos[0], pos[1], pos[2], nxt[0], nxt[1], nxt[2]);
            for (k = 0; k < 3; k++) {
					pos[k] = nxt[k];
				}
            break;
         case '+':
            curr_angle += turn_angle;
            break;
         case '-':
            curr_angle -= turn_angle;
            break;
         default:
            fprintf(stderr, "%c is not a valid command. Ending program...\n", u[i]);
            exit(EXIT_FAILURE);
      }
      ++i;
   }
}


void sierpinski_rules(void) {
   int rule_num = 0;
   
   // Rule #0 (i.e., define starting conditions)
   strcpy(prd[rule_num].axiom, "F-f-f");
   ++rule_num;
   
   // Rule #1  -  F -> F-f+F+f-F
   prd[rule_num].var = 'F';
   strcpy(prd[rule_num].rule, "F-f+F+f-F");
   ++rule_num;
   
   // Rule #2  -  f -> ff
   prd[rule_num].var = 'f';
   strcpy(prd[rule_num].rule, "ff");
   ++rule_num;
}

int rule_finder(int indx)
{
   int rule_num;
   
   for(rule_num = 1; rule_num < MAX_RULE_NUM; rule_num++) {
      if (u[indx] == prd[rule_num].var) {
         return rule_num;
      }
   }
   return -1;
}

void string_builder(void)
{ 
   int rule_num = -1;
   int indx_v = 0;
   int indx_u = 0;
   int i = 0;
   
   strcpy(u, prd[0].axiom);
   while (i < DEPTH) {
      if (u[indx_u] == '\0') {
         strcpy(u, v);
         indx_u = indx_v;
         indx_u = 0;
         indx_v = 0;
         i++;
      }
      else if ((rule_num = rule_finder(indx_u)) == -1) {
         v[indx_v] = u[indx_u];
         indx_v++;
         indx_u++;
      }
      else { 
         v[indx_v] = '\0';
         strcat(v, prd[rule_num].rule);
         indx_v = 0;
         while (v[indx_v] != '\0') {
            indx_v++;
         }
         indx_u++;
      }
   }
   fprintf(stderr, "movement-instructions (u) = %s\n", u);
   return;
}


void hue_to_rgb(double h, double *r, double *g, double *b)
{
  double x = h * 6.0 ;
  int i = (int)x ;
  double f = x - i ;                  // fractional part, 0..1 within each sixth
  switch (i % 6) {
    case 0:
		 *r = 1 ;     *g = f ;      *b = 0 ;
  		 break ;  // red -> yellow
    case 1:
		 *r = 1 - f ; *g = 1 ;      *b = 0 ;
		 break ;  // yellow -> green
    case 2: 
		 *r = 0 ;     *g = 1 ;      *b = f ;
		 break ;  // green -> cyan
    case 3:
		 *r = 0 ;     *g = 1 - f ;  *b = 1 ;
		 break ;  // cyan -> blue
    case 4: 
		 *r = f ;     *g = 0 ;      *b = 1 ; 
		 break ;  // blue -> magenta
    case 5:
		 *r = 1 ;     *g = 0 ;      *b = 1 - f ; 
		 break ;  // magenta -> red
  }
}


int translate(double dx, double dy, double dz) 
{
  int i ;

  for (i = 0 ; i < N ; i++) {
    X[i] += dx ;
    Y[i] += dy ;
    Z[i] += dz ;    
  }
   return 0;
}



int rotate_x(double degrees)
// Y[] and Z[] will change but X[] will be unchanged
{
  double radians,c,s,temp ;
  int i ;
  
  radians = degrees*M_PI/180 ;
  c = cos(radians) ;
  s = sin(radians) ;
  for (i = 0 ; i < N ; i++) {
    temp =  c*Y[i] - s*Z[i] ;
    Z[i] =  s*Y[i] + c*Z[i] ;
    Y[i] = temp ;
  }
   return 0;
}



int rotate_y(double degrees)
// X[] and Z[] will change but Y[] will be unchanged
{
  double radians,c,s,temp ;
  int i ;
  
  radians = degrees*M_PI/180 ;
  c = cos(radians) ;
  s = sin(radians) ;
  for (i = 0 ; i < N ; i++) {
    temp =  c*X[i] + s*Z[i] ;
    Z[i] = -s*X[i] + c*Z[i] ;
    X[i] = temp ;
  }
   return 0;
}



int rotate_z(double degrees)
// X[] and Y[] will change but Z[] will be unchanged
{
  double radians,c,s,temp ;
  int i ;
  
  radians = degrees*M_PI/180 ;
  c = cos(radians) ;
  s = sin(radians) ;
  for (i = 0 ; i < N ; i++) {
    temp =  c*X[i] - s*Y[i] ;
    Y[i] =  s*X[i] + c*Y[i] ;
    X[i] = temp ;
  }
   return 0;
}



int project(double observer_distance, double halfangle_degrees)
{
   double D = observer_distance;
   double ha = M_PI*halfangle_degrees/180.0;
   double H = D*tan(ha);
   double sf = zoom*Wsize/(2*H);
   
   for (int i = 0; i < N; i++) {
      Xplot[i] = sf*D*X[i]/(D+Z[i]) + Wsize/2;
      Yplot[i] = sf*D*Y[i]/(D+Z[i]) + Wsize/2;
   }
  return 0;
}


int draw()
{
  int i ;
  for (i = 0 ; i < N ; i=i+2) {
    G_rgb(CR[i], CG[i], CB[i]) ;
	 G_line(Xplot[i], Yplot[i], Xplot[i+1], Yplot[i+1]) ;
  }
  return 0;
}



int print_object()
{
  int i ;
  for (i = 0 ; i < N ; i=i+2) {
    printf("(%lf, %lf, %lf)   (%lf, %lf, %lf)\n", 
	   X[i],Y[i],Z[i],  X[i+1],Y[i+1],Z[i+1]) ;
  }

  printf("===============================\n") ;
  
  for (i = 0 ; i < N ; i=i+2) {
    printf("(%lf, %lf)   (%lf, %lf)\n", 
	   Xplot[i],Yplot[i],  Xplot[i+1],Yplot[i+1]) ;
  }  
   return 0;
}


double dist2(double a[3], double b[3])
{
  double dx = a[0]-b[0], dy = a[1]-b[1], dz = a[2]-b[2] ;
  return dx*dx + dy*dy + dz*dz ;
}


int build_icosahedron()
{
  double phi = (1 + sqrt(5.0)) / 2 ;
  double s = 1.0 / sqrt(1 + phi*phi) ;   // scale so every vertex is at distance 1 from the origin
  double v[12][3] ;
  int i, j, k, c = 0 ;
  int face = 0;

  sierpinski_rules();
  string_builder();
  
  // 12 vertices: cyclic permutations of (0, ±1, ±phi)
  for (i = 0 ; i < 2 ; i++) {
    for (j = 0 ; j < 2 ; j++) {
      double a = (i ? -1 : 1) * s ;
      double b = (j ? -1 : 1) * phi * s ;
      v[c][0] = 0 ; v[c][1] = a ; v[c][2] = b ; c++ ;
      v[c][0] = a ; v[c][1] = b ; v[c][2] = 0 ; c++ ;
      v[c][0] = b ; v[c][1] = 0 ; v[c][2] = a ; c++ ;
    }
  }

  N = 0 ;

  // A face is any three vertices that are all mutually one edge apart.
  // Edge length is 2*s before any other scaling.
  double e2 = 4*s*s ;
  for (i = 0 ; i < 12 ; i++) {
    for (j = i+1 ; j < 12 ; j++) {
      for (k = j+1 ; k < 12 ; k++) {
        if (dist2(v[i], v[j]) < e2 + 1e-6 && dist2(v[i], v[j]) > e2 - 1e-6 &&
            dist2(v[j], v[k]) < e2 + 1e-6 && dist2(v[j], v[k]) > e2 - 1e-6 &&
            dist2(v[i], v[k]) < e2 + 1e-6 && dist2(v[i], v[k]) > e2 - 1e-6) {
			   hue_to_rgb(0.75 * face / 19.0, &r, &g, &b) ; 
	         str_interp(v[i], v[j], v[k], DEPTH) ; 
			   face++;
		  }
      }
	 }
  }
  return 0 ;
}



int test_d20()
{
  G_init_graphics(Wsize,Wsize) ;
  G_rgb(0,0,0) ;
  G_clear() ;

  build_icosahedron();
  project(3,45) ;
  draw() ;
  print_object() ;
  
  return 0;
}




int test_d20_rotate()
{
  //G_choose_repl_display() ; // not too bad as a repl movie
  G_init_graphics(Wsize,Wsize) ;

  int face = 0;
  int count = 0;
  char fname[200] ;
  build_icosahedron();
  
  while (1) {
	
    G_rgb(0,0,0) ;
    G_clear() ;
    G_rgb(r,g,b) ;
    face++;
	 project(3,45) ;
    draw() ;
    char key = G_wait_key();
    switch(key) {
	 case 'a':
	    rotate_y(2);
	    break;
	 case 'd':
	    rotate_y(-2);
	    break;
	 case 'w':
	    rotate_x(2);
	    break;
	 case 's':
	    rotate_x(-2);
	    break;
	 case 'q':
	    rotate_z(2);
	    break;
	 case 'e':
	    rotate_z(-2);
	    break;
	 case 'i':
		 zoom *= ZOOM_FAC;
		 if (zoom > ZOOM_MAX) {
			 zoom = ZOOM_MAX;
			 fprintf(stderr, "Maximum zoom level reached.\n");
		 }
		 break;
	 case 'o':
		 zoom /= ZOOM_FAC;
		 if (zoom < ZOOM_MIN) {
			 zoom = ZOOM_MIN;
			 fprintf(stderr, "Minimum zoom level reached.\n");
		 }
		 break;
	 default:
	    return 0;
    }
//	sprintf(fname, "simple%04d.bmp",count) ;
//    G_save_to_bmp_file(fname) ;

    count++ ;
  }
  return 0;
}


/******************************************************************************
 #                            Main Function
 ******************************************************************************/
int main()
{
  test_d20_rotate() ;

  return 0;
}
