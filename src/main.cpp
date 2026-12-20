//
//  main.cpp
//  CG-Lab 4
//
//  Created by Nuha.Idris on 06/03/1445 AH.
//  Copyright © 2023 Nuha.Idris. All rights reserved.

#ifdef __APPLE__
/* Defined before OpenGL and GLUT includes to avoid deprecation messages */
#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl.h>
#include <GLUT/glut.h>      // handle the window-managing operations
#else
#include <GL/glew.h>
#include <GL/freeglut.h>    // handle the window-managing operations
#endif
#include <stdlib.h>
#include <iostream>
#include <sstream>
#include<mmsystem.h>
#define pi 3.142857



//#include <conio.h>

using namespace std;

GLint win_width = 800,
win_hight = 500;
float transValue;
float scaleValue;
GLdouble PI = 3.14159265359;
float columnX1 = 1.0;
float columnX2 = 1.0;
float columnX3 = 1.0;
float columnX4 = 1.0;
float columnX5 = 1.0;
float columnX6 = 1.0;
float columnX7 = 1.0;
float columnX8 = 1.0;

float columnX9 = 1.0;
float columnX10 = 1.0;
float columnX11 = 1.0;
float columnX12 = 1.0;
float columnX13 = 1.0;
float columnX14 = 1.0;
float columnX15 = 1.0;
float columnX16 = 1.0;


float columnSpeed = 0.003;
int countdown2 = 3 * 60;
int countdown3 = 6 * 60;
int countdown4 = 9 * 60;
int countdown5 = 12 * 60;
int countdown6 = 15 * 60;
int countdown7 = 18 * 60;
int countdown8 = 21 * 60;
int countdown9 = 24 * 60;
int countdown10 = 27 * 60;
//
float columnSpeed2 = 0.005;
int countdown11 = 47 * 60;
int countdown12 = 49 * 60;
int countdown13 = 51 * 60;
int countdown14 = 53 * 60;
int countdown15 = 55 * 60;
int countdown16 = 59* 60;


bool columnActive1 = true;
bool columnActive2 = true;
bool columnActive3 = true;
bool columnActive4 = true;
bool columnActive5 = true;
bool columnActive6 = true;
bool columnActive7 = true;
bool columnActive8 = true;

bool columnActive9 = true;
bool columnActive10 = true;
bool columnActive11 = true;
bool columnActive12 = true;
bool columnActive13 = true;
bool columnActive14 = true;
bool columnActive15 = true;


bool pipe2Active = false;
bool pipe3Active = false;
bool pipe4Active = false;
bool pipe5Active = false;
bool pipe6Active = false;
bool pipe7Active = false;
bool pipe8Active = false;

bool pipe9Active = false;
bool pipe10Active = false;
bool pipe11Active = false;
bool pipe12Active = false;
bool pipe13Active = false;
bool pipe14Active = false;
bool pipe15Active = false;




bool gameLost = false;
bool gameWin = false;

int score = 0;
//
int level = 1;
//

bool hasPassedLastColumn1 = true;
bool hasPassedLastColumn2 = true;
bool hasPassedLastColumn3 = true;
bool hasPassedLastColumn4 = true;
bool hasPassedLastColumn5 = true;
bool hasPassedLastColumn6 = true;
bool hasPassedLastColumn7 = true;
bool hasPassedLastColumn8 = true;

bool hasPassedLastColumn9 = true;
bool hasPassedLastColumn10 = true;
bool hasPassedLastColumn11 = true;
bool hasPassedLastColumn12 = true;
bool hasPassedLastColumn13 = true;
bool hasPassedLastColumn14 = true;
bool hasPassedLastColumn15 = true;





// Colors
float background_color[] = { 0.44, 0.728, 1.0, 1.0 };
float body_color[] = { 0.964, 0.804, 0.06 };
float body_shadow_color[] = { 0.9, 0.72, 0.0 };
float wing_color[] = { 0.992, 0.76, 0.26 };
float wing_shadow_color[] = { 0.836, 0.636, 0.196 };
float cheek_color[] = { 1.0, 0.9, 0.9 };
float beak_color[] = { 1.0, 0.576, 0.572 };
float iris_color[] = { 0.588, 0.244, 0.028 };
float white_color[] = { 1.0, 1.0, 1.0 };

float birdX = 0.0;
float birdY = 0.0;
float birdWidth = 0.1;
float birdHeight = 0.1;
float columnWidth = 0.1;

float treeX = 1.0; 

bool treeActive = true;
bool tree1Active = false;



GLuint myTexture1;

char image1Path[] = "assets/wood.bmp";

//
//"/Users/roona/OneDrive/Desktop/CG-Labs/Pictures/rock.bmp";

