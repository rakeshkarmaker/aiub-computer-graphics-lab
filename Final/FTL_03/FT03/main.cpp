/*
#Project: Super Mario’s AIUB Quest
Nur Rahatul Islam | 23-51007-1
Urmi Karmakar | 22-47163-1
Rakesh Karmaker | 22-46862-1

*/

#include <windows.h> // for MS Windows
#include <GL/glut.h> // GLUT, include glu.h and gl.h
#include <cmath>

// Global variable

GLfloat angle = 0.0f; // Current rotational angle of the shapes
GLboolean isVisible = true; // Flag to toggle visibility of Mario
float marioX = -1.0f; // Position of Mario moving left to right
float marioSpeed = 0.0001f; // Speed of Mario's movement
float very_slow = -0.1f;   // Starting position for the first cloud
float very_slow2 = 0.1f;  // Starting position for the second cloud

/* Initialize OpenGL Graphics */
void initGL()
{
// Set "clearing" or background color
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black and opaque
}
/* Called back when there is no other event to be handled */
void idle()
{
    glutPostRedisplay(); // Post a re-paint request to activate display()
}


void drawMario();
void draw_circle(float x1, float y1, double radius);
void drawCloud(float x, float y, float radius);
void draw_baloon();

void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer
    glMatrixMode(GL_MODELVIEW); // To operate on Model-View matrix
    glLoadIdentity(); // Reset the model-view matrix

    glPopMatrix(); // Restore the model-view matrix
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f); // Translate Mario to the center
    glRotatef(angle, 0.0f, 0.0f, 1.0f); // rotate by angle in degrees
    drawMario();
    glPopMatrix();

    // Toggle Mario visibility every 50 frames
    if ((int)(angle / 0.1f) % 5 == 0) {
        isVisible = !isVisible;
    }

    // If Mario is visible, draw him
    if (isVisible) {
        glPushMatrix(); // Save the current matrix state
        glTranslatef(0.7f, -0.3f, 0.0f); // Move Mario to the right and slightly down
        drawMario();
        glPopMatrix(); // Restore the matrix state
    }


    // Draw the moving Mario at the bottom of the screen
    glPushMatrix(); // Save the current matrix state
    glTranslatef(marioX, -0.9f, 0.0f); // Position Mario at the bottom (ground)
    drawMario();
    glPopMatrix(); // Restore the matrix state

    // Update the position of the moving Mario
    marioX += marioSpeed;

    // If Mario reaches the right edge of the screen, reset his position to the left
    if (marioX > 1.0f) {
        marioX = -1.0f;
    }

        // Cloud rendering
    glPushMatrix();
    glTranslated(very_slow, 0, 0);  // Move the cloud horizontally
    glColor3ub(194, 252, 3);  // Set the cloud color (greenish)
    draw_circle(300, 600, 50);  // Main cloud circle
    draw_circle(350, 600, 50);  // Right side
    draw_circle(250, 600, 50);  // Left side
    draw_circle(300, 650, 50);  // Top
    glPopMatrix();

    glutSwapBuffers(); // Double buffered - swap the front and back buffers

    // Change the rotational angle after each display()
    angle += 0.1f;
    // Toggle visibility every 50 frames (for example)

    //isVisible = !isVisible; // Toggle the visibility flag

}
/* Handler for window re-size event. Called back when the window first appears and
 whenever the window is re-sized with its new width and height */
