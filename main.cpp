#include <GL/glut.h>
#include "game.h"

static Game game = {};

void recordCatch(Game& state, int points) {
    state.score += points;
}

static void onArrow(int key, int, int) {
    moveCart(game, key);
    glutPostRedisplay();
}

static void tick(int) {
    updateMotion(game);
    checkCatches(game);
    glutPostRedisplay();
    glutTimerFunc(20, tick, 0);
}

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
    game.cartX = WORLD_SIZE / 2;
    game.droneX = 60;
    game.droneStep = 2;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(650, 650);
    glutCreateWindow("Monsoon Mail | Controls preview");
    glClearColor(0.09f, 0.15f, 0.20f, 1.0f);
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutSpecialFunc(onArrow);
    glutTimerFunc(20, tick, 0);
    glutMainLoop();
    return 0;
}
