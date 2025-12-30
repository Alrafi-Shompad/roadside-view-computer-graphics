#include<iostream>
#include<windows.h>
#include <mmsystem.h>
#include <GL/glut.h>
#include <stdio.h>
#include <GL/gl.h>
#include <math.h>

using namespace std;


// Cloud positions (X-coordinates)
float cloudPositions[8] = {100.0f, 250.0f,325.0f,450.0f, 600.0f, 750.0f,850.0f,950.f};
float smokeY1 = 385;
float boatPosition = 0.0;
float boatSpeed = 0.5f;
float carPosition = 150;
float carSpeed = 2.0f;
float busPosition = -200;
float busSpeed = 0.25f;
float airplaneX = 1000;
float planeSpeed = 2.0f;
bool vm = false;
bool cm = false;
void circle(float rx, float ry, float cx, float cy) {
    glBegin(GL_POLYGON);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.1416f * i / 100;
        float x = rx * cosf(angle);
        float y = ry * sinf(angle);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void cloud(float tx, float ty) {
    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);

    glColor3f(1.0f, 1.0f, 1.0f); // White color
    circle(15, 15, 0, 0);    // Main part
    circle(13, 13, -18, 9);  // Left part
    circle(13, 13, 18, 9);   // Right part
    circle(13, 13, 0, 18);   // Top part
    glPopMatrix();
}
void smoke() {
    glColor3f(0.6f, 0.6f, 0.6f); // Light gray

    // Smoke from Chimney 1
    circle(8, 8, 222, smokeY1);
    circle(6, 6, 225, smokeY1 + 10);
    circle(4, 4, 228, smokeY1 + 18);

    // Smoke from Chimney 2
    circle(8, 8, 232, smokeY1);
    circle(6, 6, 235, smokeY1 + 10);
    circle(4, 4, 238, smokeY1 + 18);

}



void sun() {
    glPushMatrix();
    glTranslatef(800.0f, 450.0f, 0.0f); // Position

    glColor3f(1.0f, 1.0f, 0.0f); // Yellow color
    circle(25, 25, 0, 0);

    glPopMatrix();
}
void moon() {
    glPushMatrix();
    glTranslatef(800.0f, 450.0f, 0.0f); // Position

    glColor3f(1.0f, 1.0f, 1.0f); // white color
    circle(25, 25, 0, 0);

    glPopMatrix();
}


void sky() {
    glColor3f(0.53f, 0.81f, 0.92f); // Light blue sky
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 500);
    glVertex2f(0, 500);
    glEnd();
}

void sky_n() {
    glColor3f(0.0f, 0.0f, 0.0f); // Light blue sky
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 500);
    glVertex2f(0, 500);
    glEnd();

  //stars
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f); // White color for stars

    // y-axis values above 380
    glVertex2f(10.5f, 450.5f);
    glVertex2f(100.5f, 420.5f);
    glVertex2f(150.5f, 430.5f);
    glVertex2f(200.0f, 480.5f);
    glVertex2f(250.0f, 450.5f);
    glVertex2f(300.0f, 460.5f);
    glVertex2f(350.0f, 470.5f);
    glVertex2f(400.0f, 420.5f);
    glVertex2f(460.0f, 480.5f);
    glVertex2f(510.0f, 495.5f);
    glVertex2f(550.0f, 440.5f);
    glVertex2f(600.0f, 470.5f);
    glVertex2f(650.0f, 480.0f);
    glVertex2f(700.0f, 490.5f);
    glVertex2f(750.0f, 460.5f);
    glVertex2f(800.0f, 420.5f);
    glVertex2f(850.0f, 460.5f);
    glVertex2f(900.0f, 490.5f);
    glVertex2f(30.5f, 475.5f);
    glVertex2f(130.0f, 485.5f);
    glVertex2f(200.5f, 495.0f);
    glVertex2f(270.5f, 485.0f);
    glVertex2f(320.5f, 490.0f);
    glVertex2f(380.0f, 480.0f);
    glVertex2f(440.0f, 475.0f);
    glVertex2f(500.0f, 490.5f);
    glVertex2f(560.0f, 470.5f);
    glVertex2f(610.0f, 490.5f);
    glVertex2f(680.0f, 475.5f);
    glVertex2f(730.0f, 460.5f);
    glVertex2f(790.0f, 490.5f);
    glVertex2f(850.0f, 485.0f);
    glVertex2f(900.0f, 460.5f);
    glVertex2f(950.0f, 470.5f);
    glVertex2f(975.0f, 455.5f);

    glEnd();

}
void road2() { //bottom road
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 100);
    glVertex2f(0, 100);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0,50);
    glVertex2f(1000,50);
    glEnd();

   glColor3f(0.0f, 0.5f, 0.0f); // green color for the border
    glBegin(GL_QUADS);
    glVertex2f(0, 100);
    glVertex2f(1000, 100);
    glVertex2f(1000, 110);
    glVertex2f(0, 110);
    glEnd();

}