void reshape(GLsizei width, GLsizei height)   // GLsizei for non-negative integer
{
// Compute aspect ratio of the new window
    if (height == 0)
        height = 1; // To prevent divide by 0
    GLfloat aspect = (GLfloat)width / (GLfloat)height;
// Set the viewport to cover the new window
    glViewport(0, 0, width, height);
// Set the aspect ratio of the clipping area to match the viewport
    glMatrixMode(GL_PROJECTION); // To operate on the Projection matrix
    glLoadIdentity();
    if (width >= height)
    {
// aspect >= 1, set the height from -1 to 1, with larger width
        gluOrtho2D(-1.0 * aspect, 1.0 * aspect, -1.0, 1.0);
    }
    else
    {
// aspect < 1, set the width to -1 to 1, with larger height
        gluOrtho2D(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect);
    }
}
/* Main function: GLUT runs as a console application starting at main() */
int main(int argc, char** argv)
{
    glutInit(&argc, argv); // Initialize GLUT
    glutInitDisplayMode(GLUT_DOUBLE); // Enable double buffered mode
    glutInitWindowSize(640, 480); // Set the window's initial width & height - non-square
    glutInitWindowPosition(50, 50); // Position the window's initial top-left corner
    glutCreateWindow("Animation via Idle Function"); // Create window with the given title
    glutDisplayFunc(display); // Register callback handler for window re-paint event
    glutReshapeFunc(reshape); // Register callback handler for window re-size event
    glutIdleFunc(idle); // Register callback handler if no other event
    initGL(); // Our own OpenGL initialization
    glutMainLoop(); // Enter the infinite event-processing loop
    return 0;
}

