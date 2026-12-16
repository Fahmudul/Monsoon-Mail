# Monsoon Mail | Shared AI rulebook
Read this first. Everything needed to propose a member's first change fits in this file. The optional COURSE_REFERENCE.md contains the lecture text, PDF text and original C++ listings for detailed questions. The starter repository, when available, is the authority on actual file names and declarations. A chat assistant can only see files or text supplied to that chat.

## Paste this into a fresh GPT or Claude chat
> I am Member [1/2/3/4] of Monsoon Mail. Read this rulebook. My current assigned source and shared header follow [paste them, or say "starting from the suggested contract"]. Implement only my member's part in beginner-level C++/GLUT. Give the filename, readable code, one manual check, and a short explanation I can give in class. If a teammate owns a dependency, use the shared declaration and tell me which teammate supplies it. Do not generate their implementation. Match existing code when supplied. Never claim to have built or tested code you have not run.

## What the faculty and team agreed
Faculty requires animation, an event and collision. The team chose a single-screen 2D rooftop game in Dhaka. A drone moves sideways and drops parcels. A pipe releases water drops. Left/right move a cart. Catch a parcel for +1, water for -1, miss for 0. Start at zero, show score and remaining time, stop at 60 seconds and show final score. R after game over starts fresh. Use C++ with the course's Code::Blocks and GLUT setup. Stay within this design. Sound, menus, extra levels, third-party engines and external assets add work outside the approved design.

## A shared contract for the first build
These are suggested team defaults, not lecture requirements. Adopt them once in the starter or follow the leader's published equivalents. Keep one main, one window, one recurring GLUT timer, one parcel and one drop. Each member edits one implementation file. The leader owns the header, project file, callback registration and integration.

Use a logical 500 by 500 playfield, origin bottom left, y increasing upward. Keep the same projection when resizing. The cart centre is cartX, its opening runs from cartX-30 to cartX+30 at y=65. Limit cartX to 30..470. Falling objects store centre x and bottom y. Use the centre x at rim crossing for the catch. Draw the pipe outlet at (380,390), drone near y=420 and release parcels immediately below it. Put dimensions in game.h so artwork, motion and catches use the same values.

Suggested shared declarations for game.h (leader supplies this file once, with an include guard). Functions that take Game by reference all use the same state owned by main.cpp.

```cpp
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
void drawScene(const Game& game);       // graphics.cpp
void updateMotion(Game& game);          // animation.cpp
void moveCart(Game& game, int key);     // controls.cpp
void checkCatches(Game& game);          // controls.cpp
void recordCatch(Game& game, int points); // main.cpp
```

| Member / branch | Deliverable | A passing check |
|---|---|---|
| 1 / graphics | graphics.cpp draws roof, pipe, drone, cart and active objects. Draw background first. Use the same rim and object anchors as controls. Leader draws text afterwards. | Put a parcel at the rim. Its bottom visually touches the opening. |
| 2 / animation | animation.cpp advances drone and falling objects. Reverse at edges. On release set both bottom values to the release height. On later ticks save old bottom before moving down. Spawn only when inactive. | Parcel starts under drone and drop under pipe. Their x stays fixed while falling. |
| 3 / controls | controls.cpp moves cart one step on each left/right event, clamps it and detects catches after motion. For each active object check previousBottom > rim and bottom <= rim and centre x inside the opening (edges included). Deactivate before calling recordCatch once. Clear misses when below the playfield. | A fast object crossing the rim still counts. A miss changes nothing. The same catch never scores twice. |
| 4 / game-round | main.cpp initialises OpenGL, callbacks and state, implements score, HUD, timing and reset. Keep drawing and updating separate. | At 60 seconds movement and scoring freeze. Restart clears old objects, recentres cart, resets drone, score and clock. |

Leader initialises a fresh Game to zero, then sets cartX=250, droneX=60, droneStep positive, startMs to glutGet(GLUT_ELAPSED_TIME), secondsLeft=60. On each timer callback first calculate elapsed time from startMs. At the deadline set secondsLeft=0 and over=true. During play updateMotion then checkCatches. Request redisplay and re-register the timer once. R resets state without starting a second timer. Drawing clears once, draws scene then HUD and swaps buffers once. Arrow callbacks delegate to moveCart only during play.

Work on your own branch from the shared starter. Open the cloned .cbp in Code::Blocks, build and run, commit your assigned changes, then push and open a pull request to main. First integration demo: catch one parcel and watch 0 become 1.

