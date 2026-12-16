# Monsoon Mail | Optional course reference

Use the small rulebook for coding. Search this appendix by original filename and slide or page number. Slide text is grouped by paragraph; image-only diagrams and equations require the original page for exact visual details. PDF tables and equations can lose alignment in extraction. Standalone sample programs each have their own main.

## Animation_Code.zip

### Animation.cpp

```cpp
#include <GL/glut.h>

float _move = 0.0f;

void drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    glColor3f(1.0f, 0.0f, 0.0f);

    glTranslatef(_move, 0.0f, 0.0f);

    glBegin(GL_QUADS);
        glVertex2f(0.1f, 0.0f);
        glVertex2f(0.5f, 0.0f);
        glVertex2f(0.5f, 0.2f);
        glVertex2f(0.1f, 0.2f);
    glEnd();

    glutSwapBuffers();
}

void update(int value)
{
    _move += 0.02f;

    if (_move > 1.3f)
        _move = -1.0f;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Transformation");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glutDisplayFunc(drawScene);
    glutTimerFunc(20, update, 0);

    glutMainLoop();

    return 0;
}
```

### Animation_Pixel.cpp

```cpp
#include <GL/glut.h>

float _move = 0.0f;

void drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glColor3f(1.0f, 0.0f, 0.0f);

    glTranslatef(_move, 0.0f, 0.0f);

    glBegin(GL_QUADS);
        glVertex2f(100, 100);
        glVertex2f(100, 150);
        glVertex2f(150, 150);
        glVertex2f(150, 100);
    glEnd();

    glutSwapBuffers();
}

void update(int value)
{
    _move += 10;

    if (_move > 500)
        _move = 0;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Transformation");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    glutDisplayFunc(drawScene);
    glutTimerFunc(20, update, 0);

    glutMainLoop();

    return 0;
}
```

### Rotation_Idle.cpp

```cpp
#include <GL/glut.h>

float i = 0.0f;

void drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    glRotatef(i, 0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(0.1f, 0.1f);
        glVertex2f(0.6f, 0.1f);
        glVertex2f(0.6f, 0.5f);
        glVertex2f(0.1f, 0.5f);
    glEnd();

    glutSwapBuffers();
}

void update()
{
    i += 0.2f;

    if(i >= 360.0f)
        i = 0.0f;

    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Rotation Animation");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glutDisplayFunc(drawScene);
	
    glutIdleFunc(update);

    glutMainLoop();

    return 0;
}
```

### Rotation_Timer.cpp

```cpp
#include <GL/glut.h>

float i = 0.0f;

void drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    glRotatef(i, 0.0f, 0.0f, 1.0f);

    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(0.1f, 0.1f);
        glVertex2f(0.6f, 0.1f);
        glVertex2f(0.6f, 0.5f);
        glVertex2f(0.1f, 0.5f);
    glEnd();

    glutSwapBuffers();
}

void update(int value)
{
    i += 0.2f;

    if(i >= 360.0f)
        i = 0.0f;

    glutPostRedisplay();

    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Rotation Animation");
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glutDisplayFunc(drawScene);

    glutTimerFunc(20, update, 0);

    glutMainLoop();

    return 0;
}
```

## Event_Collision_Music_Text.zip

### Event_Listener.cpp

```cpp
#include <GL/glut.h>

float x = 300.0f;
float y = 300.0f;

float red = 1.0f;
float green = 0.0f;
float blue = 0.0f;

int windowWidth = 600;
int windowHeight = 600;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(red, green, blue);
    glBegin(GL_QUADS);
        glVertex2f(x - 30, y - 30);
        glVertex2f(x + 30, y - 30);
        glVertex2f(x + 30, y + 30);
        glVertex2f(x - 30, y + 30);
    glEnd();

    glFlush();
}

// Mouse interaction
void mouse(int button, int state, int mouseX, int mouseY)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        x = mouseX;
        y = windowHeight - mouseY;

        glutPostRedisplay();
    }
}

// Keyboard interaction
void keyboard(unsigned char key, int mouseX, int mouseY)
{
    switch (key)
    {
        case 'r':
        case 'R':
            red = 1.0f;
            green = 0.0f;
            blue = 0.0f;
            break;

        case 'g':
        case 'G':
            red = 0.0f;
            green = 1.0f;
            blue = 0.0f;
            break;

        case 'b':
        case 'B':
            red = 0.0f;
            green = 0.0f;
            blue = 1.0f;
            break;

        // ESC key
        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

// Special keyboard interaction (arrow keys)
void specialKeyboard(int key, int mouseX, int mouseY)
{
    switch (key)
    {
        case GLUT_KEY_UP:
            y += 10;
            break;

        case GLUT_KEY_DOWN:
            y -= 10;
            break;

        case GLUT_KEY_LEFT:
            x -= 10;
            break;

        case GLUT_KEY_RIGHT:
            x += 10;
            break;
    }

    glutPostRedisplay();
}

// Reshape function
void reshape(int width, int height)
{
    windowWidth = width;
    windowHeight = height;

    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Mouse and Keyboard Interaction");

    glClearColor(1.0, 1.0, 1.0, 1.0);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}
```

### Collision.cpp

```cpp
#include<GL/glut.h>

float x1 = -2.0, x2 = 2.0;
static int flag = 1;

void reshape(int w, int h)
{
    if(h == 0)
        h = 1;

    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w/h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void drawBall_1()
{
    glColor3f(1.0,0.0,0.0);
    glPushMatrix();
    glTranslatef(x1,0.0,-5.0);
    glutSolidSphere(0.4,20,20);
    glPopMatrix();
}

void drawBall_2()
{
    glColor3f(0.0,0.0,1.0);
    glPushMatrix();
    glTranslatef(x2,0.0,-5.0);
    glutSolidSphere(0.4,20,20);
    glPopMatrix();
}

void update(int value)
{
    if(flag)
    {
        x1 += 0.01;
        x2 -= 0.01;

        if(x1 >= -0.35)
        {
            x1 = -0.35;
            x2 = 0.35;
            flag = 0;
        }
    }
    else
    {
        x1 -= 0.01;
        x2 += 0.01;

        if(x1 <= -2.0)
        {
            x1 = -2.0;
            x2 = 2.0;
            flag = 1;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(15,update,0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawBall_1();
    drawBall_2();

    glutSwapBuffers();
}

int main(int argc,char **argv)
{
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(400, 400);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Collision Window");
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(15,update,0);
    glutMainLoop();

    return 0;
}
```

### Collision_With_Music.cpp

```cpp
#include<windows.h>
#include<cstdio>
#include <GL/glut.h>

float x1 = -2.0, x2 = 2.0;
static int flag = 1;

void reshape(int w, int h)
{
    if(h == 0)
        h = 1;

    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w/h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void drawBall_1()
{
    glColor3f(1.0,0.0,0.0);
    glPushMatrix();
    glTranslatef(x1,0.0,-5.0);
    glutSolidSphere(0.4,20,20);
    glPopMatrix();
}

void drawBall_2()
{
    glColor3f(0.0,0.0,1.0);
    glPushMatrix();
    glTranslatef(x2,0.0,-5.0);
    glutSolidSphere(0.4,20,20);
    glPopMatrix();
}

void update(int value)
{
    if(flag)
    {
        x1 += 0.01;
        x2 -= 0.01;

        if(x1 >= -0.35)
        {
            x1 = -0.35;
            x2 = 0.35;
            flag = 0;
            // PlaySound() does not natively support MP3 files.
            // It is designed to play WAV audio files.
            // Put the car_impact.wav in your project "bin\Debug" folder.
            PlaySound("car_impact.wav", NULL, SND_ASYNC|SND_FILENAME);
        }
    }
    else
    {
        x1 -= 0.01;
        x2 += 0.01;

        if(x1 <= -2.0)
        {
            x1 = -2.0;
            x2 = 2.0;
            flag = 1;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(15,update,0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawBall_1();
    drawBall_2();

    glutSwapBuffers();
}

int main(int argc,char **argv)
{
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(400, 400);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Collision Window");
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(15,update,0);
    glutMainLoop();

    return 0;
}
```