void drawMario()
{
    float x = 0.0f; // Starting X position
    float y = 0.0f;  // Starting Y position
    float scale = 0.01f; //// Scaling factor

    glColor3f(0.5f, 0.5f, 0.5f); // Set character color to gray

    /*glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);
    glVertex2f(x, y + size);
    glEnd();*/

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *5.9f, y+ scale *4.5f);
    glVertex2f(x+ scale *1.1f, y+ scale *4.5f);
    glVertex2f(x+ scale *1.1f, y+ scale *0.7f);
    glVertex2f(x+ scale *19.8f, y+ scale *0.7f);
    glVertex2f(x+ scale *19.9f, y+ scale *7.7f);
    glVertex2f(x+ scale *5.9f, y+ scale *7.7f);
    glVertex2f(x+ scale *5.9f, y+ scale *4.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *53.9f, y+ scale *4.5f);
    glVertex2f(x+ scale *59.0f, y+ scale *4.5f);
    glVertex2f(x+ scale *59.0f, y+ scale *0.8f);
    glVertex2f(x+ scale *40.1f, y+ scale *0.7f);
    glVertex2f(x+ scale *40.3f, y+ scale *7.7f);
    glVertex2f(x+ scale *53.9f, y+ scale *7.7f);
    glVertex2f(x+ scale *53.9f, y+ scale *4.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *10.9f, y+ scale *7.7f);
    glVertex2f(x+ scale *10.9f, y+ scale *11.3f);
    glVertex2f(x+ scale *24.8f, y+ scale *11.3f);
    glVertex2f(x+ scale *24.8f, y+ scale *7.7f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *35.4f, y+ scale *7.7f);
    glVertex2f(x+ scale *35.4f, y+ scale *11.3f);
    glVertex2f(x+ scale *49.8f, y+ scale *11.3f);
    glVertex2f(x+ scale *49.8f, y+ scale *7.7f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *10.9f, y+ scale *11.3f);
    glVertex2f(x+ scale *10.9f, y+ scale *14.8f);
    glVertex2f(x+ scale *49.8f, y+ scale *14.8f);
    glVertex2f(x+ scale *49.8f, y+ scale *11.3f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *49.8f, y+ scale *11.3f);
    glVertex2f(x+ scale *49.8f, y+ scale *22.0f);
    glVertex2f(x+ scale *59.0f, y+ scale *22.0f);
    glVertex2f(x+ scale *59.0f, y+ scale *11.3f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *0.7f, y+ scale *11.3f);
    glVertex2f(x+ scale *10.9f, y+ scale *11.3f);
    glVertex2f(x+ scale *10.9f, y+ scale *22.0f);
    glVertex2f(x+ scale *0.7f, y+ scale *22.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *10.9f, y+ scale *14.8f);
    glVertex2f(x+ scale *10.9f, y+ scale *18.5f);
    glVertex2f(x+ scale *49.8f, y+ scale *18.5f);
    glVertex2f(x+ scale *49.8f, y+ scale *14.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *10.9f, y+ scale *14.8f);
    glVertex2f(x+ scale *10.9f, y+ scale *18.5f);
    glVertex2f(x+ scale *15.3f, y+ scale *18.5f);
    glVertex2f(x+ scale *15.3f, y+ scale *14.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.655, 0.576, 0.055);  // yellow
    glVertex2f(x+ scale *20.0f, y+ scale *14.8f);
    glVertex2f(x+ scale *20.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *25.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *25.0f, y+ scale *14.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.655, 0.576, 0.055);  // yellow
    glVertex2f(x+ scale *35.0f, y+ scale *14.8f);
    glVertex2f(x+ scale *35.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *40.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *40.0f, y+ scale *14.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *45.0f, y+ scale *14.8f);
    glVertex2f(x+ scale *45.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *49.8f, y+ scale *18.5f);
    glVertex2f(x+ scale *49.8f, y+ scale *14.8f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.047, 0.043, 0.549);  // blue
    glVertex2f(x+ scale *10.8f, y+ scale *18.5f);
    glVertex2f(x+ scale *10.8f, y+ scale *33.3f);
    glVertex2f(x+ scale *49.8f, y+ scale *33.f);
    glVertex2f(x+ scale *49.8f, y+ scale *18.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *20.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *20.0f, y+ scale *33.3f);
    glVertex2f(x+ scale *25.0f, y+ scale *33.3f);
    glVertex2f(x+ scale *25.0f, y+ scale *18.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *25.0f, y+ scale *18.5f);
    glVertex2f(x+ scale *25.0f, y+ scale *22.0f);
    glVertex2f(x+ scale *40.0f, y+ scale *22.0f);
    glVertex2f(x+ scale *40.0f, y+ scale *18.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *35.0f, y+ scale *22.0f);
    glVertex2f(x+ scale *35.0f, y+ scale *33.3f);
    glVertex2f(x+ scale *40.0f, y+ scale *33.3f);
    glVertex2f(x+ scale *40.0f, y+ scale *22.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.047, 0.043, 0.549);  // blue
    glVertex2f(x+ scale *5.7f, y+ scale *25.7f);
    glVertex2f(x+ scale *5.7f, y+ scale *29.5f);
    glVertex2f(x+ scale *10.9f, y+ scale *29.5f);
    glVertex2f(x+ scale *10.9f, y+ scale *22.0f);
    glVertex2f(x+ scale *0.7f, y+ scale *22.0f);
    glVertex2f(x+ scale *0.7f, y+ scale *25.7f);
    glVertex2f(x+ scale *5.7f, y+ scale *25.7f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.047, 0.043, 0.549);  // blue
    glVertex2f(x+ scale *54.7f, y+ scale *25.7f);
    glVertex2f(x+ scale *54.7f, y+ scale *29.5f);
    glVertex2f(x+ scale *50.0f, y+ scale *29.5f);
    glVertex2f(x+ scale *50.0f, y+ scale *22.0f);
    glVertex2f(x+ scale *59.3f, y+ scale *22.0f);
    glVertex2f(x+ scale *59.3f, y+ scale *25.7f);
    glVertex2f(x+ scale *54.7f, y+ scale *25.7f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *15.7f, y+ scale *33.3f);
    glVertex2f(x+ scale *15.7f, y+ scale *52.5f);
    glVertex2f(x+ scale *45.0f, y+ scale *52.5f);
    glVertex2f(x+ scale *45.0f, y+ scale *33.3f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *10.5f, y+ scale *52.5f);
    glVertex2f(x+ scale *10.5f, y+ scale *56.0f);
    glVertex2f(x+ scale *15.7f, y+ scale *56.0f);
    glVertex2f(x+ scale *15.7f, y+ scale *52.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *15.7f, y+ scale *52.5f);
    glVertex2f(x+ scale *15.7f, y+ scale *59.0f);
    glVertex2f(x+ scale *40.0f, y+ scale *59.0f);
    glVertex2f(x+ scale *40.0f, y+ scale *52.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.58, 0.055, 0.051);  // red
    glVertex2f(x+ scale *40.0f, y+ scale *52.5f);
    glVertex2f(x+ scale *40.0f, y+ scale *56.0f);
    glVertex2f(x+ scale *54.0f, y+ scale *56.0f);
    glVertex2f(x+ scale *54.0f, y+ scale *52.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *10.7f, y+ scale *48.5f);
    glVertex2f(x+ scale *10.7f, y+ scale *52.5f);
    glVertex2f(x+ scale *25.0f, y+ scale *52.5f);
    glVertex2f(x+ scale *25.0f, y+ scale *48.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *20.0f, y+ scale *44.5f);
    glVertex2f(x+ scale *20.0f, y+ scale *48.5f);
    glVertex2f(x+ scale *15.7f, y+ scale *48.5f);
    glVertex2f(x+ scale *15.7f, y+ scale *41.0f);
    glVertex2f(x+ scale *25.0f, y+ scale *41.0f);
    glVertex2f(x+ scale *25.0f, y+ scale *44.5f);
    glVertex2f(x+ scale *20.0f, y+ scale *44.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *10.3f, y+ scale *41.0f);
    glVertex2f(x+ scale *10.3f, y+ scale *48.5f);
    glVertex2f(x+ scale *15.7f, y+ scale *48.5f);
    glVertex2f(x+ scale *15.7f, y+ scale *41.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *10.3f, y+ scale *41.0f);
    glVertex2f(x+ scale *10.3f, y+ scale *48.5f);
    glVertex2f(x+ scale *6.0f, y+ scale *48.5f);
    glVertex2f(x+ scale *6.0f, y+ scale *37.4f);
    glVertex2f(x+ scale *15.7f, y+ scale *37.4f);
    glVertex2f(x+ scale *15.7f, y+ scale *41.0f);
    glVertex2f(x+ scale *10.3f, y+ scale *41.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.043, 0.039, 0.024);  // black
    glVertex2f(x+ scale *35.4f, y+ scale *44.5f);
    glVertex2f(x+ scale *35.4f, y+ scale *52.5f);
    glVertex2f(x+ scale *40.0f, y+ scale *52.5f);
    glVertex2f(x+ scale *40.0f, y+ scale *44.5f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *35.4f, y+ scale *37.4f);
    glVertex2f(x+ scale *35.4f, y+ scale *41.0f);
    glVertex2f(x+ scale *54.5f, y+ scale *41.0f);
    glVertex2f(x+ scale *54.5f, y+ scale *37.4f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.212, 0.102, 0.047);  // brown
    glVertex2f(x+ scale *40.0f, y+ scale *41.0f);
    glVertex2f(x+ scale *40.0f, y+ scale *44.5);
    glVertex2f(x+ scale *45.0f, y+ scale *44.5f);
    glVertex2f(x+ scale *45.0f, y+ scale *41.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *45.0f, y+ scale *41.0f);
    glVertex2f(x+ scale *45.0f, y+ scale *48.3f);
    glVertex2f(x+ scale *51.0f, y+ scale *48.3f);
    glVertex2f(x+ scale *51.0f, y+ scale *41.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.784, 0.655, 0.533);  // skin
    glVertex2f(x+ scale *51.0f, y+ scale *41.0f);
    glVertex2f(x+ scale *51.0f, y+ scale *44.3f);
    glVertex2f(x+ scale *55.5f, y+ scale *44.3f);
    glVertex2f(x+ scale *55.5f, y+ scale *41.0f);
    glEnd();


}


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

// Function to draw clouds
void drawCloud(float x, float y, float radius) {
    glColor3ub(255, 255, 255); // White for better visibility
    draw_circle(x, y, radius);
    draw_circle(x + radius * 0.8f, y, radius * 1.2f);
    draw_circle(x - radius * 0.8f, y, radius * 1.2f);
}

void draw_baloon()
{
   glColor3ub(255, 255, 255);
   draw_circle(600, 600, 50);
   glColor3ub(194, 112, 3);
   glBegin(GL_QUADS);
   glVertex2f(550, 600);
   glVertex2f(650, 600);
   glVertex2f(640, 500);
   glVertex2f(560, 500);
   glEnd();

   glColor3ub(70, 83, 138);
   glBegin(GL_QUADS);
   glVertex2f(550, 502);
   glVertex2f(645, 502);
   glVertex2f(645, 445);
   glVertex2f(550, 445);
   glEnd();
}
