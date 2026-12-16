#include <GL/glut.h>
#include <cmath>
#include "game.h"

namespace {
void box(float x, float y, float w, float h) {
    glRectf(x, y, x + w, y + h);
}

void oval(float x, float y, float rx, float ry) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 32; ++i) {
        float angle = i * 6.2831853f / 32;
        glVertex2f(x + rx * std::cos(angle), y + ry * std::sin(angle));
    }
    glEnd();
}

void building(int x, int width, int top) {
    glColor3ub(66, 94, 107);
    box(x, 35, width, top - 35);
    glColor3ub(143, 158, 148);
    for (int row = 60; row < top - 12; row += 19)
        for (int col = x + 6; col < x + width - 8; col += 15)
            box(col, row, 6, 8);
}

void rooftop() {
    glBegin(GL_QUADS);
    glColor3ub(202, 192, 162);
    glVertex2i(0, 0); glVertex2i(500, 0);
    glColor3ub(74, 110, 132);
    glVertex2i(500, 500); glVertex2i(0, 500);
    glEnd();
    // Two skyline layers, with a rooftop water tank.
    glColor3ub(126, 149, 151);
    for (int i = 0; i < 14; ++i)
        box(i * 39, 32, 34, 70 + (i * 37) % 80);
    building(-10, 56, 158);
    building(60, 47, 126);
    building(128, 70, 180);
    building(212, 45, 108);
    building(276, 69, 141);
    building(366, 48, 175);
    building(433, 72, 128);
    glColor3ub(56, 80, 89);
    box(145, 180, 3, 12); box(168, 180, 3, 12);
    box(141, 192, 35, 20); oval(158.5f, 212, 17.5f, 4);
    glColor3ub(48, 71, 78);
    box(0, 0, 500, 38);
    glColor3ub(154, 174, 166);
    box(0, 35, 500, 4);
}

void pipe() {
    glColor3ub(51, 76, 83);
    box(PIPE_X - 6, PIPE_Y, 12, 60);
    box(PIPE_X - 6, PIPE_Y + 50, 126, 10);
    glColor3ub(135, 159, 151);
    box(PIPE_X - 3, PIPE_Y + 4, 3, 48);
    box(PIPE_X - 8, PIPE_Y, 16, 5);
}

void drone(float x) {
    glColor3ub(39, 58, 70);
    box(x - 27, DRONE_Y + 2, 54, 4);
    for (int sign = -1; sign <= 1; sign += 2) {
        float motor = x + sign * 24;
        box(motor - 2, DRONE_Y + 3, 4, 9);
        oval(motor, DRONE_Y + 12, 16, 2);
    }
    glColor3ub(245, 173, 70);
    oval(x, DRONE_Y, 17, 9);
    glColor3ub(42, 66, 77);
    box(x - 8, DRONE_Y - 9, 16, 4);
    oval(x + 8, DRONE_Y + 1, 3, 3);
}

void cart(float x) {
    float left = x - CART_HALF_WIDTH;
    glColor3ub(34, 51, 61);
    oval(x - 19, 44, 5, 5); oval(x + 19, 44, 5, 5);
    glColor3ub(33, 107, 111);
    box(left, 48, 2 * CART_HALF_WIDTH, 13);
    glColor3ub(128, 192, 177);
    box(left, 61, 2 * CART_HALF_WIDTH, CART_RIM_Y - 61);
    glColor3ub(238, 220, 177);
    box(x - 8, 51, 16, 7);
}

void parcel(const Falling& item) {
    glColor3ub(133, 77, 41);
    box(item.x - 9, item.bottom, 18, 16);
    glColor3ub(232, 164, 83);
    box(item.x - 8, item.bottom + 1, 16, 14);
    glColor3ub(254, 219, 154);
    box(item.x - 2, item.bottom + 1, 4, 14);
}

void drop(const Falling& item) {
    glColor3ub(31, 114, 159);
    glBegin(GL_TRIANGLES);
    glVertex2f(item.x, item.bottom + 18);
    glVertex2f(item.x - 5, item.bottom + 6);
    glVertex2f(item.x + 5, item.bottom + 6);
    glEnd();
    oval(item.x, item.bottom + 6, 5, 6);
    glColor3ub(166, 224, 233);
    oval(item.x - 1.5f, item.bottom + 7, 1, 2);
}
} // namespace

void drawScene(const Game& game) {
    rooftop();
    pipe();
    drone(game.droneX);
    if (game.parcel.active) parcel(game.parcel);
    if (game.drop.active) drop(game.drop);
    cart(game.cartX);
}