### Text_Rendering.cpp

```cpp
#include <GL/glut.h>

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

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0f, 0.0f, 0.0f);
    renderBitmapString(-0.1f, 0.0f, 0.0f,
                       GLUT_BITMAP_TIMES_ROMAN_24, "Hello");
    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(400, 400);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Text Window");
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
```

## Intro - CG.pptx

### Slide 1

Computer Graphics
Fall 2026-2027
Department of Computer Science
Faculty of Science and Technology
American International University-Bangladesh

### Slide 2

Introduction of Lecturer
Md. Naimur Islam
Lecturer
Department of Computer Science
Faculty of Science & Technology
American International University-Bangladesh (AIUB)
Office: D Building, Level: 6, Room: DS0601F
Email: naimur.islam@aiub.edu
TSF: TBA

### Slide 3

Introduction of Lecturer
MSc in Computer ScienceMajor: Intelligent Systems, Visualization and Scientific ComputingRPTU Kaiserslautern-Landau, Germany
MSc in Computer ScienceMajor: Intelligent SystemsAmerican International University-Bangladesh
BSc in Computer Science & EngineeringAmerican International University-Bangladesh

### Slide 4

Class Rules
No exam eligibility if attendance is below 80% (Theory and Lab).
No attendance will be recorded after 20 minutes from the start of class.
Please maintain silence during lecture time.
Questions are welcomed and encouraged.
If you already know the material being discussed, please give other students a chance to understand it.

### Slide 5

Lab Rules
Task Explanation → I will explain the assigned task.
Work on Solution → Work individually or collaboratively (unless instructed otherwise).
Ask for Help → Ask questions or seek guidance anytime.
Check & Grade → Your work will be checked and graded individually.
Solution Discussion → The solution will be explained after checking.
Late Submission → Unfinished work may be submitted by midnight; 2 attempts for Midterm & 2 for Final.

### Slide 6

Important Reminders & Responsibilities
Unresolved Problems: Discuss questions or problems during consultation hours, via Teams or email.
Missed Evaluations/Classes: Inform me immediately via consultation hours, Teams or email. In unavoidable circumstances, a guardian/friend may inform me.
Probation Students: Meet with me once every two weeks; schedule your consultation time accordingly.
Academic Integrity: Dishonesty, plagiarism, misconduct, or misbehavior will not be tolerated and may result in mark deductions, an F grade, or disciplinary action.
Stay Updated: Regularly check the AIUB website and portal for notices, regulations, announcements, and important deadlines.

### Slide 7

Course Contents
Introduction to Computer Graphics
Scan Conversion for Line
Scan Conversion for Circle & Ellipse
2D Transformations,
Homogeneous Co-ordinate System
3D Transformations
Projection/Viewing
Clipping
Lighting and Shading
Hidden Surface Removal
Fractal
Bezier Curves
Animation

### Slide 8

Reference Materials
Schaum's Outline of Theory & Problems of Computer Graphics.
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Third Edition
Schreiner et. al., OpenGL Programming Guide, Eighth Edition, also known as "The Red Book".
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.
Helpful link for Problem Solving: https://nehe.gamedev.net/
Fundamentals of Computer Graphics - rik Reinhard, Kelvin Sung, Michael Ashikhmin, Michael Gleicher, Peter Shirley.
Computer Graphics Using Open GL - Francis Hill
Lecture notes will be provided online at the course website weekly.

### Slide 9

Course Evaluation Policy
Mid Term
Attendance:		10%
Quiz:			20% (Best of 2)
Theory Performance:	10%
Lab Performance:	20%
Term Exam:		40%
Total:			100%
Final Term
Attendance:		10%
Quiz: 			20% (Best of 2)
Theory Performance:	10%
Lab Performance:	20%
Final Project:		40%
Total:			100%
Grand Total 100% = 40% of Midterm + 60% of Final Term

### Slide 10

Project Evaluation Policy
Group: 2-4 students.
Laptop: 1 per group only if no lab computer is available.
Proposal: Hard copy.
Report: Hard copy.
Attendance: All group members must be present on time.
Slides: Not required.

### Slide 11

Grading System
I - IncompleteRequirements incomplete despite satisfactory performance/attendance.Complete pending requirements within the deadline or drop; otherwise I → F.
UW - Unofficial WithdrawalAttendance below 80% or failure to meet course requirements.Apply for course drop within the deadline; otherwise UW → F.
W - WithdrawalCourse drop is officially approved.
F - FailMinimum passing marks not achieved.Retake the course in a future semester.
Course dropping is restricted for students on academic probation and requires approval under the probation guidelines.
For more details: https://www.aiub.edu/academic-regulations/grading-system

### Slide 12

Thank You!Any Questions?

## L1. Image Representation.pptx

### Slide 1

L1: Image Representation
Fall 2026-2027
Md. Naimur Islam
Lecturer, Department of Computer Science
American International University-Bangladesh

### Slide 2

Pixel
A pixel is the smallest addressable element of a digital image or display.
It represents a single point of color in an image.
Each pixel has a specific position (x, y) and color value.
A digital image is formed by arranging many pixels in a grid.
The number of pixels determines the resolution of an image.
Example:
A 1920 × 1080 image contains 2,073,600 pixels.
Key idea:
Image = Collection of Pixels arranged in a 2D grid

### Slide 3

Pixel

### Slide 4

Raster Image
A raster image is a digital image made up of a grid of individual pixels, where each pixel stores a color value.
Made of pixels arranged in rows and columns.
Each pixel has a specific position and color.
Image quality depends on resolution.
Common formats: JPEG, PNG, GIF, BMP, TIFF.
Commonly used for photographs and complex images.

### Slide 5

Raster Image
Advantages:
Excellent for photographs and realistic images.
Can represent millions of colors and fine details.
Widely supported by image-editing software.
Disadvantages:
Enlarging the image can cause pixelation and loss of quality.
File size can be large, especially for high-resolution images.
Resolution-dependent.

### Slide 6

Vector Image
A vector image is a graphic created using mathematical descriptions of shapes, such as lines, curves, circles, and polygons.
Made of geometric objects, rather than individual pixels.
Objects are defined using mathematical equations and coordinates.
Can be scaled to any size without losing quality.
Common formats: SVG, AI, EPS, PICT.
Commonly used for logos, icons, diagrams, and illustrations.

### Slide 7

Vector Image
Advantages:
Can be scaled up or down without losing quality.
Usually requires less storage for simple graphics.
Individual objects can be easily edited and manipulated.
Resolution-independent.
Disadvantages:
Not well suited for photographs or highly detailed natural images.
Complex vector graphics can require many objects and become difficult to manage.
Rendering complex vector graphics may require more computation.

### Slide 8

Raster Image vs Vector Image

### Slide 9

Raster Image vs Vector Image
Feature
Raster Image
Vector Image
Basic element
Pixel
Geometric object
Representation
Grid of pixels
Mathematical description
Scaling
Loses quality when enlarged
No loss of quality
Resolution
Resolution-dependent
Resolution-independent
Best suited for
Photos, realistic images
Logos, icons, diagrams
Examples
JPEG, PNG, BMP
SVG, AI, EPS

### Slide 10

RGB Color Model
The RGB color model represents colors using three primary colors: Red (R), Green (G), and Blue (B).
Each color component has an intensity value from 0 to 1.	0 → color is off	1 → color is at maximum intensity
Different combinations of R, G, and B produce different colors.
RGB uses an additive color process: we start with black and add light of different colors.
Commonly used in computer monitors, TVs, cameras, and digital displays.

### Slide 11

CMY Color Model
The CMY color model represents colors using three complementary colors: Cyan (C), Magenta (M), and Yellow (Y).
Each component has an amount from 0 to 1.
CMY uses a subtractive color process: we start with white and subtract light by adding ink.
The three primary components are:	Cyan (C) → subtracts Red	Magenta (M) → subtracts Green	Yellow (Y) → subtracts Blue
Commonly used in printers and printing systems.

### Slide 12

