/*
* GL06TimerFunc.cpp: Translation and Rotation
* Transform primitives from their model spaces to world space (Model Transform).
*/
#include <windows.h> // for MS Windows
#include <GL/glut.h> // GLUT, include glu.h and gl.h
#include <math.h>
#include <cstdio> //for texture

// Texture ID
GLuint textureID;

// global variable
GLfloat angle = 0.0f; // rotational angle of the shapesGLboolean isVisible = true; // Flag to toggle visibility of Mario
GLboolean isVisible = true; // Flag to toggle visibility of Mario
int refreshMills = 10; // refresh interval in milliseconds
float marioX = -1.0f; // Position of Mario moving left to right
float marioSpeed = 0.0001f; // Speed of Mario's movement
float very_slow = -0.1f;   // Starting position for the first cloud
float very_slow2 = 0.1f;  // Starting position for the second cloud
float scaling= 0.0f;
bool scaleFlag = true;
/* Initialize OpenGL Graphics */

void initGL() {
 // Set "clearing" or background color
 glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black and opaque
}

// Function to load a BMP file
bool loadBMP(const char* filename, unsigned char*& data, int& width, int& height) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Failed to open BMP file: %s\n", filename);
        return false;
    }

    // BMP Header
    unsigned char header[54];
    fread(header, sizeof(unsigned char), 54, file);

    // Extract image dimensions
    width = *(int*)&header[18];
    height = *(int*)&header[22];

    // Allocate memory for pixel data
    int imageSize = 3 * width * height;
    data = new unsigned char[imageSize];

    // Read pixel data
    fread(data, sizeof(unsigned char), imageSize, file);
    fclose(file);

    // BMP stores pixels in BGR format; convert to RGB
    for (int i = 0; i < imageSize; i += 3) {
        unsigned char temp = data[i];
        data[i] = data[i + 2];
        data[i + 2] = temp;
    }

    return true;
}

// Initialize OpenGL and set up the texture
void init() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Background color

    // Load BMP texture
    unsigned char* imageData;
    int width, height;
    if (!loadBMP("super_mario_Enemy.bmp", imageData, width, height)) {
        printf("Failed to load BMP texture.\n");
        exit(EXIT_FAILURE);
    }

    // Enable 2D texturing
    glEnable(GL_TEXTURE_2D);

    // Generate a texture ID
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Load the texture into OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);

    // Free the image data
    delete[] imageData;

    // Set up 2D orthographic projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}


/* Called back when timer expired */
void Timer(int value) {
 glutPostRedisplay(); // Post re-paint request to activate display()
 glutTimerFunc(refreshMills, Timer, 0); // next Timer call milliseconds later
}
void drawMario();
void draw_circle(float x1, float y1, double radius);
void drawCloud(float x, float y, float radius);
void draw_baloon();
void drawEnemy();

/* Handler for window-repaint event. Call back when the window first appears and
 whenever the window needs to be re-painted. */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer
    glMatrixMode(GL_MODELVIEW); // To operate on Model-View matrix
    glLoadIdentity(); // Reset the model-view matrix
    // Bind the texture
    glBindTexture(GL_TEXTURE_2D, textureID);

    glPopMatrix(); // Restore the model-view matrix
    glPushMatrix();
    glScalef(scaling,scaling, 1);//glScalef(GLfloat x, GLfloat y, GLfloat z);
    glTranslatef(0.0f, 0.0f, 0.0f); // Translate Mario to the center
    glRotatef(angle, 0.0f, 0.0f, 1.0f); // rotate by angle in degrees
    drawEnemy();
    glPopMatrix();

    // Toggle Mario visibility every 50 frames
    if ((int)(angle / 0.1f) % 5 == 0) {
        isVisible = !isVisible;
    }

    // If Mario is visible, draw him
    if (isVisible) {
        glPushMatrix(); // Save the current matrix state
        glTranslatef(0.7f, -0.3f, 0.0f); // Move Mario to the right and slightly down
        drawEnemy();
        glPopMatrix(); // Restore the matrix state
    }


    // Draw the moving Mario at the bottom of the screen
    glPushMatrix(); // Save the current matrix state
    glTranslatef(marioX, -0.9f, 0.0f); // Position Mario at the bottom (ground)
    drawEnemy();
    glPopMatrix(); // Restore the matrix state

    // Update the position of the moving Mario
    marioX += marioSpeed;

    // If Mario reaches the right edge of the screen, reset his position to the left
    if (marioX > 1.0f) {
        marioX = -1.0f;
    }

    glutSwapBuffers(); // Double buffered - swap the front and back buffers

    // Change the rotational angle after each display()
    angle += 0.1f;
    // Toggle visibility every 50 frames (for example)

    //Scaling mario

    if(scaling>1.00) scaleFlag=false;
    if(scaling< -1.00) scaleFlag=true;

    if(scaleFlag) scaling+= 0.01;
    else scaling-=0.01;

    //isVisible = !isVisible; // Toggle the visibility flag

}
/* Handler for window re-size event. Called back when the window first appears and
 whenever the window is re-sized with its new width and height */
void reshape(GLsizei width, GLsizei height) { // GLsizei for non-negative integer
 // Compute aspect ratio of the new window
 if (height == 0) height = 1; // To prevent divide by 0
 GLfloat aspect = (GLfloat)width / (GLfloat)height;
 // Set the viewport to cover the new window
 glViewport(0, 0, width, height);
 // Set the aspect ratio of the clipping area to match the viewport
 glMatrixMode(GL_PROJECTION); // To operate on the Projection matrix
 glLoadIdentity();
 if (width >= height) {
 // aspect >= 1, set the height from -1 to 1, with larger width
 gluOrtho2D(-1.0 * aspect, 1.0 * aspect, -1.0, 1.0);
 } else {
 // aspect < 1, set the width to -1 to 1, with larger height
 gluOrtho2D(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect);
 }
}
/* Main function: GLUT runs as a console application starting at main() */
int main(int argc, char** argv) {
 glutInit(&argc, argv); // Initialize GLUT
 glutInitDisplayMode(GLUT_DOUBLE); // Enable double buffered mode
 glutInitWindowSize(640, 480); // Set the window's initial width & height - non-square
 glutInitWindowPosition(50, 50); // Position the window's initial top-left corner
 glutCreateWindow("Animation via Idle Function"); // Create window with the given title
 glutDisplayFunc(display); // Register callback handler for window re-paint event
 glutReshapeFunc(reshape); // Register callback handler for window re-size event
 glutTimerFunc(0, Timer, 0); // First timer call immediately
 initGL(); // Our own OpenGL initialization
 glutMainLoop(); // Enter the infinite event-processing loop
 return 0;
}


void drawEnemy(){
    //glBindTexture(GL_TEXTURE_2D, textureID);

    // Draw the textured quad
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-0.5f, -0.5f); // Bottom-left
        glTexCoord2f(1.0f, 0.0f); glVertex2f(0.5f, -0.5f);  // Bottom-right
        glTexCoord2f(1.0f, 1.0f); glVertex2f(0.5f, 0.5f);   // Top-right
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-0.5f, 0.5f);  // Top-left
    glEnd();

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