## Course examples to adapt
* OpenGL Sample Code.pdf compares two coloured lines. One uses (-0.5,-0.5) to (0.5,0.5); the other sets gluOrtho2D(0,400,0,400) and draws from (100,300) to (300,100). Pick one coordinate system throughout the game.
* Animation_Code.zip: Animation.cpp moves a shape by updating an offset on a 20 ms timer. Animation_Pixel.cpp uses a 500-unit orthographic world. Rotation_Idle.cpp updates an angle from an idle callback; Rotation_Timer.cpp uses a timer. Copy the timer pattern into the leader's loop. Use glPushMatrix and glPopMatrix around a local translation or rotation so the next shape retains its own position.
* Event_Collision_Music_Text.zip: Event_Listener.cpp demonstrates the integer special-key callback for GLUT_KEY_LEFT/RIGHT, the unsigned-char callback for ordinary keys, and mouse coordinates converted with windowHeight-mouseY. Adapt the two keyboard paths for movement and restart.
* Collision.cpp animates two spheres with a flag and a position threshold (x1 >= -0.35). It illustrates a visible response to contact. Our moving cart needs the rim-crossing rule above. Collision_With_Music.cpp extends the demo with Windows sound; the game uses visual score feedback.
* Text_Rendering.cpp positions a bitmap string with glRasterPos3f and loops over characters with glutBitmapCharacter. Use this for score, time and the result. That standalone example uses single buffering and glFlush. The animation examples use glutSwapBuffers; select GLUT_DOUBLE | GLUT_RGB for the integrated game.
* openglportable-64bit.zip supplies course tooling including freeglut headers and DLLs. Use the team's working Code::Blocks project and matching compiler/library architecture. Portable tooling is not a source module to merge.

Small patterns adapted from the samples (inside the appropriate existing functions):

```cpp
// Member 1: one coloured line. Set colour before vertices.
glColor3f(0.3f, 0.6f, 0.9f);
glBegin(GL_LINES);
glVertex2f(30, 40);
glVertex2f(470, 40);
glEnd();

// Leader: register these once during setup.
glutSpecialFunc(specialKeyboard); // void specialKeyboard(int key, int x, int y)
glutKeyboardFunc(keyboard);       // void keyboard(unsigned char key, int x, int y)
glutTimerFunc(20, tick, 0);       // void tick(int value)

// Leader: draw a string after positioning the raster cursor.
glRasterPos2f(12, 475);
for (const char* p = label; *p; ++p)
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
```

## Semester map for explanations and viva
* Intro - CG covers the syllabus, lab work and assessment. Slide 10 lists groups of 2-4, hard-copy proposal and report, attendance on time by all members, and no required slides. A group laptop is allowed if a lab computer is unavailable.
* L1 Image Representation covers pixels, raster grids versus vector geometry, additive RGB, complementary CMY, direct colour versus palette indices, CRT and halftoning. Normalised cyan is 1-R/255 for an 8-bit red value; other channels follow similarly. Use normalised RGB with glColor3f.
* L2 Scan Conversion (Line), its Line Notes and Circle Notes explain how continuous shapes select pixels. DDA takes max(abs(dx),abs(dy)) steps, adds fractional increments and rounds coordinates. Midpoint line drawing chooses the next pixel using an integer decision value; for a shallow rising line the initial value is 2dy-dx. The circle algorithm starts at (0,r), chooses between east and southeast and mirrors an octant into eight positions. GLUT/OpenGL primitives suffice for the game.
* L3 2D Transformation Part 1 derives translation, scaling, clockwise and anticlockwise rotation, homogeneous coordinates and reflection. Translation adds offsets, scaling multiplies each coordinate. A positive rotation gives (x cos a - y sin a, x sin a + y cos a). Part 2 applies these to worked problems and adds reflection and shear. Reflection about the x-axis negates y; x-shear adds a multiple of y to x. Moving the drone illustrates translation.
* L3 3D Transformation extends translation, scaling and axis rotation to space, using 4-component homogeneous points. The game uses a flat orthographic view.
* L4 Bezier Curves covers control points, Bernstein blending, degree, endpoints, convex hull, reversal, weights and closed curves. A quadratic blends P0,P1,P2 with (1-t)^2, 2t(1-t), t^2 for t in [0,1]. Slides 24-26 use (4,2), (8,8), (16,4). The drone can follow a straight line.
* L5 Clipping covers point, line and polygon clipping, with derivation and worked examples of Cohen-Sutherland line clipping. Compare endpoints' outside-region bits: both zero accepts; shared outside bits reject; otherwise intersect a window boundary and repeat. Cart edge clamping is a simpler movement constraint.
* L6 Hidden Surface Removal covers painter's back-to-front order, ambiguous overlaps, per-pixel Z-buffer depth tests and BSP tree splitting/traversal. Simple back-to-front drawing is enough for roof, falling objects, cart and HUD.