void car() {
    glPushMatrix();
     glTranslatef(carPosition, 230.0f, 0.0f);


    glScalef(0.5f, 0.5f, 0.0f);


    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(210, 20);
    glVertex2f(340, 20);
    glVertex2f(350, 40);
    glVertex2f(330, 60);
    glVertex2f(220, 60);
    glVertex2f(200, 40);
    glEnd();

    // Car Roof
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(230, 60);
    glVertex2f(320, 60);
    glVertex2f(305, 85);
    glVertex2f(245, 85);
    glEnd();

    // Windows
    glColor3f(0.5f, 0.8f, 1.0f); // Light blue for windows
    glBegin(GL_QUADS);
    glVertex2f(250, 65);
    glVertex2f(300, 65);
    glVertex2f(290, 80);
    glVertex2f(260, 80);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(15, 15, 230, 20);
    circle(15, 15, 320, 20);

    // Wheel Caps
    glColor3f(0.7f, 0.7f, 0.7f);
    circle(7, 7, 230, 20);
    circle(7, 7, 320, 20);

    glPopMatrix();
}
void car_n() {
    glPushMatrix();
     glTranslatef(carPosition, 230.0f, 0.0f); // Position

    glScalef(0.5f, 0.5f, 0.0f);

    // Car Body
    glColor3f(0.46f, 0.12f, 0.12f);
    glBegin(GL_POLYGON);
    glVertex2f(210, 20);
    glVertex2f(340, 20);
    glVertex2f(350, 40);
    glVertex2f(330, 60);
    glVertex2f(220, 60);
    glVertex2f(200, 40);
    glEnd();

    // Car Roof
    glColor3f(0.46f, 0.12f, 0.12f);
    glBegin(GL_POLYGON);
    glVertex2f(230, 60);
    glVertex2f(320, 60);
    glVertex2f(305, 85);
    glVertex2f(245, 85);
    glEnd();

    // Windows
    glColor3f(1.0f, 1.0f, 0.0f); // yellow for windows
    glBegin(GL_QUADS);
    glVertex2f(250, 65);
    glVertex2f(300, 65);
    glVertex2f(290, 80);
    glVertex2f(260, 80);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(15, 15, 230, 20);
    circle(15, 15, 320, 20);

    // Wheel Caps
    glColor3f(0.7f, 0.7f, 0.7f);
    circle(7, 7, 230, 20);
    circle(7, 7, 320, 20);

    glPopMatrix();

}