GLuint LoadTexture(const char* filename, int width, int height)
{
    GLuint texture;
    unsigned char* data;
    FILE* file;

    //The following code will read in our RAW file
    fopen_s(&file, filename, "rb");



    if (file == NULL)
    {
        cout << "Unable to open the image file" << endl << "Program will exit :(" << endl;
        exit(0);
        return 0;
    }

    data = (unsigned char*)malloc(width * height * 3);
    fread(data, width * height * 3, 1, file);

    fclose(file);


    // reorder the image colors to RGB not BGR
    for (int i = 0; i < width * height; ++i)
    {
        int index = i * 3;
        unsigned char B, R;
        B = data[index];
        R = data[index + 2];

        data[index] = R;
        data[index + 2] = B;

    }



    glGenTextures(1, &texture);            //generate the texture with the loaded data
    glBindTexture(GL_TEXTURE_2D, texture); //bind the texture to it's array

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); //set texture environment parameters

    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    /////////////////////////////////////////

    free(data); //free the texture array

    if (glGetError() != GL_NO_ERROR)
        printf("GLError in genTexture()\n");

    return texture; //return whether it was successfull  
}




void drawCircle(float centerX, float centerY, float radius) {
    int numSegments = 100;
    float angle;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY); //             

    for (int i = 0; i <= numSegments; ++i) {
        angle = i * 2.0f * 3.14159f / numSegments;
        glVertex2f(centerX + radius * cos(angle), centerY + radius * sin(angle));
    }

    glEnd();
}
void drawrectangel() {


    glBegin(GL_QUADS);
    glColor3f(0.2, 0.7, 1); //       
    glVertex2f(-1, -0.3); //                      
    glVertex2f(1, -0.3); //                      
    glVertex2f(1, 1); //                       
    glVertex2f(-1, 1); //                       
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.7, 0.4, 0.3); //       
    glVertex2f(-1, -1); //                      
    glVertex2f(1, -1); //                      
    glVertex2f(1, -0.3); //                       
    glVertex2f(-1, -0.3); //                       
    glEnd();

    glBegin(GL_QUADS);

    glColor3f(0.2, 1, 0.1); //       
    glVertex2f(-1, -0.2); //                      
    glVertex2f(1, -0.2); //                      
    glVertex2f(1, -0.3); //                       
    glVertex2f(-1, -0.3); //                       
    glEnd();


}

void DrawFilledCurve(int p0x, int p1x, int p2x, int p0y, int p1y, int p2y, float color[])
{

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Set polygon mode to fill

    // Draw the curve
    glColor3f(color[0], color[1], color[2]); // Set color

    glBegin(GL_POLYGON);

    // Calculate points on the curve
    for (float t = 0.0; t <= 1.0; t += 0.01)
    {
        float u = 1.0 - t;
        float x = u * u * p0x + 2 * u * t * p1x + t * t * p2x;
        float y = u * u * p0y + 2 * u * t * p1y + t * t * p2y;
        glVertex2f(x, y); // Scale the coordinates
    }

    glEnd();

    glFlush(); // Ensure any buffered OpenGL commands are executed
}
void DrawEllipse(float rx, float ry, float increase_x, float increase_y, float color[])
{
    glColor3f(color[0], color[1], color[2]); // Set color to black
    glBegin(GL_POINTS);
    float x, y, i;

    // iterate y up to 2*pi, i.e., 360 degree
    // with small increment in angle as
    // glVertex2i just draws a point on specified co-ordinate
    for (i = 0; i < (2 * pi); i += 0.001)
    {
        // let 200 is radius of circle and as,
        // circle is defined as x=r*cos(i) and y=r*sin(i)
        x = rx * cos(i) + increase_x;
        y = ry * sin(i) + increase_y;

        glVertex2i(x, y);
    }
    glEnd();
    glFlush();
}

void DrawFilledEllipse(float rx, float ry, float increase_x, float increase_y, float color[])
{
    glColor3f(color[0], color[1], color[2]); // Set color to black

    // Begin drawing the ellipse
    glBegin(GL_POLYGON);

    float i, x, y;
    for (i = 0; i < (2 * pi); i += 0.001)
    {
        // let 200 is radius of circle and as,
        // circle is defined as x=r*cos(i) and y=r*sin(i)
        x = rx * cos(i) + increase_x;
        y = ry * sin(i) + increase_y;

        glVertex2i(x, y);
    }

    // End drawing the ellipse
    glEnd();

    glFlush();
}

void DrawCurve(float p0x, float p1x, float p2x, float p0y, float p1y, float p2y, float color[])
{
    // Draw the curve
    glColor3f(color[0], color[1], color[2]); // Set color to red
    glBegin(GL_LINE_STRIP);

    // Calculate points on the curve
    for (float t = 0.0; t <= 1.0; t += 0.01)
    {
        float u = 1.0 - t;
        float x = u * u * p0x + 2 * u * t * p1x + t * t * p2x;
        float y = u * u * p0y + 2 * u * t * p1y + t * t * p2y;
        glVertex2f(x, y); // Scale the coordinates
    }

    glEnd();

    glFlush(); // Ensure any buffered OpenGL commands are executed
}

