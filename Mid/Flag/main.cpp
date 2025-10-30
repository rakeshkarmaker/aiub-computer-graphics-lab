#include<windows.h>
#include<iostream>
#include<math.h>
#include <stdio.h>
#include<GL/gl.h>
#include <GL/glut.h>
using namespace std;

int windowWidth = 800;
int windowHeight = 600;
int xc = 0;
int yc = 0;
int radius = 100;

void plotPoint(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
    glEnd();
}

void midpointCircle() {
    int x = 0;
    int y = radius;
    int d = 1 - radius;

    plotPoint(x, y);

    while (y > x) {
        if (d < 0) {
            d += 2 * x + 3;
        } else {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;

        plotPoint(x, y);
    }
}

void drawAxes() {
    glBegin(GL_LINES);
    glVertex2i(-windowWidth / 2, 0);
    glVertex2i(windowWidth / 2, 0);
    glVertex2i(0, -windowHeight / 2);
    glVertex2i(0, windowHeight / 2);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 1.0, 0.0);

    midpointCircle();
    glColor3f(1.0, 0.0, 0.0);
    drawAxes();

    glFlush();
}

void init() {
    glClearColor(0.0, 0.2, 0.1, 1.0);
    gluOrtho2D(-windowWidth / 2, windowWidth / 2, -windowHeight / 2, windowHeight / 2);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Midpoint Circle Algorithm");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