Color Range
The range of color values that a graphics system can represent or display.
3-bit Color
1 bit for Red, 1 bit for Green, and 1 bit for Blue.
Each component has 2 intensity levels: 0 (off) or 1 (on).
Total colors:
2 × 2 × 2 = 2³ = 8 colors
24-bit True Color
8 bits for Red + 8 bits for Green + 8 bits for Blue
Each component has 256 intensity levels.
Total possible colors:
256 × 256 × 256 = 2²⁴ = 16,777,216 colors (~16.7 million)

### Slide 13

Relation Between RGB & CMY

### Slide 14

RGB  CMY
C	= 1 – ( R / 255 )
M	= 1 – ( G / 255 )
Y	= 1 – ( B / 255 )
CMY  RGB
R	= ( 1 – C ) * 255
G	= ( 1 – M ) * 255
B	= ( 1 – Y ) * 255

### Slide 15

Direct Coding
Direct coding represents the color of each pixel by directly storing its color components using a fixed number of bits.
A fixed number of bits is allocated to each pixel.
The bits directly encode the intensity of the color components.
More bits → more possible colors and finer color variations.
Requires significant storage space, especially for 24-bit images.

### Slide 16

Lookup Table
A lookup table represents pixel colors indirectly. Each pixel stores an index that refers to a color stored in a separate color table.
Each pixel stores an index, not the actual RGB color.
The index points to an entry in the lookup table.
Each table entry contains the corresponding RGB color value.
The table of colors is called a Color Map or Palette.

### Slide 17

Color Palette vs Color Map
Color Palette: A collection of predefined colors available for use in an image or graphics application.
Answers: Which colors are available in the collection?
Color Map: A mapping that associates color indices or data values with specific colors, typically using a lookup table or color scale.
Answers: Which color corresponds to a given index or value?
Note: The terms Color Palette and Color Map are sometimes used interchangeably in computer graphics.

### Slide 18

Display Monitor (CRT)

### Slide 19

Halftone
Halftone is a technique used to represent continuous tones using a pattern of small dots of different sizes, shapes or densities.
Printers generally cannot reproduce every continuous shade directly.
An image is divided into small halftone cells.
Each cell contains dots of different sizes.
Larger dots → darker areas
Smaller dots → lighter areas
From a normal viewing distance, our eyes blend the dots and perceive continuous shades.
Halftone generates a gradient-like effect.

### Slide 20

Halftone

### Slide 21

Thank You!Any Questions?

## L2. Scan Conversion (Circle) Notes.pdf

### Page 1

```text
                                   Scan Conversion (Circle)



                                                 Md. Naimur Islam

                                   Lecturer, Department of Computer Science

                                 American International University-Bangladesh



Bresenham’s Midpoint Circle Algorithm



Bresenham’s Midpoint Circle Algorithm is an incremental rasterization algorithm used to draw a circle on a pixel grid. It

determines which pixels best approximate the circle’s boundary using integer arithmetic and a decision parameter. The main

idea is to evaluate the midpoint between two candidate pixels to decide which pixel should be plotted next. The algorithm

avoids calculating square roots or evaluating the circle equation from scratch at every step. Instead, it updates a decision

parameter using simple arithmetic.



Circle Equation:

A circle with radius R and center at the origin (0, 0) is represented by:



         x2 + y2 = R2



Here, x and y are the coordinates of a point on the circle, and the circle function is defined as follows:



         f (x, y) = x2 + y2 − R2



If f (x, y) = 0, the point is on the circle.

f (x, y) > 0, the point is outside of the circle.

f (x, y) < 0, the point is inside of the circle.



For a circle centered a point other than the origin, (xc, yc), we can calculate the circle points relative to the origin and

then translate them to the actual center by adding the center coordinates:



         X = xc + x, Y = yc + y



Here, (x, y) represents the relative coordinates calculated by the algorithm, while (X, Y ) represents the corresponding pixel

coordinates on the screen.



Eight-Way Symmetry of a Circle:

A circle is symmetric in all four quadrants and across the two diagonal directions. Therefore, if we calculate a point (x, y) in

one octant, we can obtain seven other corresponding points without calculating them separately.



The eight symmetric points are:



(±x, ±y), (±y, ±x)



For example, if the calculated point is (3, 8), its

eight symmetric positions are:



(3, 8),        (8, 3)

(3, −8),     (8, −3)

(−3, 8),     (−8, 3)

(−3, −8),  (−8, −3)



                                                        Figure 1: 8-way symmetry of a circle.



Thus, the algorithm only needs to calculate points along one octant of the circle. Each calculated point can then gen-

erate the other seven points.



                                                     1
```

### Page 2

```text
Derivation:

If we consider (xp, yp) a point of the first octant, where 0 ≤ x ≤ y and begin at the top of the circle at (0, R) and move

toward the line x = y, At each step, we increase xp by one. The next pixel must be one of two candidates:



East (E):         (xp + 1, yp) ⇒ increase xp, keep yp unchanged.

South-East (SE):  (xp + 1, yp − 1) ⇒ increase xp, decrease yp.



At pixel (xp, yp), the midpoint between the two candidates pixels is:



                          1

         (xp + 1, yp − 2 )

The decision parameter Dstart is the value of the

circle function at the midpoint:



                               1

Dstart = f (xp + 1, yp − 2 )



                             1

        = f (0 + 1, R − )



                             2

        = 12 + (R − 1 )2 − R2



                          2

        = 1 + R2 − 2.R. 1 + ( 1 )2 − R2



                              22

                       1

        =1−R+

                       4

            5

        = −R

            4

        ∼= 1 − R



If D < 0, select East (E).                                                Figure 2: Midpoint concept.

Otherwise, if D ≥ 0, select South-East (SE).



If East (E) is selected, then the current pixel is (xp + 1, yp) and the next decision parameter of the midpoint of the

two candidate is:



                              1

Dnew = f (xp + 2, yp − 2 )



∆E = Dnew − Dold



                             1                     1

                  = f (xp + 2, yp − 2 ) − f (xp + 1, yp − 2 )



                  = (xp + 2)2 + (yp − 1 )2 − R2 − (xp + 1)2 − (yp − 1 )2 + R2

                                 2                                     2



                  = xp2 + 4xp + 4 − xp2 − 2xp − 1



Dnew − Dold = 2xp + 3



Dnew = Dold + 2xp + 3



If South-East (SE) is selected, then the current pixel is (xp + 1, yp − 1) and the next decision parameter of the midpoint

of the two candidate is:



                              3

Dnew = f (xp + 2, yp − 2 )



∆SE = Dnew − Dold



                             3                     1

                  = f (xp + 2, yp − 2 ) − f (xp + 1, yp − 2 )



                  = (xp + 2)2 + (yp − 3 )2 − R2 − (xp + 1)2 − (yp − 1 )2 + R2

                                 2                                     2



                  = xp2 + 4xp + 4 + yp2 − 3yp + 9 − xp2 − 2xp − 1 − yp2 + yp − 1

                                              4                                4



Dnew − Dold = 2xp − 2yp + 5



Dnew = Dold + 2xp − 2yp + 5



We continue the process until the next pixel falls outside the first octant (Till x > y). The calculated points are then reflected

across the axes and diagonal to obtain the corresponding points in the remaining octants.



                                                               2
```

### Page 3

