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
#define M_PI 3.141592653589793   glOrtho(-asp*dim,+asp*dim, -dim,+dim, -dim,+dim);
23846
#endif
double s  = 8;
int th=0;  //  Rotation angle
int ph=0;  //  Elevation angle
float zh=0;  //  Spin Angle
float zoom = 10.0f;
static const float ZMIN = 0.05f, ZMAX = 50.0f;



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
    Print("S=%d, B=%d, R=%d, Zoom=%d"/*s, b, r, zoom*/);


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
    //  Initialize GLUT
    glutInit(&argc,argv);
    //  Create window
    glutInitWindowSize(800, 600);
    glutCreateWindow("hw3 Kevin Kauffman");
    //  Register function used to display scene
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(special);
    //  Pass control to GLUT for events
    glutMainLoop();
    //  Return to OS
    return 0;
}
