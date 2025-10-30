#include <GL/glut.h>

// Initialize lighting and material properties
void initLighting() {
    GLfloat light_position[] = { 1.0, 1.0, 1.0, 0.0 };
    GLfloat light_ambient[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat light_diffuse[] = { 0.8, 0.8, 0.8, 1.0 };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

// Render the scene
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera setup
    gluLookAt(0.0, 5.0, 20.0,  // Eye position
              0.0, 5.0, 0.0,   // Look-at position
              0.0, 1.0, 0.0);  // Up vector

    // Draw sky (background)
    glBegin(GL_QUADS);
        glColor3f(0.5, 0.7, 1.0); // Light blue for sky
        glVertex3f(-50.0, 50.0, -50.0);
        glVertex3f(50.0, 50.0, -50.0);
        glColor3f(0.9, 0.9, 1.0); // Lighter near the horizon
        glVertex3f(50.0, 0.0, -50.0);
        glVertex3f(-50.0, 0.0, -50.0);
    glEnd();

    // Draw pathway (ground)
    glColor3f(0.8, 0.8, 0.8); // Gray for road
    glBegin(GL_QUADS);
        glVertex3f(-5.0, 0.0, -50.0);
        glVertex3f(5.0, 0.0, -50.0);
        glVertex3f(5.0, 0.0, 50.0);
        glVertex3f(-5.0, 0.0, 50.0);
    glEnd();

    // Draw spherical building
    glPushMatrix();
        glColor3f(0.6, 0.6, 0.6); // Metallic gray
        glTranslatef(10.0, 5.0, 0.0);
        glutSolidSphere(5.0, 50, 50);
    glPopMatrix();

    // Draw red framework
    glPushMatrix();
        glColor3f(1.0, 0.0, 0.0); // Red color
        glTranslatef(0.0, 3.0, -5.0);
        glScalef(1.0, 0.2, 5.0);
        glutSolidCube(2.0);
    glPopMatrix();

    // Draw greenery (trees)
    for (int i = -10; i <= 10; i += 5) {
        glPushMatrix();
            glColor3f(0.4, 0.8, 0.4); // Green leaves
            glTranslatef(i, 1.5, -10.0);
            glutSolidCone(1.0, 3.0, 20, 20);

            glColor3f(0.5, 0.3, 0.2); // Brown trunk
            glTranslatef(0.0, -1.5, 0.0);
            glScalef(0.3, 1.0, 0.3);
            glutSolidCube(2.0);
        glPopMatrix();
    }

    glutSwapBuffers();
}

// Reshape function
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Simplified Scene");

    glEnable(GL_DEPTH_TEST);
    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();

    return 0;
}
