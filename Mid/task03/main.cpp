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
        glColor3d(0.0f, 0.0f, 1.0f); // Assigning color blue

        glVertex2d(xc + x, yc + y);  // generating 8 points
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

    int x {0},y{R},dstart{1-R},de{0},dse{0};

    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the initial points
    plotCirclePoints( x, y);

    while (x < y) {
        x++;
        if (dstart < 0) {
            de = 2 * x + 3; // Moving towards the East
            dstart += de;
        } else {
            y--;
            dse =2 * x - 2 * y + 5; // Move towards the South-east
            dstart += dse;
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

void drawPolygon() {
    glClear(GL_COLOR_BUFFER_BIT); // Clearing the screen before drawing
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 1.0f);

    glVertex2f(320.0f, 240.0f + 100.0f);  // Top vertex
    glVertex2f(320.0f + 80.0f, 240.0f + 40.0f); // Right-top vertex
    glVertex2f(320.0f + 70.0f, 240.0f - 80.0f); // Right-bottom vertex
    glVertex2f(320.0f - 70.0f, 240.0f - 80.0f); // Left-bottom vertex
    glVertex2f(320.0f - 80.0f, 240.0f + 40.0f); // Left-top vertex
    glEnd();
    glFlush();
}

void drawQuad() {
    glClear(GL_COLOR_BUFFER_BIT); // Clear
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 1.0f);

    glVertex2f(220.0f, 160.0f); // Bottom-left vertex
    glVertex2f(420.0f, 160.0f); // Bottom-right vertex
    glVertex2f(420.0f, 320.0f); // Top-right vertex
    glVertex2f(220.0f, 320.0f); // Top-left vertex
    glEnd();
    glFlush();
}




int main(int argc, char** argv) {
    int option{0};
    cout<<("Choose a option:\n================\n1.Type 1 for Circle drawing\n2.Type 2 for Polygon Drawing\n3.Type 3 for Quadrature drawing.\n");
    cin>>option;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(100, 150);

    switch(option){
    case 1:
       cout << "Center of the circle, (xc, yc): ";
        cin >> xc >> yc;
        cout << "Radius of the circle, R: ";
        cin >> R;
        glutCreateWindow("Circle Drawing Bresenham's Algorithm");
        glutDisplayFunc(BresenhamCircle);
        myInit();
        glutMainLoop();
        break;

    case 2:
        glutCreateWindow("OpenGL Polygon Drawing");
        glutDisplayFunc(drawPolygon);
        myInit();
        glutMainLoop();
        break;

    case 3:
        glutCreateWindow("OpenGL Quadrilateral Drawing");
        glutDisplayFunc(drawQuad);
        myInit();
        glutMainLoop();
        break;

    default:
        cout<<"Invalid\n";
        break;

    }


    return 0;
}
