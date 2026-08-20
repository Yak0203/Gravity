#include <iostream>
#include <GLFW/glfw3.h>
#include <math.h>
#include <vector>
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

const float GRAVITY = -9.81f / 20.0f;

GLFWwindow* StartGLFW();

class Object {
    std::vector<float> position = { SCREEN_WIDTH / 2, SCREEN_HEIGHT }; // { x, y }
    GLfloat radius = 10.0f;
    GLint numberOfSides = 50;
    public:
    std::vector<float> velocity = { 0.0f, 0.0f };

    public: 
    Object() = default;

    // Constructor
    Object( std::vector<float> startPosition, GLfloat radius, GLint numberOfSides)
        // Member initialiser
        : position(startPosition), radius(radius), 
            numberOfSides(numberOfSides),  velocity({ 0.0f, 0.0f }) {}

    void drawCircle() {
        GLint numberOfVerticies = numberOfSides + 2;    
        GLfloat doublePI = 2.0f * M_PI;

        std::vector<GLfloat> circleVerticiesX(numberOfVerticies);
        std::vector<GLfloat> circleVerticiesY(numberOfVerticies);
        std::vector<GLfloat> circleVerticiesZ(numberOfVerticies);
    
        circleVerticiesX[0] = position[0];
        circleVerticiesY[0] = position[1];
        circleVerticiesZ[0] = 0.0f;
    
        for (int i = 1; i < numberOfVerticies; i++) {
            GLfloat angle = i * doublePI / numberOfSides; // Calculate the angle once
            circleVerticiesX[i] = position[0] + (radius * cos(angle));
            circleVerticiesY[i] = position[1] + (radius * sin(angle));
            circleVerticiesZ[i] = 0.0f;
        }
    
        GLfloat allCircleVerticies[numberOfVerticies * 3];
        for (int i = 0; i < numberOfVerticies; i++) {
            allCircleVerticies[i * 3] = circleVerticiesX[i];
            allCircleVerticies[(i * 3) + 1] = circleVerticiesY[i];
            allCircleVerticies[(i * 3) + 2] = circleVerticiesZ[i];
        }
    
        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer( 3, GL_FLOAT, 0, allCircleVerticies);
        glDrawArrays( GL_TRIANGLE_FAN, 0, numberOfVerticies);
        glDisableClientState(GL_VERTEX_ARRAY);
    }

    void updatePhysics() {
        // std::cout << "Object Position: (" << position[0] << ", " << position[1] << ")" << std::endl;
        // std::cout << "Object Velocity: (" << velocity[0] << ", " << velocity[1] << ")" << std::endl;

        velocity[1] += GRAVITY; // Apply gravity - Scaled down
            // Apply friction to horizontal velocity
        const float FRICTION = 0.99f; // Friction coefficient
        velocity[0] *= FRICTION;

        position[0] += velocity[0];
        position[1] += velocity[1];

        if (position[1] < 0 || position[1] > SCREEN_HEIGHT) {
            position[1] = (position[1] < 0) ? 0 : SCREEN_HEIGHT;
            velocity[1] *= -0.95;
        }
        if (position[0] < 0 || position[0] > SCREEN_WIDTH) {
            position[0] = (position[0] < 0) ? 0 : SCREEN_WIDTH;
            velocity[0] *= -0.95;
        }
        
    }
} ; 

int main(int, char**) {
    GLFWwindow* window = StartGLFW();

    std::vector<Object> objects = {
        Object({SCREEN_WIDTH / 4, SCREEN_HEIGHT}, 20.0f, 200),
        Object({2 * SCREEN_WIDTH / 4, SCREEN_HEIGHT}, 30.0f, 200),
        Object({3 * SCREEN_WIDTH / 4, SCREEN_HEIGHT}, 40.0f, 200),
    };

    // Set initial horizontal velocities
    objects[0].velocity[0] = 20.0f;  // Move right
    objects[1].velocity[0] = 10.0f; // Move left
    objects[2].velocity[0] = 100.0f;  // Move right slowly

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT); // Clear the screen

        for (Object& object : objects) {
            object.updatePhysics();
            object.drawCircle();
        }


        glfwSwapBuffers(window); // Swap buffers
        glfwPollEvents();        // Poll for events
    }

    glfwTerminate();
    return 0;
}


GLFWwindow* StartGLFW(){
    if (!glfwInit()) {
        std::cout << "OpenGL did not start correctly, panic!" << std::endl;
        return nullptr;
    }

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "gravity_sim", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);

    // Set up the viewport and projection matrix
    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, SCREEN_WIDTH, 0, SCREEN_HEIGHT, -1, 1); // Match screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    return window;
}