void DrawFilledRect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, float color[])
{
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Set polygon mode to fill

    // Draw the curve
    glColor3f(color[0], color[1], color[2]); // Set color

    glBegin(GL_POLYGON);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);

    glEnd();
    glFlush();
}

void DrawRect(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, float color[])
{
    // Draw the curve
    glColor3f(color[0], color[1], color[2]); // Set color

    glBegin(GL_LINE_STRIP);

    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);
    glVertex2f(x1, y1);

    glEnd();
    glFlush();
}
void DrawLine(int x1, int y1, int x2, int y2, float color[])
{
    // Draw the first line
    glColor3f(color[0], color[1], color[2]); // Set color to black
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
    glFlush();
}

void DrawWing(float x, float y, bool rotate)
{
    // DrawFilledRect(-140, 170, 0, 160, 75, 50, 0, 50, wing_color);
    // DrawFilledCurve(-140, -170, -130, 170, 0, 160, wing_color);
    if (rotate)
    {
        glPushMatrix();
        glRotatef(30, 0, 0, 1);
    }
    DrawFilledCurve(x - 140, x - 0, x - 10, y + 170, y + 195, y + 47, wing_color);
    DrawFilledEllipse(80, 20, x - 130, y + 158, wing_color);
    DrawFilledEllipse(60, 20, x - 115, y + 133, wing_color);
    DrawFilledEllipse(50, 20, x - 100, y + 110, wing_color);
    DrawFilledEllipse(40, 20, x - 85, y + 87, wing_color);
    DrawFilledEllipse(42, 20, x - 60, y + 67, wing_color);
    DrawFilledEllipse(30, 16, x - 40, y + 47, wing_color);
    DrawFilledRect(x - 170, y + 141, x - 70, y + 141, x - 70, y + 139, x - 170, y + 139, wing_shadow_color);
    DrawFilledRect(x - 146, y + 117, x - 60, y + 117, x - 60, y + 115, x - 146, y + 115, wing_shadow_color);
    DrawFilledRect(x - 123, y + 93, x - 50, y + 93, x - 50, y + 91, x - 123, y + 91, wing_shadow_color);
    DrawFilledRect(x - 100, y + 70, x - 40, y + 70, x - 40, y + 68, x - 100, y + 68, wing_shadow_color);
    DrawFilledRect(x - 70, y + 48, x - 30, y + 48, x - 30, y + 46, x - 70, y + 46, wing_shadow_color);
    if (rotate)
    {
        DrawCurve(x - 140, x - 0, x - 10, y + 178, y + 190, y + 47, wing_shadow_color);
        glPopMatrix();
    }
}

void DrawBody()

{

    glPushMatrix();
    glRotatef(-50, 0, 0, 1);
    DrawFilledEllipse(120, 150, 0, 0, body_color);
    DrawFilledRect(-120, 150, 0, 150, 0, -150, -120, -150, background_color);
    DrawFilledCurve(80, 20, 80, 110, 0, -110, white_color);
    DrawFilledCurve(80, 170, 80, 110, 0, -110, white_color);
    glPopMatrix();
}

void DrawHead()
{
    DrawFilledEllipse(75, 75, 120, 100, body_color); // Drwaing head

    /*
    Drawing eye
    */
    DrawFilledEllipse(17.5, 17.5, 150, 110, white_color);
    DrawFilledEllipse(12.5, 12.5, 155, 112, iris_color); // Drawing iris
    DrawFilledEllipse(5, 5, 148, 113, white_color);

    /*
    Drawing cheek
    */
    DrawFilledEllipse(25, 14, 125, 82.5, cheek_color);
    DrawFilledEllipse(2.5, 5, 115, 82.5, white_color);
    DrawFilledEllipse(2.5, 5, 125, 82.5, white_color);
    DrawFilledEllipse(2.5, 5, 135, 82.5, white_color);

    DrawFilledRect(185, 105, 185, 75, 225, 90, 225, 90, beak_color); // Drawing beak
}

void DrawTail()
{
    DrawFilledRect(-75, -95, -110, -95, -250, -125, -230, -185, body_color);
    DrawFilledRect(-75, -95, -110, -95, -250, -125, -230, -185, body_color);
    DrawFilledRect(-75, -95, -110, -95, -250, -125, -230, -185, body_color);
}
/*
void Draw(void)
{
    glPushMatrix();
    glScalef(0.5, 0.5, 1.0);
    DrawBody();
    DrawWing(65, 20, false);
    DrawHead();
    DrawWing(100, -60, true);
    DrawTail();
    glPopMatrix();
}
*/
// Drawing position