void bus() {
    glPushMatrix();
    glTranslatef(busPosition, 0.0f, 0.0f); // Horizontal movement

     glScalef(0.9f, 0.9f, 0.0f);


    glBegin(GL_POLYGON);
    glColor3f(0.325f, 0.902f, 0.122f); // Green color for the bus body
    glVertex2d(20, 40);
    glVertex2d(400, 40);
    glVertex2d(420, 80);
    glVertex2d(420, 160);
    glVertex2d(400, 190);
    glVertex2d(20, 190);
    glVertex2d(10, 160);
    glVertex2d(10, 40);
    glEnd();

    // Bus Body Line Design
    glLineWidth(5);
    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(20, 90);
    glVertex2d(200, 90);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(80, 80);
    glVertex2d(300, 80);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(60, 100);
    glVertex2d(320, 100);
    glEnd();

    // Bus Windows
    glBegin(GL_QUADS);
    glColor3f(0.831f, 0.98f, 0.957f);
    glVertex2d(40, 120);
    glVertex2d(380, 120);
    glVertex2d(380, 170);
    glVertex2d(40, 170);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.831f, 0.98f, 0.957f);
    glVertex2d(340, 140);
    glVertex2d(380, 100);
    glVertex2d(390, 100);
    glVertex2d(390, 170);
    glVertex2d(350, 170);
    glEnd();

   glLineWidth(5); //srtipe 1
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(40, 120);
    glVertex2d(40, 170);
    glEnd();

    glLineWidth(5); //srtipe 2
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(80, 120);
    glVertex2d(80, 170);
    glEnd();

    glLineWidth(5); //srtipe 3
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
   glVertex2d(120, 120);
    glVertex2d(120, 170);
    glEnd();

     glLineWidth(5); //srtipe 4
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
   glVertex2d(160, 120);
    glVertex2d(160, 170);
    glEnd();


     glLineWidth(5); //srtipe 5
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(200, 120);
    glVertex2d(200, 170);
    glEnd();

     glLineWidth(5); //srtipe 6
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(240, 120);
    glVertex2d(240, 170);
    glEnd();

     glLineWidth(5); //srtipe 7
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(280, 120);
    glVertex2d(280, 170);
    glEnd();


     glLineWidth(5); //srtipe 8
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(320, 120);
    glVertex2d(320, 170);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    circle(30, 30, 350, 50);
    circle(30, 30, 60, 50);

    // Inner Wheels
    glColor3f(1.0f, 1.0f, 1.0f);
    circle(20, 20, 350, 50);
    circle(20, 20, 60, 50);

    // Left Wheel Plus
    glLineWidth(2);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(60, 30);
    glVertex2d(60, 70);
    glVertex2d(40, 50);
    glVertex2d(80, 50);
    glEnd();

    // Right Wheel Plus
    glLineWidth(2);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(350, 30);
    glVertex2d(350, 70);
    glVertex2d(330, 50);
    glVertex2d(370, 50);
    glEnd();

    glPopMatrix();
}
void bus_n() {
    glPushMatrix();
    glTranslatef(busPosition, 0.0f, 0.0f); // Horizontal movement

     glScalef(0.9f, 0.9f, 0.0f);

    // Smaller Bus Body
    glBegin(GL_POLYGON);
    glColor3f(0.07f, 0.39f, 0.15f);
    glVertex2d(20, 40);
    glVertex2d(400, 40);
    glVertex2d(420, 80);
    glVertex2d(420, 160);
    glVertex2d(400, 190);
    glVertex2d(20, 190);
    glVertex2d(10, 160);
    glVertex2d(10, 40);
    glEnd();

    // Bus Body Line Design
    glLineWidth(5);
    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(20, 90);
    glVertex2d(200, 90);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(80, 80);
    glVertex2d(300, 80);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex2d(60, 100);
    glVertex2d(320, 100);
    glEnd();

    // Bus Windows
    glBegin(GL_QUADS);
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex2d(40, 120);
    glVertex2d(380, 120);
    glVertex2d(380, 170);
    glVertex2d(40, 170);
    glEnd();

   glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex2d(340, 140);
    glVertex2d(380, 100);
    glVertex2d(390, 100);
    glVertex2d(390, 170);
    glVertex2d(350, 170);
    glEnd();



    glLineWidth(5); //srtipe 1
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(40, 120);
    glVertex2d(40, 170);
    glEnd();

    glLineWidth(5); //srtipe 2
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(80, 120);
    glVertex2d(80, 170);
    glEnd();

    glLineWidth(5); //srtipe 3
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
   glVertex2d(120, 120);
    glVertex2d(120, 170);
    glEnd();

     glLineWidth(5); //srtipe 4
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
   glVertex2d(160, 120);
    glVertex2d(160, 170);
    glEnd();


     glLineWidth(5); //srtipe 5
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(200, 120);
    glVertex2d(200, 170);
    glEnd();

     glLineWidth(5); //srtipe 6
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(240, 120);
    glVertex2d(240, 170);
    glEnd();

     glLineWidth(5); //srtipe 7
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(280, 120);
    glVertex2d(280, 170);
    glEnd();


     glLineWidth(5); //srtipe 8
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(320, 120);
    glVertex2d(320, 170);
    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    circle(30, 30, 350, 50);
    circle(30, 30, 60, 50);


    glColor3f(1.0f, 1.0f, 1.0f);
    circle(20, 20, 350, 50);
    circle(20, 20, 60, 50);

    // Left Wheel Plus
    glLineWidth(2);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(60, 30);
    glVertex2d(60, 70);
    glVertex2d(40, 50);
    glVertex2d(80, 50);
    glEnd();

    // Right Wheel Plus
    glLineWidth(2);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(350, 30);
    glVertex2d(350, 70);
    glVertex2d(330, 50);
    glVertex2d(370, 50);
    glEnd();

    glPopMatrix();
}
void boat() {
    glPushMatrix();
    glTranslatef(boatPosition, 0.0f, 0.0f); // Move  horizontally

    // Boat Hull
    glColor3f(0.5, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(450, 150);
    glVertex2f(550, 150);
    glVertex2f(590, 190);
    glVertex2f(420, 190);
    glEnd();

     // bar
    glColor3f(1.0, 0.0, 0.0); // Red
    glBegin(GL_POLYGON);
    glVertex2f(445, 165);
    glVertex2f(560, 165);
    glVertex2f(580, 180);
    glVertex2f(430, 180);
    glEnd();

    // Boat Cabin
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON);
    glVertex2f(460, 190);
    glVertex2f(550, 190);
    glVertex2f(530, 220);
    glVertex2f(460, 220);
    glEnd();

     // Boat Cabin glass
    glColor3f(0.0, 1.0, 1.0);
    glBegin(GL_POLYGON);
    glVertex2f(500, 190);
    glVertex2f(550, 190);
    glVertex2f(537, 210);
    glVertex2f(500, 210);
    glEnd();

    glPopMatrix();
}
void boat_n() {
     glPushMatrix();
    glTranslatef(boatPosition, 0.0f, 0.0f); // Move  horizontally

    // Boat Hull
    glColor3f(0.5, 0.0, 0.0); // Red color for the hull
    glBegin(GL_POLYGON);
    glVertex2f(450, 150);
    glVertex2f(550, 150);
    glVertex2f(590, 190);
    glVertex2f(420, 190);
    glEnd();

     // bar
    glColor3f(1.0, 0.0, 0.0); // Red color for the hull
    glBegin(GL_POLYGON);
    glVertex2f(445, 165);
    glVertex2f(560, 165);
    glVertex2f(580, 180);
    glVertex2f(430, 180);
    glEnd();

    // Boat Cabin
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON);
    glVertex2f(460, 190);
    glVertex2f(550, 190);
    glVertex2f(530, 220);
    glVertex2f(460, 220);
    glEnd();

     // Boat Cabin glass
    glColor3f(1.0, 1.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(500, 190);
    glVertex2f(550, 190);
    glVertex2f(537, 210);
    glVertex2f(500, 210);
    glEnd();

    glPopMatrix();
}
void airplane() {
    glPushMatrix();
    glTranslatef(airplaneX, 450, 0);

    glScalef(0.4f, 0.4f, 0.0f);

    // Body
    glColor3f(0.7f, 0.9f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(150, 0);
    glVertex2f(165, 40);
    glVertex2f(150, 40);
    glVertex2f(140, 20);
    glVertex2f(25, 20);
    glVertex2f(25,0);
    glEnd();

    // Bottom section
    glColor3f(0.1f, 0.6f, 0.9f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 0);
    glVertex2f(150, 0);
    glVertex2f(140, -10);
    glVertex2f(10, -10);
    glEnd();

    // Cockpit Window
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(2, 0);
    glVertex2f(25, 0);
    glVertex2f(25, 20);
    glVertex2f(5, 5);
    glEnd();

    //wings
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(80,-20);
    glVertex2f(110, -20);
    glVertex2f(80,0 );
    glVertex2f(50, 0);
    glEnd();

    // Windows
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 0.0f); // White color for stars

    glVertex2f(30,10);
    glVertex2f(50,10);
    glVertex2f(70,10);
    glVertex2f(90,10);
    glVertex2f(110,10);
    glVertex2f(130,10);
    glEnd();

    glPopMatrix();
}