```text
Mathematics:

1. Suppose the circle has a radius of 10 and we want to apply Bresenham’s Midpoint Circle Algorithm to draw a circle.



         Dstart = 1 − R = 1 − 10 = −9



Current Pixel                D         Comparison  Decision  Next Pixel



    (0, 10)                 -9            D<0          E       (1, 10)

    (1, 10)     −9 + 2 ∗ 0 + 3 = −6       D<0          E       (2, 10)

    (2, 10)     −6 + 2 ∗ 1 + 3 = −1       D<0          E       (3, 10)

    (3, 10)       −1 + 2 ∗ 2 + 3 = 6      D>0         SE        (4, 9)

     (4, 9)    6 + 2(3 − 10) + 5 = −3     D<0          E        (5, 9)

     (5, 9)       −3 + 2 ∗ 4 + 3 = 8      D>0         SE        (6, 8)

     (6, 8)     8 + 2(5 − 9) + 5 = 5      D>0         SE        (7, 7)

     (7, 7)     5 + 2(6 − 8) + 5 = 6      D>0         SE        (8, 6)



Now 8 > 6 which satisfy the condition x > y indicating that the point (8, 6) lies on the second octant and does not belong

to the first octant, so we stop finding more points.

The points calculated for the first octant are:

(0, 10), (1, 10), (2, 10), (3, 10), (4, 9), (5, 9), (6, 8), (7, 7)



2. Suppose a circle has a radius of 10 and is centered at (2, 3) and we want to apply Bresenham’s Midpoint Circle Al-

gorithm to draw a circle.



Since the circle’s center is not at the origin, we can first calculate the circle points relative to the origin and then add

xc = 2 to every relative x-coordinate and yc = 3 to every relative y-coordinate to find out the actual points for the first

octant.



         Dstart = 1 − R = 1 − 10 = −9



Relative Current Pixel                D         Comparison   Decision  Relative Next Pixel



          (0, 10)                    -9            D<0           E             (1, 10)

          (1, 10)        −9 + 2 ∗ 0 + 3 = −6       D<0           E             (2, 10)

          (2, 10)        −6 + 2 ∗ 1 + 3 = −1       D<0           E             (3, 10)

          (3, 10)          −1 + 2 ∗ 2 + 3 = 6      D>0          SE              (4, 9)

           (4, 9)       6 + 2(3 − 10) + 5 = −3     D<0           E              (5, 9)

           (5, 9)          −3 + 2 ∗ 4 + 3 = 8      D>0          SE              (6, 8)

           (6, 8)        8 + 2(5 − 9) + 5 = 5      D>0          SE              (7, 7)

           (7, 7)        5 + 2(6 − 8) + 5 = 6      D>0          SE              (8, 6)



Now 8 > 6 which satisfy the condition x > y indicating that the point (8, 6) lies on the second octant and does not belong

to the first octant, so we stop finding more points.

Adding xc = 2 to every relative x-coordinate and yc = 3 to every relative y-coordinate, the corresponding points in the first

octant are:

(2, 13), (3, 13), (4, 13), (5, 13), (6, 12), (7, 12), (8, 11), (9, 10)



Disclaimer: This document is intended for educational purposes only. While every effort has been made to ensure the accuracy

of the content, if you find any errors or have any suggestions, please feel free to reach out to naimur.islam@aiub.edu.



                                                                                 3
```

## L2. Scan Conversion (Line) Notes.pdf

### Page 1

```text
                              Scan Conversion (Line)



                                                      Md. Naimur Islam

                                        Lecturer, Department of Computer Science

                                      American International University-Bangladesh



Digital Differential Analyzer (DDA)



Line Equation:

         y = mx + b



Here, m is the slope of the line, and b is the y-intercept, which is the value of y when x = 0.

For two points (x0, y0) and (xn, yn) defining a line, the slope m can be calculated as:



         m = yn − y0

                xn − x0



First/initial pixel:

         xi = x0

         yi = y0



If we assume the line is shallow, i.e., −1 < m < 1 then the line changes more in x direction than y direction. We can increase

x by 1 in every step and find the corresponding y. So, the next pixel will be:



         xi+1 = xi + ∆x

         yi+1 = mxi+1 + b



               = m(xi + ∆x) + b

               = mxi + m ∆x + b

               = mxi + b + m ∆x

               = yi + m ∆x

As ∆x = 1

         yi+1 = yi + m

Since pixels are located at integer coordinates, the calculated position is rounded to select the nearest pixel.

         (xi+1, Round (yi+1))

If m = 0.6 then Round (yi+1) = Round (yi + 0.6) = yi + 1 and If m = 0.3 then Round (yi+1) = Round (yi + 0.3) = yi and we

continue the process until we achieve xi+1 = xn.



When −1 < m < 1

         xi+1 = xi + ∆x

         yi+1 = Round (yi + m)



When m > 1, y increases for the line and y changes more than x.

         yi+1 = yi + ∆y

                                    1

         xi+1 = Round (xi + m )



                                                                                 1
```

### Page 2

```text
When m < −1, y decreases for the line and y changes more than x.

         yi+1 = yi − ∆y

                                    1

         xi+1 = Round (xi − m )



Here ∆x and ∆y are unit step along the driving axis which is usually 1. The increment of the other coordinate depends on

the slope.

In all above scenario, we assume that the line traversal is left to right (Forward). For right to left (Reverse) traversal,

we need to adjust our formulas accordingly.



The General DDA Formula - Works For Every Slope And Traversal



Instead of memorizing separate formulas, calculate the number of steps first:

         steps = max(|∆x|, |∆y|)



Here, ∆x = xn − x0: the total horizontal change.

        ∆y = yn − y0: the total vertical change.



Then calculate the increments:

                            ∆x



         xincrement = steps

                            ∆y



         yincrement = steps

Start at:



         xi = x0

         yi = y0

Then for each steps:

         xi+1 = xi + xincrement

         yi+1 = yi + yincrement

Final raster points:

         (round(x), round(y))

This formula handles positive and negative slopes, steep and shallow lines and lines traversed in either direction.



                                                                                 2
```

### Page 3

```text
Let’s assume we have two pixels with coordinates (4,5) and (7,7) and we want to apply DDA to draw a line.



Solution 1:

         m = yn − y0

                xn − x0

                7−5

            =

                7−4

            = 0.67



Initial pixel:



         xi = x0 = 4

         yi = y0 = 5



As −1 < m < 1,

Second pixel:



          xi+1 = xi + 1 = 4 + 1 = 5

          yi+1 = yi + m = 5 + 0.67 = 5.67

          Selected pixel: (xi+1, Round(yi+1)) = (5, 6)



Third pixel:



          xi+2 = xi+1 + 1 = 5 + 1 = 6

          yi+2 = yi+1 + m = 5.67 + 0.67 = 6.34

          Selected pixel:(xi+2, Round(yi+2)) = (6, 6)



Fourth pixel:



          xi+3 = xi+2 + 1 = 6 + 1 = 7

          yi+3 = yi+2 + m = 6.34 + 0.67 = 7.01

          Selected pixel:(xi+3, Round(yi+3)) = (7, 7)



Solution 2:



          ∆x = xn − x0 = 7 − 4 = 3

          ∆y = yn − y0 = 7 − 5 = 2

          steps = max(|∆x|, |∆y|) = max(3, 2) = 3

          xincrement = steps ∆x = 33 = 1

          yincrement = steps ∆y = 32 = 0.67



Step x y Round(x) Round(y)



0 45      4  5



1 5 5.67  5  6



2 6 6.34  6  6



3 7 7.01  7  7



Note: The calculated x and y values are retained for the next iteration without rounding. Rounding is applied only to

determine the pixel coordinates to be plotted.



                                                   3
```

### Page 4

```text
Bresenham’s Midpoint Line Algorithm



Line Equation:



         y = mx + b

           = yn − y0 x + b

               xn − x0



When,



         dx = xn − x0

         dy = yn − y0

We get:



               dy

         y= x+b



               dx

                   dy.x + b.dx



         ⇒y=

                         dx



         ⇒ dx.y = dy.x + b.dx

         ⇒ dy.x − dx.y + b.dx = 0

         ⇒ dy.x + (−dx)y + b.dx = 0



Function of Line:



         F (x, y) = ax + by + c



For every points that lie on the line:



         F (x, y) = ax + by + c = 0



From equation 1 and 2, we get:



         a = dy

         b = −dx

         c = b.dx



If we start from (x0, y0), and increase x by 1, the decision for selecting the next pixel can be made by evaluating the line

function at the midpoint between the two candidate pixels:



                                  1

         d = f (x0 + 1, y0 + 2 )



                                        1

           = a(x0 + 1) + b(y0 + 2 ) + c



                                    b

           = ax0 + a + by0 + 2 + c



                                         b

           = ax0 + by0 + c + a + 2



                                   b

           = f (x0, y0) + a + 2



as the point lies on the line, so f (x0, y0) = 0

                      b



           d=a+

                      2



         2.d = 2a + b

          D = 2dy − dx



Based on the value of D we choose the next point. When



         D ≤ 0 E is chosen

         D > 0 NE is chosen



                                                                                 4
```

