#ifndef MONSOON_MAIL_GAME_H
#define MONSOON_MAIL_GAME_H

const int WORLD_SIZE = 500;
const int CART_HALF_WIDTH = 30;
const int CART_RIM_Y = 65;
const int PIPE_X = 380;
const int PIPE_Y = 390;
const int DRONE_Y = 420;

struct Falling {
    float x, bottom, previousBottom;
    bool active;
};
struct Game {
    float cartX, droneX, droneStep;
    Falling parcel, drop;
    int score, startMs, secondsLeft;
    bool over;
};

void drawScene(const Game& game);
void updateMotion(Game& game);
void moveCart(Game& game, int key);
void checkCatches(Game& game);
void recordCatch(Game& game, int points);

#endif
