#include <windows.h>
#include <GL/glut.h>
#include<iostream>
#include <cmath>
using namespace std;

float very_slow = -1100.0f;   // Starting position for the first cloud
float very_slow2 = 1100.0f;  // Starting position for the second cloud

void draw_circle(float x1, float y1, double radius) {
    float x2, y2;
    float angle;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x1, y1);

    for (angle = 1.0f; angle < 361.0f; angle += 0.2) {
        x2 = x1 + sin(angle) * radius;
        y2 = y1 + cos(angle) * radius;
        glVertex2f(x2, y2);
    }

    glEnd();
}
void draw_baloon()
{

   glColor3ub(100, 252, 38);
   draw_circle(600, 600, 50);
   glColor3ub(194, 112, 3);
   glBegin(GL_QUADS);
   glVertex2f(550, 600);
   glVertex2f(650, 600);
   glVertex2f(640, 500);
   glVertex2f(560, 500);
   glEnd();


   //glColor3ub(255, 255, 255);
   //glBegin(GL_QUADS);
   //glVertex2f(555, 595);
   //glVertex2f(645, 595);
   //glVertex2f(635, 502);
   //glVertex2f(565, 502);
   //glEnd();

   glColor3ub(70, 83, 138);
   glBegin(GL_QUADS);
   glVertex2f(550, 502);
   glVertex2f(645, 502);
   glVertex2f(645, 445);
   glVertex2f(550, 445);
   glEnd();




}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    // First cloud - Moving from left to right
    glPushMatrix();
    glTranslated(very_slow, 0, 0);
    glColor3ub(194, 252, 3);  // Set the cloud color (greenish)
    draw_circle(300, 600, 50);
    draw_circle(350, 600, 50);
    draw_circle(250, 600, 50);
    draw_circle(300, 650, 50);
    glPopMatrix();

    // Second cloud - Moving from right to left
    glPushMatrix();
    glTranslated(very_slow2, 0, 0);
      // Set the cloud color (greenish)
    draw_baloon();

    glPopMatrix();

    // Update positions
    very_slow += 0.50f;  // Move the first cloud to the right
    very_slow2 -= 0.50f; // Move the second cloud to the left

    // Reset position when the cloud moves out of bounds
    if (very_slow > 1000) {
        very_slow = -1100;  // Reset first cloud to starting position on the left
    }
    if (very_slow2 < -1000) {
        very_slow2 = 1200;  // Reset second cloud to starting position on the right
    }

    glutSwapBuffers();  // Swap buffers for smooth animation

    glutPostRedisplay();  // Request another redraw to keep animation running
}

void init(void) {
    glClearColor(1.0, 1.0, 1.0, 1.0);  // Set background color to white
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 1200, 0, 700, 0, 700);  // Set the orthographic view, covering the screen
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 700);  // Set the window size
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Cloud Animation");

    init();

    glutDisplayFunc(display);  // Register display function
    glutMainLoop();  // Start the GLUT main loop
    return 0;
}