### Page 5

```text
If E is chosen, the next decision point is evaluated at the midpoint (x0 + 2, y0 + 12 ).

                                       1



         dnext = f (x0 + 2, y0 + 2 )

                                             1



                = a(x0 + 2) + b(y0 + 2 ) + c

                                           b



                = ax0 + 2a + by0 + 2 + c

                                                b



                = ax0 + by0 + c + 2a + 2

                                          b



                = f (x0, y0) + 2a + 2



as the point lies on the line, so f (x0, y0) = 0

                             b



           dnext = 2a + 2

         2.dnext = 4a + b

         2.dnext = 2a + b + 2a

          Dnext = 2dy − dx + 2dy

          Dnext = D + 2dy



If NE is chosen, the next decision point is evaluated at the midpoint (x0 + 2, y0 + 1 + 12 ).

                                            1



         dnext = f (x0 + 2, y0 + 1 + 2 )

                                             3



                = a(x0 + 2) + b(y0 + 2 ) + c

                                           3b



                = ax0 + 2a + by0 + 2 + c

                                                3b



                = ax0 + by0 + c + 2a + 2

                                          3b



                = f (x0, y0) + 2a + 2



as the point lies on the line, so f (x0, y0) = 0

                             3b



           dnext = 2a + 2

         2.dnext = 4a + 3b

         2.dnext = 2a + b + 2a + 2b

          Dnext = 2dy − dx + 2dy − 2dx

          Dnext = D + 2(dy − dx)



                                                                                 5
```

### Page 6

```text
Let’s assume we have two pixels with coordinates (4,5) and (7,7) and we want to apply Bresenham’s Mid Point Line Algo-

rithm to draw a line.



                   dy = yn − y0 = 7 − 5 = 2

                   dx = xn − x0 = 7 − 4 = 3

                    D = 2dy − dx = 2 ∗ 2 − 3 = 1

                  2dy = 2 ∗ 2 = 4

         2(dy − dx) = 2(2 − 3) = −2



D           Compare with 0 Decision x y



      1     D>0  NE 5 6

1 − 2 = −1  D≤0

−1 + 4 = 3  D>0  E  66



                 NE 7 7



If slop m < 1

D = 2dy − dx

when D > 0, select NE



         Dnext = D + 2(dy − dx)

          xi+1 = xi + 1

           yi+1 = yi + 1



when D ≤ 0, select E

         Dnext = D + 2dy

          xi+1 = xi + 1

           yi+1 = yi



If slop m > 1

D = 2dx − dy

when D > 0, select NE



         Dnext = D + 2(dx − dy)

          xi+1 = xi + 1

           yi+1 = yi + 1



when D ≤ 0, select N

         Dnext = D + 2dx

          xi+1 = xi

           yi+1 = yi + 1



Disclaimer: This document is intended for educational purposes only. While every effort has been made to ensure the accuracy

of the content, if you find any errors or have any suggestions, please feel free to reach out to naimur.islam@aiub.edu.



                                                                                 6
```

## L2. Scan Conversion (Line).pptx

### Slide 1

L2. Scan Conversion (Line)
Fall 2026-2027
Md. Naimur Islam
Lecturer, Department of Computer Science
American International University-Bangladesh

### Slide 2

Rasterization (Rasterisation)
Rasterization is the process of converting graphics described by mathematical shapes (vector graphics) into a collection of pixels that can be displayed on a screen, printed, or stored as a bitmap image.
Determines which pixels best represent a geometric shape.
Assigns color values to those pixels.
Stores the resulting pixel data in the framebuffer.
Produces the final image that appears on the display.

### Slide 3

Scan Conversion
Scan conversion is the final stage of rasterization, where geometric primitives such as lines, triangles, and polygons are converted into a set of pixels that can be displayed on a raster screen.
Performed after clipping, when objects outside the viewing area have been removed.
One of the last steps in the graphics rendering pipeline.
Converts mathematical descriptions of objects into discrete screen pixels.
Also considers other properties like Lighting, Shading and Texture mapping.

### Slide 4

Incremental Algorithm
An incremental algorithm generates each new value by making a small update (increment) to the previously computed value.
Faster computation
Fewer arithmetic operations
Reduced computational cost
Suitable for real-time graphics applications

### Slide 5

Special Cases
Horizontal Line (y = constant)
Draw pixel P and increment x coordinate value by 1 to get next pixel.
Vertical Line (x = constant)
Draw pixel P and increment y coordinate value by 1 to get next pixel.
Diagonal Line (m = 1)
Draw pixel P and increment both x and y coordinate by 1 to get next pixel.
General Case
For an arbitrary line, the next pixel is not always obvious.
Increment the x-coordinate or y-coordinate by 1.
Choose the pixel whose center is closest to the mathematical line. But how?

### Slide 6

Digital Differential Analyzer (DDA) Algorithm
The Digital Differential Analyzer (DDA) is an incremental scan-conversion algorithm used to draw lines on a raster display by calculating intermediate pixel positions between two endpoints.
A line is defined by its start and end points.
DDA determines the pixels that best approximate the ideal line.
It generates each new pixel by incrementally updating the previous pixel position.
The algorithm uses the slope of the line to determine how x and y should change.

### Slide 7

Digital Differential Analyzer (DDA) Algorithm
Advantages:
Simple to understand and implement
Incremental algorithm
Works for lines of any slope
Disadvantages:
Uses floating-point arithmetic
Rounding errors may accumulate
Generally less efficient

### Slide 8

Bresenham's Mid Point Line Algorithm
Bresenham's Midpoint Line Algorithm is an efficient incremental scan-conversion algorithm used to draw a straight line on a raster display by selecting the pixel closest to the ideal line using a decision parameter.
For m < 1, starting from the current pixel (x_k, y_k), increment x by 1.
Two candidate pixels are possible:	East (E): (x_k + 1, y_k)	North-East (NE): (x_k + 1, y_k + 1)
Use a decision parameter to determine which pixel is closer to the true line.

### Slide 9

Bresenham's Mid Point Line Algorithm
Uses only integer arithmetic
Faster than DDA
Efficient incremental updates
Produces accurate line approximations
Widely used in raster graphics systems

### Slide 10

Thank You!Any Questions?

## L3. 2D Transformation (Part - 1).pptx

### Slide 1

2D Transformation (part-1)
Course Code: CSC 3224
Dept. of Computer Science
Faculty of Science and Technology
Course Title: Computer Graphics

### Slide 2

Lecture Outline
2D Transformation (Derivation)
Translation
Scaling
Rotation (Clockwise and Anti-Clockwise)
Homogeneous 2D Transformation
Mirror Reflection

### Slide 3

2D Transformation
Introduction

### Slide 4

2D Transformation
Introduction
Move/translate/displace a point to a new location
In effect, moving original point position along a straight-line path to its new location
An object defined by multiple coordinate positions
Relocate all coordinate positions by same displacement along parallel paths
Every point on object is translated by same amount
Rigid-body, moves object without deformation

### Slide 5

2D Transformation
Introduction
To translate original coordinates (x, y) by translational distances tx and ty to obtain new coordinate position (x’, y’)
Equation in matrix form
P = Original position
P’ = New position
T = Translational vector

### Slide 6

2D Scaling
Introduction
To alter the size of an object
Expand or contract along each axis
Simple 2D scaling operation performed by
Multiplying original object positions (x, y) by scaling factor sx and sy to produce scaled coordinates (x’, y’)
Equation in matrix form
P’ = P • S
P = Original position
P’ = New position
S = Scaling vector

### Slide 7

2D Scaling
Introduction
Scaling factors
Less than 1 reduces size, greater than 1 increase size
Uniform scaling maintains relative object proportions
Equal scaling factors
As opposed to differential scaling (unequal scaling factors)
In some systems, negative values not only resize the object but reflects it about the perspective coordinate axes

### Slide 8

