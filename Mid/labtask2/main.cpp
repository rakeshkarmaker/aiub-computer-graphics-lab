#include<windows.h>
#include<iostream>
#include<math.h>
#include <stdio.h>
#include<GL/gl.h>
#include <GL/glut.h>

using namespace std;

int X1, Y1, X2, Y2;



void Bresenham(void)
{
    double dx = (X2 - X1), dy = (Y2 - Y1), l, m;
    double dstart = (2*dy - dx), dne = 2*(dy-dx),de = 2*dy;
    double dnew=dstart,dold=0;
    float x = X1, y = Y1;



    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_POINTS);
    glVertex2d(x, y);

    for(int i = 0; i<INT_MAX;i++){

            dnew+=dold;
            if(x>=X2){ // Break condition of the loop
                    break;
            }

            if(dnew>=0){ // Dnew greater than 1 means NE
                    x++;
                    y++;
                    dold= dnew;
                    dnew= dne;
                    glVertex2d(x, y);

            }else{ //Dnew less than 1 means E
                    x++;
                    //Y1++;
                    dold= dnew;
                    dnew= de;
                    glVertex2d(x, y);

            }
    }
    glEnd();
    glFlush();
}

void myInit(void)
{
    glClearColor(1.0, 1.0, 1.0, 0.0);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(4.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 640.0,0.0, 480.0);
}




int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Bresenham's Mid Point Algorithm:");

    cout << "Enter an initial points:\t";
    cin >> X1 >> Y1;
    cout << "Enter the final points:\t";
    cin >> X2 >> Y2;
    glutDisplayFunc(Bresenham);
    myInit();
    glutMainLoop();

}



