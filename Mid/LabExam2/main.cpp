#include<Windows.h>       // for MS Windows
#include<GL\glut.h>
void init()
{
    glClearColor(0.5, 0.9, 0.4, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0.0, 1280, 0.0, 720);
}
void houseDrawing()
{
    glClear(GL_COLOR_BUFFER_BIT);

    //The roof
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_POLYGON);
    glVertex2i(210, 510);
    glVertex2i(590, 510);
    glVertex2i(690, 360);
    glVertex2i(310, 340);
    glEnd();

    //the side
    glColor3f(0.7, 0.2, 0.3);
    glBegin(GL_POLYGON);
    glVertex2i(110, 360);
    glVertex2i(310, 360);
    glVertex2i(310, 110);
    glVertex2i(110, 110);
    glEnd();

    // Top of Front Wall
    glColor3f(0.1, 0.5, 0.0);
    glBegin(GL_TRIANGLES);
    glVertex2i(210, 510);
    glVertex2i(110, 360);
    glVertex2i(310, 360);
    glEnd();
    // The Front Door
    glColor3f(0.7, 0.2, 0.9);
    glBegin(GL_POLYGON);
    glVertex2i(160, 260);
    glVertex2i(260, 260);
    glVertex2i(260, 110);
    glVertex2i(160, 110);
    glEnd();

    //The side Wall/
    glColor3f(0.1, 0.2, 0.3);
    glBegin(GL_POLYGON);
    glVertex2i(310, 360);
    glVertex2i(690, 360);
    glVertex2i(690, 110);
    glVertex2i(310, 110);
    glEnd();

    //the Door Lock
    glColor3f(0.3, 0.7, 0.9);
    glPointSize(15);
    glBegin(GL_POINTS);
    glVertex2i(175, 175);
    glEnd();
    // The left window
    glColor3f(0.2, 0.4, 0.3);
    glBegin(GL_POLYGON);
    glVertex2i(335, 325);
    glVertex2i(455, 325);
    glVertex2i(455, 235);
    glVertex2i(335, 235);
    glEnd();
    // line of window left
    glColor3f(0.1, 0.7, 0.5);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2i(395, 325);
    glVertex2i(395, 235);
    glVertex2i(335, 278);
    glVertex2i(455, 278);
    glEnd();
    // The right window
    glColor3f(0.2, 0.4, 0.3);
    glBegin(GL_POLYGON);
    glVertex2i(535, 325);
    glVertex2i(655, 325);
    glVertex2i(655, 235);
    glVertex2i(535, 235);
    glEnd();
    // lines of window right
    glColor3f(0.1, 0.7, 0.5);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2i(595, 325);
    glVertex2i(595, 235);
    glVertex2i(535, 278);
    glVertex2i(655, 278);
    glEnd();

    // Entrance Path
    glColor3f(0.3, 0.5, 0.7);
    glLineWidth(3);
    glBegin(GL_POLYGON);
    glVertex2i(155, 110);
    glVertex2i(255, 110);
    glVertex2i(205, 5);
    glVertex2i(15, 5);
    glEnd();

    glFlush();
}
int main(int argc, char ** argv)
{

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(0,0);

    glutInitWindowSize(1280, 720);
    glutCreateWindow("OpenGL House Drawing Lab exam:");
    init();
    glutDisplayFunc(houseDrawing);
    glutMainLoop();
}