2D Scaling
Introduction
Object transformed using simple scaling both scaled and repositioned
Scaling factors with absolute values less than 1 move o objects closer to coordinate origin
V values greater than 1 move objects further

### Slide 9

2D Rotation (Anti-clockwise)
Introduction
Rotation :
Equation in matrix form
P = Original position
P’ = R • P 		P’ = New position
R = Rotation vector
Where rotation matrix is

### Slide 10

2D Rotation (Anti-clockwise)
Introduction

### Slide 11

2D Rotation (Anti-clockwise)
Introduction

### Slide 12

2D Rotation (Anti-clockwise)
Introduction
COS(A+B)= COSA.COSB-SINA.SINB
SIN(A+B)= SINA.COSB+COSA.SINB

### Slide 13

2D Rotation (Anti-clockwise)
Introduction

### Slide 14

2D Rotation (Anti-clockwise)
Introduction

### Slide 15

2D Rotation (Anti-clockwise)
Introduction

### Slide 16

2D Rotation (clockwise)
Introduction

### Slide 17

2D Rotation (clockwise)
Introduction
COS(A-B)= COSA.COSB+SINA.SINB
SIN(A-B)= SINA.COSB-COSA.SINB

### Slide 18

2D Rotation (clockwise)
Introduction

### Slide 19

2D Rotation (clockwise)
Introduction

### Slide 20

Homogeneous 2D Transformation

### Slide 21

Homogeneous 2D Transformation
The transformations we use will always map points in the hyperplane defined by w = 1 to other such points.
In other words, we want our transformations T to map points  v =         to  points v’ =

### Slide 22

Homogeneous 2D Transformation
Homogenous Translation

### Slide 23

Homogeneous 2D Transformation
Homogenous Rotation

### Slide 24

Homogeneous 2D Transformation
Homogenous Scaling

### Slide 25

Homogeneous 2D Transformation
Homogenous Summary
2D translation matrix
P’ = T • P
2D scaling matrix
P’ = S • P
2D rotation matrix
P’ = R • P

### Slide 26

Mirror Reflection

### Slide 27

Books
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition.
Schaum's Outline of Theory & Problems of Computer Graphics.
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.

### Slide 28

References
Chapter 5: Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice,
Addison Wesley, Second Edition.
https://www.gatevidyalay.com/2d-transformation-in-computer-
graphics-translation-examples/
https://www.slideshare.net/poojadixit19/2dtransformation-130682981

## L3. 2D Transformation (Part - 2).pptx

### Slide 1

2D Transformation (Part-2)
Course Code: CSC 3224
Dept. of Computer Science
Faculty of Science and Technology
Course Title: Computer Graphics

### Slide 2

Exercise on Previous Topics
2D Translation  (Problem Solving)
2D Rotation(Problem Solving)
2D Scaling (Problem Solving)
Reflection
Shearing

### Slide 3

Problem Solving Transformation (Translation)

### Slide 4

Question

### Slide 5

Problem Solving(Translation)

### Slide 6

Problem Solving(Translation)

### Slide 7

Problem Solving(Translation)

### Slide 8

Problem Solving (Rotation)

### Slide 9

Problem Given (Rotation)

### Slide 10

Problem Solving(Rotation)

### Slide 11

Problem Solving(Rotation)

### Slide 12

Your Task is Clockwise Rotation for previous problem
Your Task

### Slide 13

Formula
Problem Solving (Scaling)

### Slide 14

Question Given

### Slide 15

Problem Solving(Scaling)

### Slide 16

Problem Solving(Scaling)

### Slide 17

Your task?

### Slide 18

Transformation

### Slide 19

Reflection and Shearing

### Slide 20

2D Reflection
Reflection is a kind of rotation where the angle of rotation is 180 degree.
The reflected object is always formed on the other side of mirror.
The size of reflected object is same as the size of original object.

### Slide 21

2D Reflection
Consider a point object O has to be reflected in a 2D plane.
Let, Initial coordinates of the object O = (Xold, Yold)
New coordinates of the reflected object O after reflection = (Xnew, Ynew)

### Slide 22

Reflection On X-Axis:
This reflection is achieved by using the following reflection equations-
Xnew = Xold, Ynew = -Yold
In Matrix form, the above reflection equations may be represented as-

### Slide 23

Reflection On Y-Axis:
This reflection is achieved by using the following reflection equations-
Xnew = -Xold, Ynew = Yold
In Matrix form, the above reflection equations may be represented as-

### Slide 24

2D Shearing
In a two dimensional plane, the object size can be changed along X direction as well as Y direction.
So, there are two versions of shearing-
1. Shearing in X direction
2. Shearing in Y direction

### Slide 25

2D Shearing
Consider a point object O has to be sheared in a 2D plane.
Let- Initial coordinates of the object O = (Xold, Yold)
Shearing parameter towards X direction = Shx
Shearing parameter towards Y direction = Shy
New coordinates of the object O after shearing = (Xnew, Ynew)

### Slide 26

Shearing On X-Axis
Shearing in X axis is achieved by using the following shearing equations-
Xnew = Xold + Shx x Yold                                  Ynew = Yold
In Matrix form, the above shearing equations may be represented as-

### Slide 27

Shearing On X-Axis
Shearing in Y axis is achieved by using the following shearing equations-
Xnew = Xold                                           Ynew = Yold + Shy x Xold
In Matrix form, the above shearing equations may be represented as-

### Slide 28

Books
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition.
Schaum's Outline of Theory & Problems of Computer Graphics.
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.

### Slide 29

References
https://www.gatevidyalay.com/2d-reflection-in-computer-graphics-definition-examples/https://en.wikipedia.org/wiki/Transformation_matrix
https://www.gatevidyalay.com/2d-shearing-in-computer-graphics-definition-examples/
https://www.javatpoint.com/computer-graphics-2d-transformations
Chapter 5: Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition

## L3. 3D Transformation.pptx

### Slide 1

3D Transformation
Course Code: CSC 3224
Dept. of Computer Science
Faculty of Science and Technology
Course Title: Computer Graphics

### Slide 2

Transformations

### Slide 3

3D Axis

### Slide 4

3D Transformations

### Slide 5

3D Translation

### Slide 6

3D Scaling

### Slide 7

3D Rotation

### Slide 8

3D Rotation

### Slide 9

(Visual slide)

### Slide 10

3D Scaling

### Slide 11

Books
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition.
Schaum's Outline of Theory & Problems of Computer Graphics.
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.

### Slide 12

References
https://www.gatevidyalay.com/3d-translation-in-computer-graphics-definition-examples/
https://en.wikipedia.org/wiki/Transformation_matrix
https://www.javatpoint.com/computer-graphics-3d-transformations
https://www.slideshare.net/DelwarHossain8/3d-transformation-computer-graphics
https://en.ppt-online.org/31501
https://www.slideserve.com/thomas-kirby/2d-and-3d-transformation-powerpoint-ppt-presentation
https://slideplayer.com/slide/5061630/

## L4. Bezier Curves.pptx

### Slide 1

Bezier Curves
Course Code: CSC 3224
Dept. of Computer Science
Faculty of Science and Technology
Course Title: Computer Graphics

### Slide 2

Lecture Outline
Introduction of Curve Modeling
Introduction of Bezier Curves
Bezier Curves (Derivation)
Properties of Bezier Curves
Bezier Curves (Mathematics)

### Slide 3

Introduction  of Curve Modeling
Features
A system that supports users to design curves must be:
1. Intuitive: We expect that every step.
2. Flexible: The system should provide the users with more
control for designing and editing the shape of
the curve.
3. Easy: The way of creating and editing a curve should be easy.

### Slide 4

Introduction  of Curve Modeling
Features
4. Unified Approach: The way of representing, creating and
editing different types of curves (e.g.
lines, conic sections and cubic curves)
must be the same.
5. Invariant: The represented curve will not change its geometry
under geometric transformation (translation,
rotation, ………..)

### Slide 5

Introduction of Curve Modeling
Features
6. If necessary, a user can add control points
7. They are very geometric, intuitive.
8. The transition from the curve to surface will not cause much
difficulty.

### Slide 6