void river() {
    glColor3f(0.0f, 0.0f, 1.0f); // Blue color for the river
    glBegin(GL_QUADS);
    glVertex2f(0, 100);
    glVertex2f(1000, 100);
    glVertex2f(1000, 225);
    glVertex2f(0, 225);
    glEnd();

}
void river_n() {
    glColor3f(0.19f, 0.18f, 0.48f); // Blue color for the river
    glBegin(GL_QUADS);
    glVertex2f(0, 100);
    glVertex2f(1000, 100);
    glVertex2f(1000, 225);
    glVertex2f(0, 225);
    glEnd();

}
void road1() {  //top road
    glColor3f(0.0f, 0.0f, 0.0f); // black color
    glBegin(GL_QUADS);
    glVertex2f(0, 225);
    glVertex2f(1000, 225);
    glVertex2f(1000, 275);
    glVertex2f(0, 275);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(0,245);
    glVertex2f(1000,245);
    glEnd();

     glColor3f(0.0f, 0.5f, 0.0f); // green color for the border
    glBegin(GL_QUADS);
    glVertex2f(0, 225);
    glVertex2f(1000, 225);
    glVertex2f(1000, 230);
    glVertex2f(0, 230);
    glEnd();

}
void ground() {
    glColor3f(0.13f, 0.55f, 0.13f); // Green color for ground
    glBegin(GL_QUADS);
    glVertex2f(0, 275);
    glVertex2f(1000, 275);
    glVertex2f(1000, 300);
    glVertex2f(0, 300);
    glEnd();
}
void ground_n() {
    glColor3f(0.07f, 0.39f, 0.15f); // Green color for ground
    glBegin(GL_QUADS);
    glVertex2f(0, 275);
    glVertex2f(1000, 275);
    glVertex2f(1000, 300);
    glVertex2f(0, 300);
    glEnd();
}
void house1() {
    glColor3f(0.8f, 0.8f, 0.8f); // Light gray color for the building
    glBegin(GL_QUADS);
    glVertex2f(300, 275);
    glVertex2f(400, 275);
    glVertex2f(400, 400);
    glVertex2f(300, 400);
    glEnd();

    // door
    glColor3f(0.5f, 0.35f, 0.05f); // Brown color for the door
    glBegin(GL_QUADS);
    glVertex2f(340, 275);
    glVertex2f(360, 275);
    glVertex2f(360, 310);
    glVertex2f(340, 310);
    glEnd();


    glColor3f(0.0f, 0.0f, 1.0f); // Blue color for the window
    glBegin(GL_QUADS);
    glVertex2f(305, 330);
    glVertex2f(395, 330);
    glVertex2f(395, 390);
    glVertex2f(305, 390);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,360);
    glVertex2f(395,360);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,380);
    glVertex2f(395,380);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,340);
    glVertex2f(395,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(350,390);
    glVertex2f(350,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(370,390);
    glVertex2f(370,330);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(390,390);
    glVertex2f(390,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(330,390);
    glVertex2f(330,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(310,390);
    glVertex2f(310,330);
    glEnd();

}
void house1_n() {
    glColor3f(0.28f, 0.28f, 0.28f); // Light gray color for the building
    glBegin(GL_QUADS);
    glVertex2f(300, 275);
    glVertex2f(400, 275);
    glVertex2f(400, 400);
    glVertex2f(300, 400);
    glEnd();

   // door
    glColor3f(0.5f, 0.35f, 0.05f); // Brown color for the door
    glBegin(GL_QUADS);
    glVertex2f(340, 275);
    glVertex2f(360, 275);
    glVertex2f(360, 310);
    glVertex2f(340, 310);
    glEnd();

    //window
    glColor3f(1.0f, 1.0f, 0.0f); // yellow color for the window
    glBegin(GL_QUADS);
    glVertex2f(305, 330);
    glVertex2f(395, 330);
    glVertex2f(395, 390);
    glVertex2f(305, 390);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,360);
    glVertex2f(395,360);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,380);
    glVertex2f(395,380);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(305,340);
    glVertex2f(395,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(350,390);
    glVertex2f(350,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(370,390);
    glVertex2f(370,330);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(390,390);
    glVertex2f(390,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(330,390);
    glVertex2f(330,330);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(310,390);
    glVertex2f(310,330);
    glEnd();

}


void factory() {
    glColor3f(0.8f, 0.5f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(125, 295);
    glVertex2f(250, 295);
    glVertex2f(250, 350);
    glVertex2f(125, 350);
    glEnd();

    glColor3f(0.8f, 0.5f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(50, 290);
    glVertex2f(140, 290);
    glVertex2f(140, 370);
    glVertex2f(50, 370);
    glEnd();

    //roof
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(50, 370);
    glVertex2f(140, 370);
    glVertex2f(95, 400);
    glEnd();

    //window
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(60, 330);
    glVertex2f(130, 330);
    glVertex2f(130, 360);
    glVertex2f(60, 360);
    glEnd();


    //line
    glColor3f(0.0f, 0.0f, 0.0f); //h-line
    glBegin(GL_LINES);
    glVertex2f(60,345);
    glVertex2f(130,345);
    glEnd();

        //line
    glColor3f(0.0f, 0.0f, 0.0f); //var-line
    glBegin(GL_LINES);
    glVertex2f(95,330);
    glVertex2f(95,360);
    glEnd();


    //door
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(170, 295);
    glVertex2f(240, 295);
    glVertex2f(240, 335);
    glVertex2f(170, 335);
    glEnd();

    //chimney 1

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(220, 350);
    glVertex2f(225, 350);
    glVertex2f(225, 385);
    glVertex2f(220, 375);
    glEnd();

    //chimney 2

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(230, 350);
    glVertex2f(235, 350);
    glVertex2f(235, 385);
    glVertex2f(230, 375);
    glEnd();

    //road to factory

     glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(130, 275);
    glVertex2f(200, 275);
    glVertex2f(220, 295);
    glVertex2f(170, 295);
    glEnd();

    //line
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(160,275);
    glVertex2f(190,295);
    glEnd();

}
void factory_n() {

    glColor3f(0.55f, 0.36f, 0.03f);
    glBegin(GL_QUADS);
    glVertex2f(125, 295);
    glVertex2f(250, 295);
    glVertex2f(250, 350);
    glVertex2f(125, 350);
    glEnd();

    glColor3f(0.55f, 0.36f, 0.03f);
    glBegin(GL_QUADS);
    glVertex2f(50, 290);
    glVertex2f(140, 290);
    glVertex2f(140, 370);
    glVertex2f(50, 370);
    glEnd();

    //roof
    glColor3f(0.46f, 0.12f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(50, 370);
    glVertex2f(140, 370);
    glVertex2f(95, 400);
    glEnd();


    glColor3f(1.0f, 1.0f, 0.0f); // yellow color for the window
    glBegin(GL_QUADS);
    glVertex2f(60, 330);
    glVertex2f(130, 330);
    glVertex2f(130, 360);
    glVertex2f(60, 360);
    glEnd();


    //line
    glColor3f(0.0f, 0.0f, 0.0f); //h-line
    glBegin(GL_LINES);
    glVertex2f(60,345);
    glVertex2f(130,345);
    glEnd();

        //line
    glColor3f(0.0f, 0.0f, 0.0f); //var-line
    glBegin(GL_LINES);
    glVertex2f(95,330);
    glVertex2f(95,360);
    glEnd();



    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(170, 295);
    glVertex2f(240, 295);
    glVertex2f(240, 335);
    glVertex2f(170, 335);
    glEnd();

    //chimney 1

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(220, 350);
    glVertex2f(225, 350);
    glVertex2f(225, 385);
    glVertex2f(220, 375);
    glEnd();

    //chimney 2

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(230, 350);
    glVertex2f(235, 350);
    glVertex2f(235, 385);
    glVertex2f(230, 375);
    glEnd();

    //road to factory

     glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(130, 275);
    glVertex2f(200, 275);
    glVertex2f(220, 295);
    glVertex2f(170, 295);
    glEnd();

    //line
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(160,275);
    glVertex2f(190,295);
    glEnd();

}


void house2() {

    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(600, 275);
    glVertex2f(700, 275);
    glVertex2f(700, 400);
    glVertex2f(600, 400);
    glEnd();

    glColor3f(0.0f, 0.0f, 1.0f); // Blue color for the window
    glBegin(GL_QUADS);
    glVertex2f(605, 280);
    glVertex2f(695, 280);
    glVertex2f(695, 395);
    glVertex2f(605, 395);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,360);
    glVertex2f(695,360);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,380);
    glVertex2f(695,380);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,340);
    glVertex2f(695,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,320);
    glVertex2f(695,320);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,300);
    glVertex2f(695,300);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(690,395);
    glVertex2f(690,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(670,395);
    glVertex2f(670,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(650,395);
    glVertex2f(650,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(630,395);
    glVertex2f(630,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(610,395);
    glVertex2f(610,280);
    glEnd();

    glColor3f(0.8f, 0.8f, 0.8f); // Back wall
    glBegin(GL_QUADS);
    glVertex2f(600, 275);
    glVertex2f(700, 275);
    glVertex2f(700, 315);
    glVertex2f(600, 315);
    glEnd();

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(640, 275);
    glVertex2f(660, 275);
    glVertex2f(660, 310);
    glVertex2f(640, 310);
    glEnd();

}
void house2_n() {

    glColor3f(0.28f, 0.28f, 0.28f);
    glBegin(GL_QUADS);
    glVertex2f(600, 275);
    glVertex2f(700, 275);
    glVertex2f(700, 400);
    glVertex2f(600, 400);
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f); // yellow color for the window
    glBegin(GL_QUADS);
    glVertex2f(605, 280);
    glVertex2f(695, 280);
    glVertex2f(695, 395);
    glVertex2f(605, 395);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,360);
    glVertex2f(695,360);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,380);
    glVertex2f(695,380);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,340);
    glVertex2f(695,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,320);
    glVertex2f(695,320);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(605,300);
    glVertex2f(695,300);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(690,395);
    glVertex2f(690,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(670,395);
    glVertex2f(670,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(650,395);
    glVertex2f(650,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(630,395);
    glVertex2f(630,280);
    glEnd();

     glColor3f(1.0f, 1.0f, 1.0f); //var_line
    glBegin(GL_LINES);
    glVertex2f(610,395);
    glVertex2f(610,280);
    glEnd();

    glColor3f(0.28f, 0.28f, 0.28f); // Back wall
    glBegin(GL_QUADS);
    glVertex2f(600, 275);
    glVertex2f(700, 275);
    glVertex2f(700, 315);
    glVertex2f(600, 315);
    glEnd();

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(640, 275);
    glVertex2f(660, 275);
    glVertex2f(660, 310);
    glVertex2f(640, 310);
    glEnd();

}



void tree1() {

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
    glVertex2f(455, 275);
    glVertex2f(465, 275);
    glVertex2f(465, 350);
    glVertex2f(455, 350);
    glEnd();


    glColor3f(0.0f, 0.5f, 0.0f);
    circle(25, 25, 460, 370);
    circle(20, 20, 435, 370);
    circle(20, 20, 485, 370);
    circle(20, 20, 460, 380);


    circle(18, 18, 430, 360);
    circle(18, 18, 490, 360);
    circle(18, 18, 450, 350);
    circle(18, 18, 470, 350);
}
void tree1_n() {

    glColor3f(0.34f, 0.18f, 0.00f);
    glBegin(GL_QUADS);
    glVertex2f(455, 275);
    glVertex2f(465, 275);
    glVertex2f(465, 350);
    glVertex2f(455, 350);
    glEnd();


    glColor3f(0.07f, 0.39f, 0.15f);
    circle(25, 25, 460, 370);
    circle(20, 20, 435, 370);
    circle(20, 20, 485, 370);
    circle(20, 20, 460, 380);


    circle(18, 18, 430, 360);
    circle(18, 18, 490, 360);
    circle(18, 18, 450, 350);
    circle(18, 18, 470, 350);
}

void tree2() {

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
    glVertex2f(550, 275);
    glVertex2f(560, 275);
    glVertex2f(560, 350);
    glVertex2f(550, 350);
    glEnd();


    glColor3f(0.0f, 0.5f, 0.0f);
    circle(20, 20, 555, 355);
    circle(18, 18, 530, 360);
    circle(18, 18, 580, 360);
    circle(15, 15, 555, 370);
    circle(15, 15, 545, 375);
    circle(15, 15, 565, 375);
}
void tree2_n() {

    glColor3f(0.34f, 0.18f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(550, 275);
    glVertex2f(560, 275);
    glVertex2f(560, 350);
    glVertex2f(550, 350);
    glEnd();


    glColor3f(0.07f, 0.39f, 0.15f);
    circle(20, 20, 555, 355);
    circle(18, 18, 530, 360);
    circle(18, 18, 580, 360);
    circle(15, 15, 555, 370);
    circle(15, 15, 545, 375);
    circle(15, 15, 565, 375);
}
void tree3_n() {

    glColor3f(0.34f, 0.18f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(750, 275);
    glVertex2f(760, 275);
    glVertex2f(760, 350);
    glVertex2f(750, 350);
    glEnd();

    glColor3f(0.07f, 0.39f, 0.15f);
    circle(15, 15, 755, 360);
    circle(20, 20, 735, 355);
    circle(20, 20, 775, 355);
    circle(20,20, 735, 375);
    circle(20, 20, 775, 375);
    circle(15, 15, 755, 385);

}
void tree3() {

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
    glVertex2f(750, 275);
    glVertex2f(760, 275);
    glVertex2f(760, 350);
    glVertex2f(750, 350);
    glEnd();

    glColor3f(0.0f, 0.5f, 0.0f);
    circle(15, 15, 755, 360);
    circle(20, 20, 735, 355);
    circle(20, 20, 775, 355);
    circle(20,20, 735, 375);
    circle(20, 20, 775, 375);
    circle(15, 15, 755, 385);

}
void tree4() {

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
    glVertex2f(800, 275);
    glVertex2f(810, 275);
    glVertex2f(810, 350);
    glVertex2f(800, 350);
    glEnd();

    glColor3f(0.0f, 0.5f, 0.0f);
    circle(25, 25, 805, 370);
    circle(20, 20, 780, 370);
    circle(20, 20, 830, 370);
    circle(20, 20, 805, 380);
    circle(18, 18, 775, 360);
    circle(18, 18, 835, 360);
    circle(18, 18, 795, 350);
    circle(18, 18, 815, 350);
}
void tree4_n() {

    glColor3f(0.34f, 0.18f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(800, 275);
    glVertex2f(810, 275);
    glVertex2f(810, 350);
    glVertex2f(800, 350);
    glEnd();

    glColor3f(0.07f, 0.39f, 0.15f);
    circle(25, 25, 805, 370);
    circle(20, 20, 780, 370);
    circle(20, 20, 830, 370);
    circle(20, 20, 805, 380);
    circle(18, 18, 775, 360);
    circle(18, 18, 835, 360);
    circle(18, 18, 795, 350);
    circle(18, 18, 815, 350);
}

void shop(){

    glColor3f(0.82f, 0.70f, 0.55f);
    glBegin(GL_QUADS);
    glVertex2f(830,275);
    glVertex2f(980,275);
    glVertex2f(980,350);
    glVertex2f(830,350);
    glEnd();

    //door

    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(840,275);
    glVertex2f(865,275);
    glVertex2f(865,320);
    glVertex2f(840,320);
    glEnd();

    //window

    glColor3f(0.0f,1.0f,1.0f);
    glBegin(GL_QUADS);
    glVertex2f(870,285);
    glVertex2f(975,285);
    glVertex2f(975,340);
    glVertex2f(870,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(870,310);
    glVertex2f(975,310);
    glEnd();

    glColor3f(0.5f, 0.5f, 0.5f); //v_line door handle
    glBegin(GL_LINES);
    glVertex2f(860,290);
    glVertex2f(860,300);
    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f); //v_line
    glBegin(GL_LINES);
    glVertex2f(919,285);
    glVertex2f(919,340);
    glEnd();

    //banner
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(820,330);
    glVertex2f(990,330);
    glVertex2f(980,350);
    glVertex2f(830,350);
    glEnd();



}

void shop_n(){

    glColor3f(0.40f, 0.26f, 0.13f);
    glBegin(GL_QUADS);
    glVertex2f(830,275);
    glVertex2f(980,275);
    glVertex2f(980,350);
    glVertex2f(830,350);
    glEnd();

    //door

    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(840,275);
    glVertex2f(865,275);
    glVertex2f(865,320);
    glVertex2f(840,320);
    glEnd();

    //window

    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(870,285);
    glVertex2f(975,285);
    glVertex2f(975,340);
    glVertex2f(870,340);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f); //h_line
    glBegin(GL_LINES);
    glVertex2f(870,310);
    glVertex2f(975,310);
    glEnd();

    glColor3f(0.5f, 0.5f, 0.5f); //v_line door handle
    glBegin(GL_LINES);
    glVertex2f(860,290);
    glVertex2f(860,300);
    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f); //v_line
    glBegin(GL_LINES);
    glVertex2f(919,285);
    glVertex2f(919,340);
    glEnd();

    //banner
    glColor3f(0.46f, 0.12f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(820,330);
    glVertex2f(990,330);
    glVertex2f(980,350);
    glVertex2f(830,350);
    glEnd();



}



void Day()
{
    glClear(GL_COLOR_BUFFER_BIT);

    sky();

    sun();

    for (int i = 0; i < 8; i++) {
        cloud(cloudPositions[i], 450.0f-(i*5) );
    }

    road1();
    river();
    boat();
    road2();
    bus();
    ground();
    factory();
    smoke();
    house1();
    house2();
    tree1();
    tree2();
    tree3();
    shop();
    tree4();
    car();

    glutSwapBuffers();
}

void Night ()
{
    glClear(GL_COLOR_BUFFER_BIT);
    sky_n();

    moon();
    road1();
    river_n();
    boat_n();
    road2();
    bus_n();
    ground_n();
    factory_n();
    house1_n();
    house2_n();
    tree1_n();
    tree2_n();
    tree3_n();
    shop_n();
    tree4_n();
     car_n();
      airplane();


     glutSwapBuffers();
}


void update(int value) {
    //clouds
    if (cm) {
        for (int i = 0; i < 8; i++) {
            cloudPositions[i] += 1.0f; // Increment the position
            if (cloudPositions[i] > 1100) {
                cloudPositions[i] = -50.0f;
            }
        }
    }
    //boat
     if (vm) {
        boatPosition += boatSpeed;
        if (boatPosition > 1000) {
            boatPosition = -600;
        }
    }
    //car
    if (vm) {
        carPosition -= carSpeed; // Move the car to the left

        if (carPosition < -200) {
            carPosition = 1000;
        }
    }

    ///palne
     if (vm) {
        airplaneX -= planeSpeed; // Move the car to the left

        if (airplaneX < -200) {
            airplaneX = 1000;
        }
    }
    ///bus
        if (vm) {
        busPosition += busSpeed;

        if (busPosition>1000) {
            busPosition = -420;
        }
    }

    smokeY1 += 2.0f;

    // Reset
    if (smokeY1 > 550) smokeY1 = 385;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cm = true; // Start moving the clouds
    }
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cm = false; // Stop moving the clouds
    }

}
void keyboard(unsigned char key, int x, int y) {


    switch (key) {
	    case  'd':
	        glutDisplayFunc(Day);
	        PlaySound(NULL, 0, 0);
	        glutKeyboardFunc(keyboard);
	        glutPostRedisplay();
            break;
        case 'D':
            glutDisplayFunc(Day);
            PlaySound(NULL, 0, 0);
	        glutKeyboardFunc(keyboard);
	        glutPostRedisplay();
            break;
         case 'n':
            glutDisplayFunc(Night);
            PlaySound(TEXT("night.wav"), NULL, SND_FILENAME | SND_ASYNC);
	        glutKeyboardFunc(keyboard);
	        glutPostRedisplay();
            break;
        case  'N':
	        glutDisplayFunc(Night);
            PlaySound(TEXT("night.wav"), NULL, SND_FILENAME | SND_ASYNC);
	        glutKeyboardFunc(keyboard);
	        glutPostRedisplay();
            break;
    }


}
void keyboard2 (int key, int x, int y)
{
    ////boat
    if (key == GLUT_KEY_UP) {
        vm = true;
        boatSpeed += 0.2f; // Increase speed
        if (boatSpeed > 5.0f) {
            boatSpeed = 5.0f; // Limit the maximum speed
        }
    } else if (key == GLUT_KEY_DOWN) {
        boatSpeed -= 0.2f; // Decrease speed
        if (boatSpeed <= 0.0f) {
            vm = false;
            boatSpeed = 0.0f;
        }
    }

    ////car

     if (key == GLUT_KEY_UP) {
        vm = true;
        carSpeed += 0.2f; // Increase speed
        if (carSpeed > 5.0f) {
            carSpeed = 5.0f; // Limit the maximum speed
        }
    } else if (key == GLUT_KEY_DOWN) {
        carSpeed -= 0.2f; // Decrease speed
        if (carSpeed <= 0.0f) {
            vm = false;
            carSpeed = 0.0f;
        }
    }

     ////plane

     if (key == GLUT_KEY_UP) {
        vm = true;
        planeSpeed += 0.2f; // Increase speed
        if (planeSpeed > 5.0f) {
            planeSpeed = 5.0f; // Limit the maximum speed
        }
    } else if (key == GLUT_KEY_DOWN) {
        planeSpeed -= 0.2f; // Decrease speed
        if (planeSpeed <= 0.0f) {
            vm = false;
            planeSpeed = 0.0f;
        }
    }

    ////bus

     if (key == GLUT_KEY_UP) {
        busSpeed += 0.2f;
    } else if (key == GLUT_KEY_DOWN) {
        busSpeed -= 0.2f;
        if (busSpeed < 0.0f) {
            busSpeed = 0.0f;
        }
    }

}
int main(int argc, char **argv) {

    cout<<"press n/N for night and night music"<<endl;
    cout<<"press d/D for day and stop the night music"<<endl;
    cout<<"press up_key for vehicle move"<<endl;
    cout<<"press down_key for vehicle stop"<<endl;
    cout<<"right click on mouse will make the cloud move"<<endl;
    cout<<"left click on mouse will make the cloud stop"<<endl;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 500);
    glutCreateWindow("Roadside");
    glutDisplayFunc(Day);
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 1000, 0, 500);
    glutSpecialFunc(keyboard2);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
