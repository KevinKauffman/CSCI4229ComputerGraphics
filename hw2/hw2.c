#define GL_GLEXT_PROTOTYPES
#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>

#ifdef USEGLEW
#include <GL/glew.h>
#endif

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#include <GL/glext.h>
#endif
//  Default resolution
//  For Retina displays compile with -DRES=2
#ifndef RES
#define RES 1
#endif
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int th=-60;  //  Rotation angle
int ph=0;  //  Elevation angle
float zh=0;  //  Spin Angle
float zoom = 10.0f;
static const float ZMIN = 0.05f, ZMAX = 50.0f;

/*  Lorenz Parameters  */
double s  = 8;
double b  = 2.6666;
double r  = 28;
int N = 50000;

struct cord {
    double x;
    double y;
    double z;
};

struct cord cord1[50000];

/*
 * This function is called by GLUT when special keys are pressed
 */


int lorenzCoord(struct cord cordArr[])
{
    int i;
    /*  Coordinates  */
    double x = 1;
    double y = 1;
    double z = 1;
    /*  Time step  */
    double dt = 0.001;

    //printf("%5d %8.3f %8.3f %8.3f\n",0,x,y,z);
    /*
     *  Integrate 50,000 steps (50 time units with dt = 0.001)
     *  Explicit Euler integration
     */
    for (i=0;i<N;i++)
    {
        double dx = s*(y-x);
        double dy = x*(r-z)-y;
        double dz = x*y - b*z;
        x += dt*dx;
        y += dt*dy;
        z += dt*dz;
        cordArr[i].x = x;
        cordArr[i].y = y;
        cordArr[i].z = z;
        printf("%5d %8.3f %8.3f %8.3f\n",i+1,x,y,z);
    }
    return 0;
}

static inline void rainbow(float t, float* r, float* g, float* b)
{
    float x = t - floorf(t);        // wrap to [0,1)
    *r = 0.5f + 0.5f * cosf(2.f*M_PI*(x + 0.00f));
    *g = 0.5f + 0.5f * cosf(2.f*M_PI*(x - 0.33f));
    *b = 0.5f + 0.5f * cosf(2.f*M_PI*(x - 0.66f));
}

#define LEN 8192  //  Maximum amount of text
void Print(const char* format , ...)
{
    char    buf[LEN]; // Text storage
    char*   ch=buf;   // Text pointer
    //  Create text to be display
    va_list args;
    va_start(args,format);
    vsnprintf(buf,LEN,format,args);
    va_end(args);
    //  Display text string
    while (*ch)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*ch++);
}

/*
 *  Print message to stderr and exit
 */
void Fatal(const char* format , ...)
{
    va_list args;
    va_start(args,format);
    vfprintf(stderr,format,args);
    va_end(args);
    exit(1);
}

/*
 *  Function to print any errors encountered
 */
void ErrCheck(char* where)
{
    int err = glGetError();
    if (err) fprintf(stderr,"ERROR: %s [%s]\n",gluErrorString(err),where);
}

void display()
{
    //  Clear screen and Z-buffer
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    //  Reset transformations
    glLoadIdentity();
    //  Rotate around Y axis
    glRotatef(th,0.0,1.0,0.0);
    //  Spin around X axis
    glRotatef(ph,1.0,0.0,0.0);
    glScalef(zoom, zoom, zoom);

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glLineWidth(1.0f);

    glColor3f(1,0 ,1 );
    glPushMatrix();
    glScalef(0.02f, 0.02f, 0.02f);
    glBegin(GL_LINE_STRIP);
    for(int i=0; i < N; i++){
        float t = (float)i/(float)(N-1);
        float r,g,b;
        rainbow(t, &r, &g, &b);
        glColor3f(r, g, b);
;       glVertex3f(cord1[i].x,cord1[i].y ,cord1[i].z);
    }
    glEnd();
    glPopMatrix();
    //  Draw axes in white
    glColor3f(1,1,1);
    glBegin(GL_LINES);
    glVertex3d(0,0,0);
    glVertex3d(1,0,0);
    glVertex3d(0,0,0);
    glVertex3d(0,1,0);
    glVertex3d(0,0,0);
    glVertex3d(0,0,1);
    glEnd();
    //  Label axes
    glRasterPos3d(1,0,0);
    Print("X");
    glRasterPos3d(0,1,0);
    Print("Y");
    glRasterPos3d(0,0,1);
    Print("Z");


    //  Display rotation angle
    glColor3f(1,1,1);
    glWindowPos2i(5,5);
    Print("S=%d, B=%d, R=%d, Zoom=%d",s, b, r, zoom);
    //  Sanity check
    ErrCheck("display");
    //  Flush and swap buffer
    glFlush();
    glutSwapBuffers();
}