Bezier Curves
Features
Bezier splines are:
Spline approximation method
Useful and convenient for curve and surface design
Easy to implement
Available in CAD system, graphic package, drawing
and painting packages.

### Slide 7

Bezier Curves
Features
Bezier splines are:
In general, a Bézier curve section can be fitted to any number of
control points.
The number of control points to be approximated and their relative
position determine the degree of the Bézier polynomial.

### Slide 8

Bezier Curves

### Slide 9

Bezier Curves
A Bezier curve is a parametric curve that uses Bernstein polynomial as a basis function/blending function.
Degree ‘n’ (order n+1) Bezier curve..

### Slide 10

Blending Functions
Equation

### Slide 11

Bezier Curve
Derivation
Lets take 4 control point

### Slide 12

Example
Same way

### Slide 13

Now consider coordinate x,y

### Slide 14

Properties of Bezier Curves
1. The degree of a Bézier curve defined by n+1 control points is n:
Parabola Curve
Cubic Curve
Cubic Curve
Cubic Curve

### Slide 15

Properties of Bezier Curves
2. The curve passes though the first and the last control point C(u)
passes through P0 and Pn.

### Slide 16

Properties of Bezier Curves
3. The Bézier curve lies completely in the convex hull of the given
control points.
Note that not all control points are on the boundary of the convex hull. For example, control points 3, 4, 5, 6, 8 and 9 are in the interior. The curve, except for the first two endpoints, lies completely in the convex hull.

### Slide 17

Properties of Bezier Curves
4. Moving control points:

### Slide 18

Properties of Bezier Curves
5. The point that corresponds to t on the Bézier curve is the
"weighted" average of all control points, where the weights
are the coefficients Bi,n(t).

### Slide 19

Properties of Bezier Curves
Design Techniques Using Bezier Curves (Weights)
6. ‍‍Multiple control points at a single coordinate position gives
more weight to that position.

### Slide 20

Properties of Bezier Curves
Design Techniques Using Bezier Curves (Closed Curves)
7. ‍‍Closed Bézier curves are generated by specifying the first and the
last control points at the same position.
‍‍Note: Bézier curves are polynomials which cannot represent circles and ellipses.
0
1
2
3
4
5
6
7
8

### Slide 21

Problem Solving (Bezier Curve)
Constant Bezier curve for control points (4,2) (8,8) and (16,4)

### Slide 22

Now we know:

### Slide 23

Problem Solving
Now consider X,Y coordinate:

### Slide 24

Problem Solving
Now consider 3 control point..
(4,2) (8,8) and    (16,4)

### Slide 25

Now put t value into 3,4 equation
t
x(t)
y(t)
0
4
2
0.2
5.76
4.0
0.4
7.48
5.2
0.6
10.24
5.6
0.8
12.96
5.2
1.0
16
4

### Slide 26

Now Draw the curve …
Put the x,y value

### Slide 27

Books
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition.
Schaum's Outline of Theory & Problems of Computer Graphics.
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.

### Slide 28

References
https://en.wikipedia.org/wiki/B%C3%A9zier_curve
http://www.ecartouche.ch/content_reg/cartouche/graphics/en/html/Curves_learningObject2.html
https://dev.to/isaacdlyman/explain-how-to-readwrite-bezier-curves-like-im-five
https://www.slideshare.net/ArundhatiKanungo/bezier-curves-79014994
https://typography.guru/directory/website/animated-b%C3%A9zier-curves-r348/
http://www.ams.org/publicoutreach/feature-column/fcarc-bezier

## L5. Clipping.pdf

### Page 1

```text
Clipping               Course Title: Computer Graphics



Course Code: CSC 3224



     Dept. of Computer Science

Faculty of Science and Technology
```

### Page 2

```text
Lecture Outline



1. Clipping

▪ Pont Clipping

▪ Line Clipping (Derivation)

▪ Line Clipping (Problem Solving)
```

### Page 3

```text
Clipping



     Clipping, in the context of computer graphics, is a method

         to selectively enable or disable rendering operations

         within a defined region of interest.



     A rendering algorithm only draws pixels in the intersection

         between the clip region and the scene model. Lines and

         surfaces outside the view volume are removed.
```

### Page 4

```text
Clipping Type



   Types of clipping

       Point clipping

       Line clipping

       Polygon clipping
```

### Page 5

```text
Point Clipping



    clip                      y = ymax (xmax, ymax)

rectangle



x = xmin                                            x = xmax



                (xmin, ymin)  y = ymin



For a point (x,y) to be inside the clip rectangle:



                              xmin  x  xmax

                              ymin  y  ymax
```

### Page 6

```text
Point Clipping



    clip                      y = ymax (xmax, ymax)

rectangle

                              (x1, y1)

     x = xmin

                                                    x = xmax



                (xmin, ymin)  y = ymin



For a point (x,y) to be inside the clip rectangle:



                   xmin  x  xmax

                   ymin  y  ymax
```

### Page 7

```text
Line Clipping



                                                   clip

                                               rectangle



                           Cases for clipping lines
```

### Page 8

```text
Line Clipping



               B                         B



               A                         A



    clip

rectangle



               Cases for clipping lines
```

### Page 9

```text
Line Clipping



                                  D           D'



                            D'                    C

                                         B

                               C

                      B                  A



                      A



    clip

rectangle



               Cases for clipping lines
```

### Page 10

```text
Line Clipping



           F                              D'

                                  D

                                              C

                            D'       B



                               C     A

                      B

E

                      A



    clip

rectangle



Cases for clipping lines
```

### Page 11

```text
Line Clipping



           F             D



E                 D'                          D'

    clip

                      C                           C

rectangle                                B

               B                  H

                                                        H'

                              H'         A



               A                                 G'

                       G'



                  G



               Cases for clipping lines
```

### Page 12

```text
Line Clipping



           F              D



E                 D'                            D'

    clip

                      C                             C

rectangle                                  B

               B                 H

                                                          H'

                             H'         J  A



               A                                   G'



                      G'



                                    J'



                  G

                                 I'



                          I



               Cases for clipping lines
```

### Page 13

```text
The Cohen-Sutherland Line-Clipping



  The Cohen-Sutherland Line-Clipping Algorithm

     performs initial tests on a line to determine whether

     intersection calculations can be avoided.
```

### Page 14

```text
Line Clipping (Example)
```

### Page 15

```text
Line Clipping (Example)
```

### Page 16

```text
Line Clipping (Example)
```

### Page 17

```text
COHEN SUTHERLAND LINE CLIPPING (Derivation)
```

### Page 18

```text
Line Clipping (Derivation)
```

### Page 19

```text
Line Clipping (Derivation)
```

### Page 20

```text
Line Clipping (Derivation)
```

### Page 21

```text
Line Clipping (Derivation)
```

### Page 22

```text
Line Clipping (Derivation)
```

### Page 23

```text
Line Clipping (Derivation)
```

### Page 24

```text
Line Clipping (Derivation)
```

### Page 25

```text
Line Clipping (Derivation)
```

### Page 26

```text
Line Clipping (Derivation)
```

### Page 27

```text
Line Clipping (Derivation)
```

### Page 28

```text
Line Clipping (Derivation)
```

### Page 29

```text
Line Clipping (Derivation)
```

### Page 30

```text
Problem Solving (Line Clipping)
```

### Page 31

```text
Problem Solving (Line Clipping)
```

### Page 32

```text
Problem Solving (Line Clipping)
```

### Page 33

```text
Find Slope, m
```

### Page 34

```text
Problem Solving (Line Clipping)
```

### Page 35

```text
Find Y1ʹ
```

### Page 36

```text
Problem Solving (Line Clipping)
```

### Page 37

```text
Find X2ʹ
```

### Page 38

```text
Find X2ʹ
```

### Page 39

```text
Finally
```

### Page 40

```text
Books



• Foley, van Dam, Feiner, Hughes, Computer Graphics:

   principles and practice, Addison Wesley, Second

   Edition.



• Schaum's Outline of Theory & Problems of Computer

   Graphics.



• Peter Shirley Steve Marschner , “Fundamental of

   computer graphics”, Third Edition.
```

