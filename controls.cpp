#include <GL/glut.h>
#include <algorithm>
#include "game.h"

void moveCart(Game& game, int key) {
    if (game.over) return;
    const float step = 10.0f;
    if (key == GLUT_KEY_LEFT)
        game.cartX = std::max(float(CART_HALF_WIDTH), game.cartX - step);
    else if (key == GLUT_KEY_RIGHT)
        game.cartX = std::min(float(WORLD_SIZE - CART_HALF_WIDTH), game.cartX + step);
}

static void checkObject(Game& game, Falling& item, int points) {
    if (!item.active) return;
    const bool crossedRim = item.previousBottom > CART_RIM_Y && item.bottom <= CART_RIM_Y;
    const bool insideCart = item.x >= game.cartX - CART_HALF_WIDTH
                         && item.x <= game.cartX + CART_HALF_WIDTH;
    if (crossedRim && insideCart) {
        item.active = false;
        recordCatch(game, points);
    } else if (item.bottom < 0) {
        item.active = false;
    }
}

void checkCatches(Game& game) {
    if (game.over) return;
    checkObject(game, game.parcel, 1);
    checkObject(game, game.drop, -1);
}