static void special(int key, int x, int y)
{

    switch (key) {
    case GLUT_KEY_HOME:

        break;
    case GLUT_KEY_LEFT:


        break;
    case GLUT_KEY_RIGHT:

        break;
    case GLUT_KEY_UP:
        birdY += 0.1;
        cout << "The new translate value is: " << birdY << endl;
        break;
    case GLUT_KEY_DOWN:
        birdY -= 0.1;
        cout << "The new translate value is: " << birdY << endl;
        break;
    default:
        break;
    }
}


static
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {

        if (state == GLUT_UP) {
        }
    }

    if (button == GLUT_RIGHT_BUTTON) {

        if (state == GLUT_UP) {
        }
    }
}

static void motion(int x, int y)
{}

static void play(void)
{
    glutPostRedisplay();
}


void init() {
    //------- Texture ---------
    myTexture1 = LoadTexture(image1Path, 300, 225);

    if (myTexture1 == -1)
    {
        cout << "Error in loading the texture" << endl;
    }
    else
        cout << "The texture value is: " << myTexture1 << endl;



    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Set background color to black and opaque
    
    glMatrixMode(GL_PROJECTION);


    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
}

void reshapeFunc(GLint new_width, GLint new_hight)
{
    glViewport(0, 0, new_width, new_hight);
    win_width = new_width;
    win_hight = new_hight;

}
void drawText(float x, float y, const string& text) {

    glColor3f(1.0, 0.7, 0.8);
    glRasterPos2f(x, y);

    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}