static inline float wrap360f(float a) {
    a = fmodf(a, 360.f);
    if (a < 0.f) a += 360.f;
    return a;
}

void special(int key,int x,int y)
{
    //  Right arrow - increase rotation by 5 degree
    if (key == GLUT_KEY_RIGHT)
        th += 5;
    //  Left arrow - decrease rotation by 5 degree
    else if (key == GLUT_KEY_LEFT)
        th -= 5;

    //Up-Arrow Increase spin by 5 degree
    else if (key == GLUT_KEY_UP)
        ph += 1;
    //Down-Arrow decrease spin by 5 degree
    else if (key == GLUT_KEY_DOWN)
        ph -= 1;
    //Zoom view in
    else if (key == GLUT_KEY_F1)
        zoom = fminf(zoom*1.1f, ZMAX);
    //Zoom view out
    else if (key == GLUT_KEY_F2)
        zoom = fmaxf(zoom/1.1f, ZMIN);
    //  Request display update

    // Control Lorenz Param S
    else if (key == GLUT_KEY_F3){
        s += 0.5;
        lorenzCoord(cord1);
    }

    else if (key == GLUT_KEY_F4){
        s -= 0.5;
        lorenzCoord(cord1);
    }


    // Control Lorenz Param B
    else if (key == GLUT_KEY_F5){
        b += 0.5;
        lorenzCoord(cord1);
    }

    else if (key == GLUT_KEY_F6){
        b -= 0.5;
        lorenzCoord(cord1);
    }

    // Control Lorenz Param R
    else if (key == GLUT_KEY_F7){
        r  += 1;
        lorenzCoord(cord1);
    }
    else if (key == GLUT_KEY_F8){
        r -= 1;
        lorenzCoord(cord1);
    }


    else if (key == GLUT_KEY_F12){
        s  = 8;
        b  = 2.6666;
        r  = 28;
        lorenzCoord(cord1);
    }

    th = th % 360;
    ph = ph % 360;
    glutPostRedisplay();
}

/*
 * This function is called by GLUT when the window is resized
 */
void reshape(int width,int height)
{
    //  Set viewport as entire window
    glViewport(0,0, RES*width,RES*height);
    //  Select projection matrix
    glMatrixMode(GL_PROJECTION);
    //  Set projection to identity
    glLoadIdentity();
    //  Orthogonal projection:  unit cube adjusted for aspect ratio
    double asp = (height>0) ? (double)width/height : 1;
    glOrtho(-asp*s,+asp*s, -s,+s, -s,+s);
    //  Select model view matrix
    glMatrixMode(GL_MODELVIEW);
    //  Set model view to identity
    glLoadIdentity();
}

/*
 * This function is called by GLUT when idle
 */
void idle()
{
    //  Get elapsed (wall) time in seconds
    double t = glutGet(GLUT_ELAPSED_TIME)/1000.0;
    //  Calculate spin angle 90 degrees/second
    zh = fmod(90*t,360);
    //  Request display update
    glutPostRedisplay();
}

int main(int argc,char* argv[])
{
    // Calculate the lorenz Coordinates
    lorenzCoord(cord1);
    //  Initialize GLUT
    glutInit(&argc,argv);
    //  Create window
    glutInitWindowSize(800, 600);
    glutCreateWindow("hw2 Kevin Kauffman");
    //  Register function used to display scene
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(special);
    //  Pass control to GLUT for events
    glutMainLoop();
    //  Return to OS
    return 0;
}
