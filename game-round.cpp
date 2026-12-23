#include <GL/glut.h>
#include <cstdio>
#include "game.h"

const int ROUND_SECONDS = 60;

void renderBitmapString(float x, float y, float z,
                        void *font, const char *text)
{
    const char *c;
    glRasterPos3f(x, y, z);
    for (c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}

void resetGame(Game& game)
{
    game.cartX = WORLD_SIZE / 2.0f;
    game.droneX = 60.0f;
    game.droneStep = 2.0f;

    game.parcel = {};
    game.drop = {};

    game.score = 0;
    game.secondsLeft = ROUND_SECONDS;
    game.startMs = glutGet(GLUT_ELAPSED_TIME);
    game.over = false;
}

void recordCatch(Game& game, int points)
{
    if (game.over) return;
    game.score += points;
}

void updateRound(Game& game)
{
    if (game.over) return;

    int elapsedSec = (glutGet(GLUT_ELAPSED_TIME) - game.startMs) / 1000;
    game.secondsLeft = ROUND_SECONDS - elapsedSec;

    if (game.secondsLeft <= 0)
    {
        game.secondsLeft = 0;
        game.over = true;
    }
}

void drawHUD(const Game& game)
{
    char scoreText[32];
    char timeText[32];

    sprintf(scoreText, "Score: %d", game.score);
    sprintf(timeText, "Time: %ds", game.secondsLeft);

    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(15.0f, WORLD_SIZE - 28.0f, 0.0f,
                       GLUT_BITMAP_HELVETICA_18, scoreText);
    renderBitmapString(WORLD_SIZE - 110.0f, WORLD_SIZE - 28.0f, 0.0f,
                       GLUT_BITMAP_HELVETICA_18, timeText);

    if (game.over)
    {
        char finalText[40];
        sprintf(finalText, "Final Score: %d", game.score);

        glColor3f(0.08f, 0.12f, 0.16f);
        glRectf(120.0f, 190.0f, 380.0f, 310.0f);

        glColor3f(1.0f, 0.85f, 0.35f);
        renderBitmapString(195.0f, 272.0f, 0.0f,
                           GLUT_BITMAP_TIMES_ROMAN_24, "GAME OVER");

        glColor3f(1.0f, 1.0f, 1.0f);
        renderBitmapString(180.0f, 240.0f, 0.0f,
                           GLUT_BITMAP_HELVETICA_18, finalText);
        renderBitmapString(160.0f, 208.0f, 0.0f,
                           GLUT_BITMAP_HELVETICA_12, "Press R to Restart");
    }
}