### Page 41

```text
References



Chapter 3: Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice,

Addison Wesley, Second Edition.

https://en.wikipedia.org/wiki/Clipping_(computer_graphics)

https://www.onlinestudy.xyz/2019/06/clipping-in-computer-graphics.html
```

## L6. Hidden Surface Removal.pptx

### Slide 1

Hidden Surface Removal
Course Code: CSC 3224
Dept. of Computer Science
Faculty of Science and Technology
Course Title: Computer Graphics

### Slide 2

Lecture Outline
Hidden Surface Removal
Painters Algorithm
Z- Buffer
BSP Tree

### Slide 3

Why Hidden	Surface	Removal?
A correct rendering requires correct visibility  calculations
When multiple opaque polygons cover the same  screen space, only the closest one is visible (remove  the other hidden surfaces)
wrong visibility
correct visibility

### Slide 4

Why Hidden Surface Removal? (2)
We don’t want to waste computational  resources rendering primitives which  don’t contribute to the final image
Drawing polygonal faces on screen  consumes CPU cycles
e.g. Illumination

### Slide 5

Painters algorithm
Draw surfaces in back to front order – nearer  polygons “paint” over farther ones.
Need to decide the order to draw – far objects  first

### Slide 6

Painters algorithm
Key issue is order  determination.
Doesn’t always work –  see image at right.

### Slide 7

Painters algorithm
Another situation it  does not work
In both cases, we need  to segment the  triangles and make  them sortable

### Slide 8

Z-buffer
An image-based method applied during the  rasterization stage
A standard approach implemented in most  graphics libraries
Easy to be implemented on hardware
By Wolfgang Straßer in 1974

### Slide 9

Z-buffer
Basic Z-buffer idea:
For every input polygon
For every pixel in the polygon interior,  calculate its corresponding z value (by  interpolation)
Compare the depth value with the closest value  from a different polygon (largest z) so far
Paint the pixel with the color of the polygon if  it is closer

### Slide 10

Z-buffer

### Slide 11

Z-buffer

### Slide 12

Z-buffer

### Slide 13

Z-buffer

### Slide 14

Why is Z-buffering so popular ?
Advantage
Simple to implement in hardware.
–  Memory for z-buffer is now not expensive
Diversity of primitives – not just polygons.
Unlimited scene complexity
No need to sort the objects
No need to calculate object-object intersections.
Disadvantage
Waste time drawing hidden objects
Z-precision errors (aliasing problems)

### Slide 15

Z-buffer performance
Memory overhead: O(1)
Time to resolve visibility to screen precision: O(n)
n:	number of polygons
Need to be combined with other culling methods to  reduce complexity

### Slide 16

Z-buffer performance
What about for an environment shown below?
Very inefficient (many polygons behind the wall)

### Slide 17

BSP (Binary Space Partitioning) Tree
We better sort the polygons according to the depth
And only draw those close to the viewer
Coming back to the painter’s algorithm
But doing a detailed scene analysis
Suitable for a scene below

### Slide 18

BSP (Binary Space Partitioning) Tree
Choose polygon arbitrarily
Divide scene into front (relative to normal) and  back half-spaces.
Split any polygon lying on both sides.
Choose a polygon from each side – split scene
again.
Recursively divide each side until each node  contains only 1 polygon.
3
4
1
2
5
View of scene from above

### Slide 19

BSP Tree
Choose polygon arbitrarily
Divide scene into front (relative to  normal) and back half-spaces.
Split any polygon lying on both sides.
Choose a polygon from each side – split  scene again.
Recursively divide each side until each  node contains only 1 polygon.
3
3
4
1
2
5
5a
5b
1
2
5a
4
5b
back
front

### Slide 20

BSP Tree
Choose polygon arbitrarily
Divide scene into front (relative to  normal) and back half-spaces.
Split any polygon lying on both sides.
Choose a polygon from each side –  split scene again.
Recursively divide each side until each  node contains only 1 polygon.
3
3
4
1
2
5
5a
5b
4
5b
back
front
2
1
5a
front

### Slide 21

BSP Tree
Choose polygon arbitrarily
Divide scene into front (relative to  normal) and back half-spaces.
Split any polygon lying on both sides.
Choose a polygon from each side – split  scene again.
Recursively divide each side until  each node contains only 1 polygon.
3
3
4
1
2
5
5a
5b
back
front
2
1
5a
front
5b
4

### Slide 22

Displaying a BSP tree
BSP tree can be traversed to yield a correct priority list for  an arbitrary viewpoint.
Back-to-front : same as painter’s algorithm
Front-to-back : a more efficient approach

### Slide 23

Displaying a BSP tree :  Back to Front
.
Start at root polygon.
If viewer is in front half-space, draw polygons behind root first,  then the root polygon, then polygons in front.
If viewer is in back half-space, draw polygons in front of root first,
then the root polygon, then polygons behind.
If polygon is on edge – either can be used.
Recursively descend the tree.
If eye is in rear half-space for a polygon can back face cull.
Always drawing the opposite side of the viewer first

### Slide 24

Displaying a BSP tree :  Front to Back
The back-to-front rendering will result in a lot of over  drawing again
Front-to-back traversal is more efficient (Chen and  Gordon, 1991)
Record which region has been filled in already
Terminate when all regions of the screen is filled in

### Slide 25

Summary
Z-buffer is easy to implement on hardware and is a
standard technique for hidden surface removal
We need to combine it with an object-based method  especially when there are too many polygons
BSP trees, portal culling

### Slide 26

References
Foley et al. Chapter 15, all of it.
Introductory text, Chapter 13, all of it
Or equivalents in other texts, look out for:
(as well as the topics covered today)
Depth sort – Newell, Newell & Sancha
Scan-line algorithms
S. Chen and D. Gordon. “Front-to-Back Display  of BSP Trees.” IEEE Computer Graphics &  Algorithms, pp 79–85. September 1991.

### Slide 27

Books
Foley, van Dam, Feiner, Hughes, Computer Graphics: principles and practice, Addison Wesley, Second Edition.
Schaum's Outline of Theory & Problems of Computer Graphics.
Peter Shirley Steve Marschner , “Fundamental of computer graphics”, Third Edition.

## OpenGL Sample Code.pdf

### Page 1

```text
1.                                       2.

#include <GL/glut.h>                     #include <GL/glut.h>

                                         void init()

void display()                           {

{

                                           glMatrixMode(GL_PROJECTION);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);    glLoadIdentity();

  glClear(GL_COLOR_BUFFER_BIT);            gluOrtho2D(0, 400, 0, 400);

  glBegin(GL_LINES);                     }



     glColor3f(0, 0, 1);                 void display()

     glVertex2f(-0.5, -0.5);             {



     glColor3f(1, 0, 0);                   glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

     glVertex2f(0.5, 0.5);                 glClear(GL_COLOR_BUFFER_BIT);

  glEnd();                                 glBegin(GL_LINES);

  glFlush();

}                                             glColor3f(0, 0, 1);

                                              glVertex2f(100, 300);

int main(int argc, char** argv)               glColor3f(1, 0, 0);

{                                             glVertex2f(300, 100);

                                           glEnd();

  glutInit(&argc, argv);                   glFlush();

  glutInitWindowPosition(200,200);       }

  glutInitWindowSize(400, 400);

  glutCreateWindow("OpenGL 64bit");      int main(int argc, char** argv)

  glutDisplayFunc(display);              {

  glutMainLoop();

  return 0;                                glutInit(&argc, argv);

}                                          glutInitWindowPosition(200,200);

                                           glutInitWindowSize(400, 400);

                                           glutCreateWindow("OpenGL 64bit");

                                           init();

                                           glutDisplayFunc(display);

                                           glutMainLoop();

                                           return 0;

                                         }
```

## openglportable-64bit.zip

Toolchain archive. Selected installed components:
- openglportable-64bit/freeglut/bin/freeglut.dll
- openglportable-64bit/freeglut/bin/x64/freeglut.dll
- openglportable-64bit/freeglut/include/GL/glut.h
- openglportable-64bit/openglportable/bin/Debug/freeglut.dll
