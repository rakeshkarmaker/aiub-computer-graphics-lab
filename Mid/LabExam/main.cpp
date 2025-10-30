#include<windows.h>
#include<iostream>
#include<math.h>
#include<GL/gl.h>
#include<GL/glut.h>

using namespace std;

int X1, Y1, X2, Y2;

void Bresenham(void) {
    double dx = (X2 - X1), dy = (Y2 - Y1);
    double dstart = (2 * dy - dx), dne = 2 * (dy - dx), de = 2 * dy;
    double dnew = dstart, dold = 0;
    float x = X1, y = Y1;

    int second_last_x = X1, second_last_y = Y1; // Variables to store second-last pixel

    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    glVertex2d(x, y);

    while (x < X2) {
        // Storing current point as the second last one before updating x and y
        second_last_x = x;
        second_last_y = y;

        // Print y when 120 < x < 500
        if (x > 120 && x < 500) {
            cout << "x = " << x << ", y = " << y << endl;
        }

        if (dnew >= 0) { // Move NE
            x++;
            y++;
            dold = dnew;
            dnew = dne;
        } else { // Move E
            x++;
            dold = dnew;
            dnew = de;
        }
        glVertex2d(x, y);
    }

    glEnd();    // Calculation and printing the sum of squares for the second-last pixel

    cout << "The Second last pixel (x, y): (" << second_last_x << ", " << second_last_y << ")" << endl;
    cout << "The Sum of squares of x & y for second last pixel: " << pow(second_last_x, 2) + pow(second_last_y, 2) << endl;
    glFlush();


}

void myInit(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glColor3f(0.0f, 0.0f, 1.0f);
    glPointSize(4.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 640.0 *2, 0.0, 480.0 *2);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640 *2, 480 *2);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Bresenham's Mid Point Algorithm:");

    cout << "Enter initial points:\t";
    cin >> X1 >> Y1;
    cout << "Enter final points:\t";
    cin >> X2 >> Y2;
    glutDisplayFunc(Bresenham);
    myInit();
    glutMainLoop();
}
