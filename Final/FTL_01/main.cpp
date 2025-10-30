#include <windows.h>
#include <GL/glut.h>
#include <iostream>
using namespace std;

int transformType = 1; // Selecting transformation type
float tx = 0.0f;       // The Translation offsets
float ty = 0.0f;
float sx = 1.0f; // The Scaling factors
float sy = 1.0f;
float angle = 0.0f;                 // Rotation angle
float shearX = 0.0f, shearY = 0.0f; // Shearing factors

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    switch (transformType)
    {
    case 1: // 1. Translation
        glTranslatef(tx, ty, 0.0f);
        break;
    case 2: // 2. Scaling
        glScalef(sx, sy, 1.0f);
        break;
    case 3: // 3. Rotation (Clockwise)
        glRotatef(-angle, 0.0f, 0.0f, 1.0f);
        break;
    case 4: // 4. Rotation (Anti-Clockwise)
        glRotatef(angle, 0.0f, 0.0f, 1.0f);
        break;
    case 5: // 5. Shearing (X-Axis)
    {
        GLfloat shearXMatrix[16] =
            {
                1.0f, shearX, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f};
        glMultMatrixf(shearXMatrix);
    }
    break;

    case 6: // 6. Shearing (Y-Axis)
    {
        GLfloat shearYMatrix[16] =
            {
                1.0f, 0.0f, 0.0f, 0.0f,
                shearY, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f};
        glMultMatrixf(shearYMatrix);
    }
    break;

        break;
    case 7: // 7. X-Axis Reflection
        glScalef(1.0f, -1.0f, 1.0f);
        break;
    case 8: // 8. Y-Axis Reflection
        glScalef(-1.0f, 1.0f, 1.0f);
        break;
    }

    // Drawing the object (a triangle)
    glBegin(GL_TRIANGLES);
    glColor3f(1.0f, 0.0f, 0.0f); // Vertex 1 color
    glVertex2f(0.0f, 0.5f);      // Top vertex

    glColor3f(0.0f, 1.0f, 0.0f); // Vertex 2 color
    glVertex2f(-0.5f, -0.5f);    // Bottom-left vertex

    glColor3f(0.0f, 0.0f, 1.0f); // Vertex 3 color
    glVertex2f(0.5f, -0.5f);     // Bottom-right vertex
    glEnd();

    glutSwapBuffers();
}

void init()
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void inputHandler()
{
    cout << "\nTransformation Menu:\n";
    cout << "1. Translation\n";
    cout << "2. Scaling\n";
    cout << "3. Rotation (Clockwise)\n";
    cout << "4. Rotation (Anti-Clockwise)\n";
    cout << "5. Shearing (X-Axis)\n";
    cout << "6. Shearing (Y-Axis)\n";
    cout << "7. X-Axis Reflection\n";
    cout << "8. Y-Axis Reflection\n";
    cout << "Select an option (1-8): ";
    cin >> transformType;

    switch (transformType)
    {
    case 1:
        cout << "Entry the translation offsets (tx ty): ";
        cin >> tx >> ty; //Sample Inputs: 0.5 -0.5
        break;
    case 2:
        cout << "Entry the scaling factors (sx sy): ";
        cin >> sx >> sy;//Sample Inputs: 0.5 0.5
        break;
    case 3:
    case 4:
        cout << "Entry the rotation angle (in degrees): ";
        cin >> angle;//Sample Inputs: 90
        break;
    case 5:
        cout << "Entry the shearing factor (X-Axis): ";
        cin >> shearX; //Sample Inputs: 1.0 or 10.0
        break;
    case 6:
        cout << "Entry the   shearing factor (Y-Axis): ";
        cin >> shearY; //Sample Inputs: 1.0 or 10.0
        break;
    }

    glutPostRedisplay();
}


int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("The Transformation Menu");

    init();

    glutDisplayFunc(display);

    inputHandler();

    glutMainLoop();
    return 0;
}
