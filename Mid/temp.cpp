
#include <windows.h>
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <vector>
using namespace std;

int xc, yc, R;

void plotCirclePoints(int x, int y) {

    glBegin(GL_POINTS);
        glVertex2d(xc + x, yc + y);
        glVertex2d(xc - x, yc + y);
        glVertex2d(xc + x, yc - y);
        glVertex2d(xc - x, yc - y);
        glVertex2d(xc + y, yc + x);
        glVertex2d(xc - y, yc + x);
        glVertex2d(xc + y, yc - x);
        glVertex2d(xc - y, yc - x);
    glEnd();
}

void BresenhamCircle() {

    int x = 0;
    int y = R;
    int p = 1 - R; // Initial decision parameter


    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the initial points
    plotCirclePoints( x, y);

    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1; // Move horizontally
        } else {
            y--;
            p += 2 * x - 2 * y + 1; // Move diagonally
        }
        plotCirclePoints( x, y);
    }

    glFlush();
}

void myInit(void) {
    glClearColor(1.0, 1.0, 1.0, 0.0);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(4.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 640.0, 0.0, 480.0);
}

int main(int argc, char** argv) {
    int t{0};
    cout<<("Choose a option:\n 1. Type 1 for Circle drawing\n2.Type 2 for Polygon Drawing\n3.Type 3 for Quadrature drawing.\n");
    cin>>t;


    cout << "Center of the circle, (xc, yc): ";
    cin >> xc >> yc;
    cout << "Radius of the circle, R: ";
    cin >> R;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Circle Drawing Bresenham's Algorithm");

    glutDisplayFunc(BresenhamCircle);
    myInit();
    glutMainLoop();

    return 0;
}
