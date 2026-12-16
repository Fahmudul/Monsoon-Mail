#include <GL/glut.h>
#include "game.h"

static Game game = {};

static void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawScene(game);
    glutSwapBuffers();
}

static void reshape(int width, int height) {
    int side = width < height ? width : height;
    glViewport((width - side) / 2, (height - side) / 2, side, side);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, WORLD_SIZE, 0, WORLD_SIZE, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    // Static preview positions for the graphics milestone.
    game.cartX = 150;
    game.droneX = 350;
    game.parcel = {250, CART_RIM_Y, CART_RIM_Y, true};
    game.drop = {PIPE_X, 312, 312, true};
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(650, 650);
    glutCreateWindow("Monsoon Mail | Rooftop preview");
    glClearColor(0.09f, 0.15f, 0.20f, 1.0f);
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
