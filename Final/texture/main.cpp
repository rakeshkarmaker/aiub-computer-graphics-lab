#include <windows.h>
#include <GL/glut.h>
#include <cstdio>

// Texture ID
GLuint textureID;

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

// Display function to render the quad with texture
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Bind the texture
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Draw the textured quad
    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(-0.5f, -0.5f); // Bottom-left
        glTexCoord2f(1.0f, 0.0f); glVertex2f(0.5f, -0.5f);  // Bottom-right
        glTexCoord2f(1.0f, 1.0f); glVertex2f(0.5f, 0.5f);   // Top-right
        glTexCoord2f(0.0f, 1.0f); glVertex2f(-0.5f, 0.5f);  // Top-left
    glEnd();

    glutSwapBuffers();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Textured Quad - BMP");

    init(); // Initialize OpenGL and set up the texture

    glutDisplayFunc(display); // Set display callback
    glutMainLoop();           // Enter the event-processing loop
    return 0;
}
