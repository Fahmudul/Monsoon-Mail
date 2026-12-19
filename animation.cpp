#include "game.h"

// Logical playfield is 500 x 500 (origin at bottom-left, y increases upward).
// Match these constants with game.h / graphics.cpp once the team finalizes them.
const float DRONE_MIN_X = 40.0f;
const float DRONE_MAX_X = 460.0f;

const float PARCEL_START_Y = 395.0f; // Just below the drone (drone near y = 420)
const float PARCEL_SPEED   = 3.5f;   // Constant downward speed per timer tick

const float PIPE_OUTLET_X  = 380.0f; // Fixed drainpipe outlet x
const float PIPE_OUTLET_Y  = 390.0f; // Fixed drainpipe outlet y
const float DROP_SPEED     = 4.5f;   // Constant downward speed per timer tick

// Move the drone horizontally and reverse direction at the left/right edges.
static void moveDrone(Game& game)
{
    game.droneX += game.droneStep;

    if (game.droneX >= DRONE_MAX_X)
    {
        game.droneX = DRONE_MAX_X;
        if (game.droneStep > 0.0f)
        {
            game.droneStep = -game.droneStep;
        }
    }
    else if (game.droneX <= DRONE_MIN_X)
    {
        game.droneX = DRONE_MIN_X;
        if (game.droneStep < 0.0f)
        {
            game.droneStep = -game.droneStep;
        }
    }
}

// Release one parcel below the drone when inactive, otherwise move it downward.
static void updateParcel(Game& game)
{
    if (!game.parcel.active)
    {
        game.parcel.x = game.droneX;
        game.parcel.bottom = PARCEL_START_Y;
        game.parcel.previousBottom = PARCEL_START_Y;
        game.parcel.active = true;
    }
    else
    {
        game.parcel.previousBottom = game.parcel.bottom;
        game.parcel.bottom -= PARCEL_SPEED;

        if (game.parcel.bottom < 0.0f)
        {
            game.parcel.active = false;
        }
    }
}

// Release one water drop from the fixed drainpipe when inactive, otherwise move it downward.
static void updateDrop(Game& game)
{
    if (!game.drop.active)
    {
        game.drop.x = PIPE_OUTLET_X;
        game.drop.bottom = PIPE_OUTLET_Y;
        game.drop.previousBottom = PIPE_OUTLET_Y;
        game.drop.active = true;
    }
    else
    {
        game.drop.previousBottom = game.drop.bottom;
        game.drop.bottom -= DROP_SPEED;

        if (game.drop.bottom < 0.0f)
        {
            game.drop.active = false;
        }
    }
}

// Called on each tick of the shared GLUT timer owned by main.cpp (Member 4).
void updateMotion(Game& game)
{
    if (game.over)
    {
        return;
    }

    moveDrone(game);
    updateParcel(game);
    updateDrop(game);
}