void check(float x1, float x3, float x5, float x7, float y1, float y3, float y5, float y7) {
    if (!((birdX + birdWidth < x1) || (birdX > (x1 + columnWidth) || (birdY + birdHeight < y1) || (birdY > y3)))) {
        columnActive1 = false;
        columnActive2 = false;
        columnActive3 = false;
        columnActive4 = false;
        columnActive5 = false;
        columnActive6 = false;
        columnActive7 = false;
        columnActive8 = false;
        columnActive9 = false;
        columnActive10 = false;
        columnActive11 = false;
        columnActive12 = false;
        columnActive13 = false;
        columnActive14 = false;
        columnActive15 = false;
        treeActive = false;
        gameLost = true;
    }
    if (!((birdX + birdWidth < x5) || (birdX > (x5 + columnWidth) || (birdY + birdHeight < y5) || (birdY > y7)))) {
        columnActive1 = false;
        columnActive2 = false;
        columnActive3 = false;
        columnActive4 = false;
        columnActive5 = false;
        columnActive6 = false;
        columnActive7 = false;
        columnActive8 = false;
        columnActive9 = false;
        columnActive10 = false;
        columnActive11 = false;
        columnActive12 = false;
        columnActive13 = false;
        columnActive14 = false;
        columnActive15 = false;

         treeActive = false;
        gameLost = true;
    }
}
void pipe1()
{

    float columnBottom = 0.5;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE, myTexture1);
    //up 
    glBegin(GL_QUADS);
    glColor3f(0.0, 1.0, 0.0);

    float x1 = columnX1;
    float y1 = 0.8;
    glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

    float x2 = columnX1 + 0.1;
    float y2 = 0.8;
    glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

    float x3 = columnX1 + 0.1;
    float y3 = 1.0;
    glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

    float x4 = columnX1;
    float y4 = 1.0;
    glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

    glEnd();

    //bottom
    glBegin(GL_QUADS);
    glColor3f(0.0, 1.0, 0.0);

    float x5 = columnX1;
    float y5 = -1.0;
    glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

    float x6 = columnX1 + 0.1;
    float y6 = -1.0;
    glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

    float x7 = columnX1 + 0.1;
    float y7 = 0.1;
    glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

    float x8 = columnX1;
    float y8 = 0.1;
    glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

    glEnd();
    if (columnActive1) {
        columnX1 -= columnSpeed;

    }

    //stop pipe
    if (columnX1 < -2) {
        columnActive1 = false;

    }
    //score
    if (columnActive1 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn1) {
        score++;
        hasPassedLastColumn1 = false;
    }
    check(x1, x3, x5, x7, y1, y3, y5, y7);

}
void pipe2() {
    if (pipe2Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX2;
        float y1 = 0.5;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX2 + 0.1;
        float y2 = 0.5;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX2 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX2;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX2;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX2 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX2 + 0.1;
        float y7 = -0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX2;
        float y8 = -0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive2) {
            columnX2 -= columnSpeed;

        }

        //stop pipe
        if (columnX2 < -2) {
            columnActive2 = false;

        }
        //score
        if (columnActive2 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn2) {
            score++;
            hasPassedLastColumn2 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe3() {
    if (pipe3Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX3;
        float y1 = 0.27;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX3 + 0.1;
        float y2 = 0.27;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX3 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX3;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX3;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX3 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX3 + 0.1;
        float y7 = -0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX3;
        float y8 = -0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive3) {
            columnX3 -= columnSpeed;

        }

        //stop pipe
        if (columnX3 < -2) {
            columnActive3 = false;

        }
        //score
        if (columnActive3 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn3) {
            score++;
            hasPassedLastColumn3 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe4() {
    if (pipe4Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX4;
        float y1 = 0.7;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX4 + 0.1;
        float y2 = 0.7;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX4 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX4;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX4;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX4 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX4 + 0.1;
        float y7 = 0.25;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX4;
        float y8 = 0.25;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive4) {
            columnX4 -= columnSpeed;

        }

        //stop pipe
        if (columnX4 < -2) {
            columnActive4 = false;

        }
        //score
        if (columnActive4 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn4) {
            score++;
            hasPassedLastColumn4 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}

void pipe5() {
    if (pipe5Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX5;
        float y1 = 0.5;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX5 + 0.1;
        float y2 = 0.5;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX5 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX5;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX5;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX5 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX5 + 0.1;
        float y7 = 0.13;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX5;
        float y8 = 0.13;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive5) {
            columnX5 -= columnSpeed;

        }

        //stop pipe
        if (columnX5 < -2) {
            columnActive5 = false;

        }
        //score
        if (columnActive5 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn5) {
            score++;
            hasPassedLastColumn5 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}

void pipe6() {
    if (pipe6Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX6;
        float y1 = 0.5;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX6 + 0.1;
        float y2 = 0.5;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX6 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX6;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX6;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX6 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX6 + 0.1;
        float y7 = -0.1;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX6;
        float y8 = -0.1;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive6) {
            columnX6 -= columnSpeed;

        }

        //stop pipe
        if (columnX6 < -2) {
            columnActive6 = false;

        }
        //score
        if (columnActive6 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn6) {
            score++;
            hasPassedLastColumn6 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}

void pipe7() {
    if (pipe7Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX7;
        float y1 = 0.2;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX7 + 0.1;
        float y2 = 0.2;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX7 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX7;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX7;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX7 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX7 + 0.1;
        float y7 = -0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX7;
        float y8 = -0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive7) {
            columnX7 -= columnSpeed;

        }

        //stop pipe
        if (columnX7 < -2) {
            columnActive7 = false;

        }
        //score
        if (columnActive7 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn7) {
            score++;
            hasPassedLastColumn7 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}

void pipe8() {
    if (pipe8Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX8;
        float y1 = 0.8;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX8 + 0.1;
        float y2 = 0.8;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX8 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX8;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX8;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX8 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX8 + 0.1;
        float y7 = 0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX8;
        float y8 = 0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive8) {
            columnX8 -= columnSpeed;

        }

        //stop pipe
        if (columnX8 < -2) {
            columnActive8 = false;

        }
        //score
        if (columnActive8 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn8) {
            score++;
            hasPassedLastColumn8 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}

void pipe9() {
    if (pipe9Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX9;
        float y1 = 0.4;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX9 + 0.1;
        float y2 = 0.4;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX9 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX9;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX9;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX9 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX9 + 0.1;
        float y7 = -0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX9;
        float y8 = -0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive9) {
            columnX9 -= columnSpeed;

        }

        //stop pipe
        if (columnX9 < -2) {
            columnActive9 = false;

        }
        //score
        if (columnActive9 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn9) {
            score++;
            hasPassedLastColumn9 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe10() {
    if (pipe10Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX10;
        float y1 = 0.6;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX10 + 0.1;
        float y2 = 0.6;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX10 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX10;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX10;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX10 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX10 + 0.1;
        float y7 = 0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX10;
        float y8 = 0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive10) {
            columnX10 -= columnSpeed;

        }

        //stop pipe
        if (columnX10 < -2) {
            columnActive10 = false;

        }
        //score
        if (columnActive10 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn10) {
            score++;
            hasPassedLastColumn10 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe11() {
    if (pipe11Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX11;
        float y1 = 0.6;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX11 + 0.1;
        float y2 = 0.6;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX11 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX11;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX11;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX11 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX11 + 0.1;
        float y7 = -0.1;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX11;
        float y8 = -0.1;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive11) {
            columnX11 -= columnSpeed2;

        }

        //stop pipe
        if (columnX11 < -2) {
            columnActive11 = false;

        }
        //score
        if (columnActive11 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn11) {
            score++;
            hasPassedLastColumn11 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe12() {
    if (pipe12Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX12;
        float y1 = 0.3;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX12 + 0.1;
        float y2 = 0.3;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX12 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX12;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX12;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX12 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX12 + 0.1;
        float y7 = -0.25;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX12;
        float y8 = -0.25;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive12) {
            columnX12 -= columnSpeed2;

        }

        //stop pipe
        if (columnX12 < -2) {
            columnActive12 = false;

        }
        //score
        if (columnActive12 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn12) {
            score++;
            hasPassedLastColumn12 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe13() {
    if (pipe13Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX13;
        float y1 = 0.8;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX13 + 0.1;
        float y2 = 0.8;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX13 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX13;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX13;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX13 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX13 + 0.1;
        float y7 = 0.35;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX13;
        float y8 = 0.35;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive13) {
            columnX13 -= columnSpeed2;

        }

        //stop pipe
        if (columnX13 < -2) {
            columnActive13 = false;

        }
        //score
        if (columnActive13 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn13) {
            score++;
            hasPassedLastColumn13 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe14() {
    if (pipe14Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX14;
        float y1 = 0.5;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX14 + 0.1;
        float y2 = 0.5;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX14 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX14;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX14;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX14 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX14 + 0.1;
        float y7 = 0.2;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX14;
        float y8 = 0.2;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive14) {
            columnX14 -= columnSpeed2;

        }

        //stop pipe
        if (columnX14 < -2) {
            columnActive14 = false;

        }
        //score
        if (columnActive14 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn14) {
            score++;
            hasPassedLastColumn14 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
void pipe15() {
    if (pipe15Active) {
        //up 
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x1 = columnX15;
        float y1 = 0.4;
        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);

        float x2 = columnX15 + 0.1;
        float y2 = 0.4;
        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);

        float x3 = columnX15 + 0.1;
        float y3 = 1.0;
        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);

        float x4 = columnX15;
        float y4 = 1.0;
        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);

        glEnd();

        //bottom
        glBegin(GL_QUADS);
        glColor3f(0.0, 1.0, 0.0);

        float x5 = columnX15;
        float y5 = -1.0;
        glTexCoord2f(0.0, 0.0); glVertex2f(x5, y5);

        float x6 = columnX15 + 0.1;
        float y6 = -1.0;
        glTexCoord2f(1.0, 0.0); glVertex2f(x6, y6);

        float x7 = columnX15 + 0.1;
        float y7 = -0.3;
        glTexCoord2f(1.0, 1.0); glVertex2f(x7, y7);

        float x8 = columnX15;
        float y8 = -0.3;
        glTexCoord2f(0.0, 1.0); glVertex2f(x8, y8);

        glEnd();
        if (columnActive15) {
            columnX15 -= columnSpeed2;

        }

        //stop pipe
        if (columnX15 < -2) {
            columnActive15 = false;

        }
        //score
        if (columnActive15 && birdX > (x1 + columnWidth) && birdX < (x1 + 2 * columnWidth) && hasPassedLastColumn15) {
            score++;
            hasPassedLastColumn15 = false;
        }
        check(x1, x3, x5, x7, y1, y3, y5, y7);
    }
}
//void pipe16() {
//    if (pipe16Active) {
//        
//        draw_tree();
//        glBegin(GL_QUADS);
//        glColor4f(0.0, 1.0, 0.0, 0.0);
//
//        float x1 = columnX15;
//        float y1 = -1.0;
//        glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);
//
//        float x2 = columnX15 + 0.1;
//        float y2 = -1.0;
//        glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);
//
//        float x3 = columnX15 + 0.1;
//        float y3 = 1.0;
//        glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);
//
//        float x4 = columnX15;
//        float y4 = 1.0;
//        glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);
//
//        glEnd();
//
//
//
//        glEnd();
//        if (columnActive16) {
//            columnX16 -= columnSpeed;
//            X-= columnSpeed;
//
//        }
//
//        //stop pipe
//        if (columnX16 < -2) {
//            columnActive16 = false;
//
//        }
//
//        if (!((birdX + birdWidth < x1) || (birdX > (x1 + columnWidth) || (birdY + birdHeight < y1) || (birdY > y3)))) {
//            columnActive16 = false;
//            gameWin = true;
//        }
//       
//    }
//}

void draw_tree() {
    if (tree1Active) {
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.3, 0); 

        float trunkX1 = treeX+0.02;
        float trunkY1 = 0.3;
        glVertex2f(trunkX1, trunkY1);

        float trunkX2 = treeX + 0.06;
        float trunkY2 = 0.3;
        glVertex2f(trunkX2, trunkY2);

        float trunkX3 = treeX + 0.06;
        float trunkY3 = -0.2;
        glVertex2f(trunkX3, trunkY3);

        float trunkX4 = treeX + 0.02;
        float trunkY4 = -0.2;
        glVertex2f(trunkX4, trunkY4);

        
        
            glColor3f(0.0f, 0.8f, 0.0f); 
            drawCircle(treeX + 0.008f, 0.18f, 0.09f);
            drawCircle(treeX + 0.01f, 0.22f, 0.09f);
            drawCircle(treeX + 0.04f, 0.26f, 0.09f);
            drawCircle(treeX + 0.08f, 0.24f, 0.09f);
            
        glBegin(GL_QUADS);
                
        
                float x1 = treeX;
                float y1 = -1.0;
                glTexCoord2f(0.0, 0.0); glVertex2f(x1, y1);
        
                float x2 = treeX ;
                float y2 = -1.0;
                glTexCoord2f(1.0, 0.0); glVertex2f(x2, y2);
        
                float x3 = treeX ;
                float y3 = 1.0;
                glTexCoord2f(1.0, 1.0); glVertex2f(x3, y3);
        
                float x4 = treeX;
                float y4 = 1.0;
                glTexCoord2f(0.0, 1.0); glVertex2f(x4, y4);
        
                glEnd();
       if (!((birdX + birdWidth < x1) || (birdX > (x1 + columnWidth) || (birdY + birdHeight < y1) || (birdY > y3)))) {
           
                gameWin = true;
                treeActive = false;
                          }

        
        if (treeActive) {
            treeX -= columnSpeed;
        }

        
        if (treeX < -2) {
            treeActive = false;
        }
    }
}

void bird() {

    DrawBody();
    DrawWing(65, 20, false);
    DrawHead();
    DrawWing(100, -60, true);
    DrawTail();


}

void backg() {
    glClearColor(0, 0, 0, 0); //                         
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0); //                 

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawrectangel();
    glColor3f(1.0f, 1.0f, 1.0f); // white
    //cloud1
    drawCircle(-0.1f, 0.4f, 0.1f); //       1
    drawCircle(0.0f, 0.4f, 0.1f); //       2
    drawCircle(0.1f, 0.4f, 0.1f); //       3
    //cloud2
    drawCircle(0.6f, 0.6f, 0.1f); //       1
    drawCircle(0.7f, 0.6f, 0.1f); //       2
    drawCircle(0.8f, 0.6f, 0.1f); //       3
    //cloud3
    drawCircle(-0.6f, 0.5f, 0.1f); //       1
    drawCircle(-0.7f, 0.5f, 0.1f); //       2
    drawCircle(-0.8f, 0.5f, 0.1f); //       3
    glColor3f(1.0f, 1.0f, 0.0f); // white
    drawCircle(0.3f, 0.7f, 0.12f); //       3
   
    

    glFlush();
}
void startUI()
{

    backg();
    glColor3f(1.0, 0.7, 0.8);
    glRasterPos3f(-0.15, 0.8, 0.0);
    char text[] = "Lost Bird Game";
    for (int i = 0; i < strlen(text); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    glColor3f(1.0, 0.8, 0.9);
    glRasterPos3f(-0.38, -0.7, 0.0);
    char text2[] = "Press SPACE Button to start The Game";
    for (int i = 0; i < strlen(text2); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text2[i]);
    }
    glutSwapBuffers();

}


void RestartGame(int val) {

    birdX = 0.0;
    birdY = 0.0;
    score = 0;
    level = 1;
    gameLost = false;
    gameWin = false;


    columnX1 = 1.0;
    columnX2 = 1.0;
    columnX3 = 1.0;
    columnX4 = 1.0;
    columnX5 = 1.0;
    columnX6 = 1.0;
    columnX7 = 1.0;
    columnX8 = 1.0;

    columnX9 = 1.0;
    columnX10 = 1.0;
    columnX11 = 1.0;
    columnX12 = 1.0;
    columnX13 = 1.0;
    columnX14 = 1.0;
    columnX15 = 1.0;
     treeX = 1.0;

     treeActive = true;
     tree1Active = false;

    hasPassedLastColumn1 = true;
    hasPassedLastColumn2 = true;
    hasPassedLastColumn3 = true;
    hasPassedLastColumn4 = true;
    hasPassedLastColumn5 = true;
    hasPassedLastColumn6 = true;
    hasPassedLastColumn7 = true;
    hasPassedLastColumn8 = true;

    hasPassedLastColumn9 = true;
    hasPassedLastColumn10 = true;
    hasPassedLastColumn11 = true;
    hasPassedLastColumn12 = true;
    hasPassedLastColumn13 = true;
    hasPassedLastColumn14 = true;
    hasPassedLastColumn15 = true;


    columnActive1 = true;
    columnActive2 = true;
    columnActive3 = true;
    columnActive4 = true;
    columnActive5 = true;
    columnActive6 = true;
    columnActive7 = true;
    columnActive8 = true;

    columnActive9 = true;
    columnActive10 = true;
    columnActive11 = true;
    columnActive12 = true;
    columnActive13 = true;
    columnActive14 = true;
    columnActive15 = true;
    columnSpeed = 0.003;
    countdown2 = 3 * 60;
    countdown3 = 6 * 60;
    countdown4 = 9 * 60;
    countdown5 = 12 * 60;
    countdown6 = 15 * 60;
    countdown7 = 18 * 60;
    countdown8 = 21 * 60;
    countdown9 = 24 * 60;
    countdown10 = 27 * 60;

     columnSpeed2 = 0.005;
     countdown11 = 47 * 60;
     countdown12 = 49 * 60;
     countdown13 = 51 * 60;
     countdown14 = 53 * 60;
     countdown15 = 55 * 60;
     countdown16 = 59 * 60;

    pipe2Active = false;
    pipe3Active = false;
    pipe4Active = false;
    pipe5Active = false;
    pipe6Active = false;
    pipe7Active = false;
    pipe8Active = false;

    pipe9Active = false;
    pipe10Active = false;
    pipe11Active = false;
    pipe12Active = false;
    pipe13Active = false;
    pipe14Active = false;
    pipe15Active = false;

    glutDisplayFunc(startUI);
    glutPostRedisplay();

}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    backg();
    
    glLoadIdentity();
    glEnable(GL_TEXTURE_2D);

    pipe1();
    pipe2();
    pipe3();
    pipe4();
    pipe5();
    pipe6();
    pipe7();
    pipe8();
    pipe9();
    pipe10();
    pipe11();
    pipe12();
    pipe13();
    pipe14();
    pipe15();
    glDisable(GL_TEXTURE_2D);

    draw_tree();

    glPushMatrix();
    glTranslatef(0.0, birdY, 0.0f);
    glScalef(0.00035, 0.00035, 1.0);
    bird();
    glPopMatrix();
    
    
    

    if (countdown2 > 0) {
        countdown2--;
    }
    else {
        pipe2Active = true;
    }
    if (countdown3 > 0) {
        countdown3--;
    }
    else {
        pipe3Active = true;
    }
    if (countdown4 > 0) {
        countdown4--;
    }
    else {
        pipe4Active = true;
    }
    if (countdown5 > 0) {
        countdown5--;
    }
    else {
        pipe5Active = true;
    }

    if (countdown6 > 0) {
        countdown6--;
    }
    else {
        pipe6Active = true;
    }

    if (countdown7 > 0) {
        countdown7--;
    }
    else {
        pipe7Active = true;
    }

    if (countdown8 > 0) {
        countdown8--;
    }
    else {
        pipe8Active = true;
    }

    if (countdown9 > 0) {
        countdown9--;
    }
    else {
        pipe9Active = true;
    }
    if (countdown10 > 0) {
        countdown10--;
    }
    else {
        pipe10Active = true;
    }
    //

    if (score == 10) {
        level += 1;
        drawText(0.5, 0.0, "Level: 2 \n Are you ready!!!");
    }
    //
    if (countdown11 > 0) {
        countdown11--;
    }
    else {
        pipe11Active = true;
    }
    if (countdown12 > 0) {
        countdown12--;
    }
    else {
        pipe12Active = true;
    }
    if (countdown13 > 0) {
        countdown13--;
    }
    else {
        pipe13Active = true;
    }
    if (countdown14 > 0) {
        countdown14--;
    }
    else {
        pipe14Active = true;
    }
    if (countdown15 > 0) {
        countdown15--;
    }
    else {
        pipe15Active = true;
    }
    if (countdown16 > 0) {
        countdown16--;
        
    }
    else {
        tree1Active = true;
    }
    if (gameLost) {
        drawText(-0.2, 0.0, "You lost");
        glutTimerFunc(2000, RestartGame, 0);

    }
    if (gameWin) {

        drawText(-0.2, 0.0, "You win");
        glutTimerFunc(3000, RestartGame, 0);

    }

    std::stringstream ss;
    ss << "Score: " << score;
    std::string scoreText = ss.str();
    drawText(-0.9, 0.9, scoreText);




    glFlush();
    glutSwapBuffers();
}

void keys(unsigned char keyPressed, int x, int y) // key handling
{
    switch (keyPressed)
    {
    case 'q':
    case 27:
        exit(0);
        break;
    case ' ':

        glutDisplayFunc(display);
        glutPostRedisplay();
        break;


    default:
        fprintf(stderr, "\nKeyboard commands:\n\n"
            "t, T        - translate \n"
            "left  mouse - scale \n"
            "right mouse - reflect \n"
            "q, <esc>    - Quit\n");
        break;
    }
}

int main(int argc, char** argv)
{

    glutInit(&argc, argv);               		  // Initialize GLUT
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);   //  Specify the display Mode ñ RGB, RGBA or color 				              //  Index, single or double Buffer
    glutInitWindowSize(800, 500);  		 // Set the window's initial width & height
    glutInitWindowPosition(50, 50); 		 // Position the window's initial top-left corner
    PlaySound(TEXT("assets/voice.wav"), NULL, SND_ASYNC);
    glutCreateWindow("LOST BIRD");    // Create a window with the given title
    init();

    transValue = 0.0;
    scaleValue = 1.0;

    glutIdleFunc(play);
    glutDisplayFunc(startUI);
    glutReshapeFunc(reshapeFunc);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keys);
    glutSpecialFunc(special);

    glutMainLoop();           		// Enter the infinitely event-processing loop

    return 0;
}
