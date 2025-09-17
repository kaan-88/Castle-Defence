/*********
CTIS164 - Template Source Program
----------
STUDENT : Rifat Kaan Oz
SECTION :
HOMEWORK: HW-2
----------
PROBLEMS: no problems
----------
ADDITIONAL FEATURES: if the target is too close to the castle, it kills the ufo by itself
					 while both defenders wait for castle to kill the ufo
					 if ufo is at the right side at the window, right defender shoots the ufo while other one is waiting
					 if ufo is at the left side at the window, left defender shoots the ufo while other one is waiting
					 there is a fire effect that makes castle look like it is flying and clouds move according to it
*********/

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define WINDOW_WIDTH  1000
#define WINDOW_HEIGHT 600

#define TIMER_PERIOD  12 // Period for the timer.
#define TIMER_ON        1 // 0:disable timer, 1:enable timer

#define D2R 0.0174532
#define TARGET_RADIUS 25

/* Global Variables for Template File */
bool up = false, down = false, right = false, left = false, spacebar = false;
int  winWidth, winHeight; // current Window width and height

//right defender
typedef struct {
	float x, y;
} point_tR;

typedef struct {
	point_tR pos;    // position of the object
	float   angle;  // view angle 
} player_tR;

typedef struct {
	point_tR pos;
	float angle;
	bool active;
} fire_tR;

typedef struct {
	int r, g, b;
} color_tR;

typedef struct {
	point_tR center;
	color_tR color;
	float radius;
} target_tR;

//left defender
typedef struct {
	float x, y;
} point_tL;

typedef struct {
	point_tL pos;    // position of the object
	float   angle;  // view angle 
} player_tL;

player_tL tL = { {-110,73},0 };


player_tR tR = { {110,73},0 };
fire_tR   fr = { { 0, 0 }, 0, false };
target_tR target;

typedef struct {
	float xM, yM;
} point_tM;
point_tM mouse;

int cw = 0;//circle wire's radius
float a;//distance between the center and ufoCenter
bool draw = false;//draw a increasing circle if ufo is too close
double ang;//angle for otomatically hitting the target														
double angB, //Right defender's barrel's angle
angRB, //Ufo's angle according to the right defender
angB2, //Left defender's barrel's angle
angLB; //Ufo's angle according to the left defender
double counter = 60.0; //60 seconds to end the game
double angnew1, angnew2; //modifications for right defender's angle to find the shortest way to the ufo
double castleFire = 0;
double cloudY1 = 0, cloudY2 = 0, cloudY3 = 0;
bool contD = false;
bool contA = false;
bool stat = false;
bool rightw = false;
bool leftw = false;
bool keyw = false;


//
// to draw circle, center at (x,y)
// radius r
//
void circle(int x, int y, int r)
{
#define PI 3.1415
	float angle;
	glBegin(GL_POLYGON);
	for (int i = 0; i < 100; i++)
	{
		angle = 2 * PI * i / 100;
		glVertex2f(x + r * cos(angle), y + r * sin(angle));
	}
	glEnd();
}

void circle_wire(int x, int y, int r)
{
#define PI 3.1415
	float angle;

	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 100; i++)
	{
		angle = 2 * PI * i / 100;
		glVertex2f(x + r * cos(angle), y + r * sin(angle));
	}
	glEnd();
}

void print(int x, int y, const char* string, void* font)
{
	int len, i;

	glRasterPos2f(x, y);
	len = (int)strlen(string);
	for (i = 0; i < len; i++)
	{
		glutBitmapCharacter(font, string[i]);
	}
}

// display text with variables.
// vprint(-winWidth / 2 + 10, winHeight / 2 - 20, GLUT_BITMAP_8_BY_13, "ERROR: %d", numClicks);
void vprint(int x, int y, void* font, const char* string, ...)
{
	va_list ap;
	va_start(ap, string);
	char str[1024];
	vsprintf_s(str, string, ap);
	va_end(ap);

	int len, i;
	glRasterPos2f(x, y);
	len = (int)strlen(str);
	for (i = 0; i < len; i++)
	{
		glutBitmapCharacter(font, str[i]);
	}
}

// vprint2(-50, 0, 0.35, "00:%02d", timeCounter);
void vprint2(int x, int y, float size, const char* string, ...) {
	va_list ap;
	va_start(ap, string);
	char str[1024];
	vsprintf_s(str, string, ap);
	va_end(ap);
	glPushMatrix();
	glTranslatef(x, y, 0);
	glScalef(size, size, 1);

	int len, i;
	len = (int)strlen(str);
	for (i = 0; i < len; i++)
	{
		glutStrokeCharacter(GLUT_STROKE_ROMAN, str[i]);
	}
	glPopMatrix();
}

void drawCastle() {
	//Ana dikdörtgenler
	//siyah sýnýrlarý
	glColor3f(0, 0, 0);
	glRectf(-150, 30, 150, 0);
	glRectf(-120, 0, 120, -60);
	//kahverengi içi
	glColor3ub(204, 102, 0);
	glRectf(-149, 29, 149, 1);
	glRectf(-119, -1, 119, -59);
	//beyaz tuðla deseni
	for (int j = -120; j <= 120; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, 29);
		glVertex2f(j, 16);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, 29);
		glVertex2f(j + 1, 16);
		glEnd();
	}

	for (int j = -135; j <= 135; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, 15);
		glVertex2f(j, 1);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, 15);
		glVertex2f(j + 1, 1);
		glEnd();
	}
	for (int j = -90; j <= 90; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, -1);
		glVertex2f(j, -15);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, -1);
		glVertex2f(j + 1, -15);
		glEnd();
	}
	for (int j = -105; j <= 105; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, -15);
		glVertex2f(j, -30);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, -15);
		glVertex2f(j + 1, -30);
		glEnd();
	}
	for (int j = -90; j <= 90; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, -30);
		glVertex2f(j, -45);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, -30);
		glVertex2f(j + 1, -45);
		glEnd();
	}
	for (int j = -105; j <= 105; j += 30) {
		glColor3f(1, 1, 1);
		glBegin(GL_LINES);
		glVertex2f(j, -45);
		glVertex2f(j, -59);
		glEnd();
		glBegin(GL_LINES);
		glVertex2f(j + 1, -45);
		glVertex2f(j + 1, -59);
		glEnd();
	}

	glColor3f(1, 1, 1);
	glBegin(GL_LINES);
	glVertex2f(-149, 15);
	glVertex2f(149, 15);
	glVertex2f(-119, -15);
	glVertex2f(119, -15);
	glVertex2f(-119, -30);
	glVertex2f(119, -30);
	glVertex2f(-119, -45);
	glVertex2f(119, -45);
	glEnd();

	//bayrak
	glColor3f(0, 0, 0);
	glBegin(GL_LINES);
	glVertex2f(-15, 30);
	glVertex2f(-15, 150);
	glVertex2f(-16, 30);
	glVertex2f(-16, 150);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(153, 0, 0);
	glVertex2f(-14, 150);
	glColor3ub(255, 255, 255);
	glVertex2f(-14, 100);
	glColor3ub(102, 0, 102);
	glVertex2f(15, 125);
	glEnd();

	//kale motorlarý
	//ateþ için arka plana sarý ton
	glColor3ub(230, 230, 0);
	circle(-76, -86, 12);
	glColor3ub(230, 230, 0);
	circle(74, -86, 12);
	//sol iki dikdörtgen
	glColor3ub(160, 160, 160);
	glRectf(-105, -60, -45, -80);
	glColor3ub(0, 0, 102);
	glRectf(-90, -80, -60, -85);

	//sol ateþ
	glColor3f(1, 0, 0);
	glBegin(GL_LINE_STRIP);
	glVertex2f(-87, -85);
	glVertex2f(-90, -95 + castleFire);
	glVertex2f(-82, -92);
	glVertex2f(-77, -115 + castleFire);
	glVertex2f(-67, -92);
	glVertex2f(-60, -98 + castleFire);
	glVertex2f(-64, -85);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(-87, -85);
	glColor3ub(255, 0, 0);
	glVertex2f(-90, -95 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(-82, -92);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(-82, -92);
	glColor3ub(255, 0, 0);
	glVertex2f(-77, -115 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(-67, -92);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(-67, -92);
	glColor3ub(255, 0, 0);
	glVertex2f(-60, -98 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(-64, -85);
	glEnd();

	//sað iki dikdörtgen
	glColor3ub(160, 160, 160);
	glRectf(45, -60, 105, -80);
	glColor3ub(0, 0, 102);
	glRectf(60, -80, 90, -85);

	//sað ateþ
	glColor3f(1, 0, 0);
	glBegin(GL_LINE_STRIP);
	glVertex2f(63, -85);
	glVertex2f(60, -95 + castleFire);
	glVertex2f(68, -92);
	glVertex2f(73, -115 + castleFire);
	glVertex2f(83, -92);
	glVertex2f(90, -98 + castleFire);
	glVertex2f(86, -85);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(63, -85);
	glColor3ub(255, 0, 0);
	glVertex2f(60, -95 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(68, -92);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(68, -92);
	glColor3ub(255, 0, 0);
	glVertex2f(73, -115 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(83, -92);
	glEnd();

	glBegin(GL_TRIANGLES);
	glColor3ub(255, 200, 51);
	glVertex2f(83, -92);
	glColor3ub(255, 0, 0);
	glVertex2f(90, -98 + castleFire);
	glColor3ub(255, 200, 51);
	glVertex2f(86, -85);
	glEnd();
}

//bulutlar
void drawClouds() {
	//ilk bulut
	glColor3f(1, 1, 1);
	circle(-320, cloudY1 + 170, 30);
	circle(-299, cloudY1 + 159, 18);
	circle(-343, cloudY1 + 157, 22);
	circle(-319, cloudY1 + 149, 17);
	//ikinci bulut
	circle(380, cloudY2 + 86, 30);
	circle(401, cloudY2 + 75, 18);
	circle(357, cloudY2 + 73, 22);
	circle(381, cloudY2 + 65, 17);
	//üçüncü bulut
	circle(-190, cloudY3 + -150, 30);
	circle(-169, cloudY3 + -161, 18);
	circle(-213, cloudY3 + -163, 22);
	circle(-189, cloudY3 + -171, 17);
}

//UFO
void drawUFO(target_tR t) {
	//gemi dairesi
	glColor3ub(160, 160, 160);
	glBegin(GL_POLYGON);
	glVertex2f(t.center.x, t.center.y);
	for (float angle = 180; angle < 360; angle += 10) {
		glVertex2f((t.radius + 15) * cos(angle * D2R) + t.center.x, t.radius * sin(angle * D2R) + t.center.y);
	}
	glVertex2f((t.radius + 15) * cos(0 * D2R) + t.center.x, t.radius * sin(0 * D2R) + t.center.y);
	glEnd();
	//ufo içi
	glColor3ub(96, 96, 96);
	glRectf(t.center.x - 40, t.center.y, t.center.x + 40, t.center.y + 5);
	circle(t.center.x - 40, t.center.y + 2.5, t.radius - 22.5);
	circle(t.center.x + 40, t.center.y + 2.5, t.radius - 22.5);
	//ufo camý
	glBegin(GL_LINE_LOOP);
	glVertex2f(t.center.x, t.center.y);
	for (float angle = 0; angle < 180; angle += 10) {
		glVertex2f((t.radius + 5) * cos(angle * D2R) + t.center.x, (t.radius + 8) * sin(angle * D2R) + t.center.y);
	}
	glVertex2f((t.radius + 5) * cos(180 * D2R) + t.center.x, (t.radius + 8) * sin(180 * D2R) + t.center.y);
	glEnd();
	glColor3f(0, 1, 0);
	glBegin(GL_POLYGON);
	glVertex2f(t.center.x, t.center.y);
	for (float angle = 0; angle < 180; angle += 10) {
		glVertex2f((t.radius + 4) * cos(angle * D2R) + t.center.x, (t.radius + 7) * sin(angle * D2R) + t.center.y);
	}
	glVertex2f((t.radius + 4) * cos(180 * D2R) + t.center.x, (t.radius + 7) * sin(180 * D2R) + t.center.y);
	glEnd();
	//ufo alttaki küçük camlar
	glColor3ub(t.color.r, t.color.b, t.color.g);
	circle(t.center.x - 25, t.center.y - 9, t.radius - 21);
	circle(t.center.x - 15, t.center.y - 15.5, t.radius - 21);
	circle(t.center.x - 1, t.center.y - 18, t.radius - 21);
	glColor3ub(t.color.r, t.color.b, t.color.g);
	circle(t.center.x + 12, t.center.y - 15, t.radius - 21);
	circle(t.center.x + 25, t.center.y - 11, t.radius - 21);
}

//for the right defender
void vertexR(point_tR P, point_tR Tr, double angle) {
	double xp = (P.x * cos(angle) - P.y * sin(angle)) + Tr.x;
	double yp = (P.x * sin(angle) + P.y * cos(angle)) + Tr.y;
	glVertex2d(xp, yp);
}
//for the left defender
void vertexL(point_tR P, point_tL Tr, double angle) {
	double xp = (P.x * cos(angle) - P.y * sin(angle)) + Tr.x;
	double yp = (P.x * sin(angle) + P.y * cos(angle)) + Tr.y;
	glVertex2d(xp, yp);
}

//Defenders
void drawDefenders(player_tR tR, player_tL tL) {
	double angle = tR.angle * D2R;
	double angleL = tL.angle * D2R;
	//left defender
	//head
	glColor3f(0, 0, 0);
	circle_wire(-105, 84, 12);
	circle_wire(-105, 84, 11);
	circle_wire(-105, 84, 13);
	//body
	glBegin(GL_LINES);
	glVertex2f(-105, 72);
	glVertex2f(-105, 24);
	glVertex2f(-104, 72);
	glVertex2f(-104, 24);
	glEnd();
	//gun
	glColor3ub(102, 102, 0);
	glBegin(GL_QUADS);
	vertexL({ 26, -5 }, tL.pos, angleL);
	vertexL({ -54, 9 }, tL.pos, angleL);
	vertexL({ -21, 12 }, tL.pos, angleL);
	vertexL({ 19, -13 }, tL.pos, angleL);
	glEnd();
	//barrel
	glColor3f(0, 0, 0);
	glLineWidth(3);
	glBegin(GL_LINES);
	vertexL({ -35, 11 }, tL.pos, angleL);
	vertexL({ -52, 19 }, tL.pos, angleL);
	glEnd();
	glLineWidth(1);
	//arms
	glLineWidth(2);
	glBegin(GL_LINE_STRIP);
	glVertex2f(-105, 68);
	vertexL({ -10, -17 }, tL.pos, angleL);
	vertexL({ -30, 1 }, tL.pos, angleL);
	glEnd();
	glBegin(GL_LINE_STRIP);
	glVertex2f(-105, 68);
	vertexL({ 2, -20 }, tL.pos, angleL);
	vertexL({ -11, -4 }, tL.pos, angleL);
	glEnd();
	glLineWidth(1);
	//right defender
	//head
	glColor3f(0, 0, 0);
	circle_wire(-105 + 210, 84, 12);
	circle_wire(-105 + 210, 84, 11);
	circle_wire(-105 + 210, 84, 13);
	//body
	glBegin(GL_LINES);
	glVertex2f(-105 + 210, 72);
	glVertex2f(-105 + 210, 24);
	glVertex2f(-104 + 210, 72);
	glVertex2f(-104 + 210, 24);
	glEnd();
	//gun
	glColor3ub(153, 0, 76);
	glBegin(GL_QUADS);
	vertexR({ -26, -5 }, tR.pos, angle);
	vertexR({ 54, 9 }, tR.pos, angle);
	vertexR({ 21, 12 }, tR.pos, angle);
	vertexR({ -19, -13 }, tR.pos, angle);
	glEnd();
	//barrel
	glColor3ub(0, 0, 102);
	glLineWidth(3);
	glBegin(GL_LINES);
	vertexR({ 35, 11 }, tR.pos, angle);
	vertexR({ 52, 19 }, tR.pos, angle);
	glEnd();
	//arms
	glLineWidth(2);
	glBegin(GL_LINE_STRIP);
	glVertex2f(105, 68);
	vertexR({ 10, -17 }, tR.pos, angle);
	vertexR({ 30, 1 }, tR.pos, angle);
	glEnd();
	glBegin(GL_LINE_STRIP);
	glVertex2f(105, 68);
	vertexR({ -2, -20 }, tR.pos, angle);
	vertexR({ 11, -4 }, tR.pos, angle);
	glEnd();
	glLineWidth(1);
}
void testDistance(target_tR t) {
	a = sqrt(pow(t.center.x, 2) + pow(t.center.y, 2));
	if (a < 175) {
		glColor3f(1, 1, 1);
		circle_wire(0, 0, cw);
	}
}

//For the mouse
bool testCollision(point_tM m, target_tR t) {
	float dx = t.center.x - m.xM;
	float dy = t.center.y - m.yM;
	float d = sqrt(dx * dx + dy * dy);
	return d <= t.radius;
}

void drawFire(fire_tR f) {
	if (f.active) {
		glColor3f(1, 0, 0);
		circle(f.pos.x, f.pos.y, 8);
	}
}

bool testCollision2(fire_tR fr, target_tR t) {
	float dx = t.center.x - fr.pos.x;
	float dy = t.center.y - fr.pos.y;
	float d = sqrt(dx * dx + dy * dy);
	return d <= t.radius;
}

void turnPlayerR(player_tR* tp, float inc) {
	tp->angle += inc;
	if (tp->angle > 360) tp->angle -= 360;
	if (tp->angle < 0) tp->angle += 360;
}

void turnPlayerL(player_tL* tp, float inc) {
	tp->angle += inc;
	if (tp->angle > 360) tp->angle -= 360;
	if (tp->angle < 0) tp->angle += 360;
}

void findAngle(target_tR t) {
	ang = atan2(t.center.x - 0, t.center.y - 0) / D2R + 270;
	ang = 360 - ang;

	if (ang < 0) {
		ang += 360;
	}

	angnew1 = tR.angle + 25.2 + 180;
	if (angnew1 > 360) {
		angnew1 -= 360;
	}

	angnew2 = atan2(target.center.x - 110, target.center.y - 73) / D2R + 180 - 90;
	angnew2 = 360 - angnew2;
	if (angnew2 < 0) {
		angnew2 += 360;
	}
	if (angnew2 > 360) {
		angnew2 -= 360;
	}
}

void findAngle2(target_tR t, player_tR p, player_tL pL) {
	//angB,angRB
	angB = p.angle + 25.2;
	if (angB > 360) {
		angB -= 360;
	}

	angRB = atan2(t.center.x - p.pos.x, t.center.y - p.pos.y) / D2R + 270;
	angRB = 360 - angRB;
	if (angRB < 0) {
		angRB += 360;
	}
	//angB2,angLB
	angB2 = pL.angle + 154.8;
	if (angB2 > 360) {
		angB2 -= 360;
	}
	angLB = atan2(t.center.x - pL.pos.x, t.center.y - pL.pos.y) / D2R + 270;
	angLB = 360 - angLB;
	if (angLB < 0) {
		angLB += 360;
	}
}
void drawCircleW() {
	if (draw == true) {
		glColor3f(1, 0, 0);
		circle_wire(0, 0, 150);
	}
}
void drawLabels() {
	glColor3ub(0, 102, 102);
	glRectf(-500, 300, -308, 250);
	glColor3f(1, 1, 1);
	vprint(-492, 285, GLUT_BITMAP_8_BY_13, "Rifat Kaan Oz 21903166");
	vprint(-492, 260, GLUT_BITMAP_8_BY_13, "    CTIS 164 HW-2");
	glColor3ub(160, 160, 160);
	glRectf(-95, 30, -67, 47);
	glColor3f(1, 1, 1);
	vprint(-94, 34, GLUT_BITMAP_8_BY_13, "%.f", angB2);
	glColor3ub(160, 160, 160);
	glRectf(95, 30, 67, 47);
	glColor3f(1, 1, 1);
	vprint(68, 34, GLUT_BITMAP_8_BY_13, "%.f", angB);
	glColor3ub(0, 102, 102);
	glRectf(-500, -300, -399, -269);
	glColor3f(1, 1, 1);
	vprint(-492, -285, GLUT_BITMAP_8_BY_13, "Time: %.2f", counter);
}

void gameOver() {
	if (counter < 0) {
		glColor3ub(0, 102, 102);
		glRectf(-500, -300, -399, -269);
		glColor3f(1, 1, 1);
		vprint(-492, -285, GLUT_BITMAP_8_BY_13, "Time: 0.00");
		glColor3ub(224, 224, 224);
		glRectf(-399, -300, -313, -269);
		glColor3f(1, 0, 0);
		vprint(-391, -285, GLUT_BITMAP_8_BY_13, "GAME OVER");
	}
	if (counter < -2) {
		exit(0);
	}

}
//
// To display onto window using OpenGL commands
//
void display() {
	//
	// clear window to light blue
	//
	glClearColor(0.6, 1, 1, 0);
	glClear(GL_COLOR_BUFFER_BIT);

	//mouse coordinations to help designing
	//glColor3f(0, 0, 0);
	//vprint(400, 250, GLUT_BITMAP_8_BY_13, "%.0f %.0f", mouse.xM, mouse.yM);

	drawLabels();
	drawClouds();
	drawDefenders(tR, tL);
	drawCastle();
	drawUFO(target);
	drawFire(fr);
	testDistance(target);
	drawCircleW();
	findAngle(target);
	findAngle2(target, tR, tL);
	gameOver();

	glutSwapBuffers();
}

void resetTarget() {
	float xPos = rand() % 1000 + 0;
	float yPos = rand() % 600 + 0;
	target.center = { xPos - 500, yPos - 300 };
	target.color.r = rand() % 256;
	target.color.g = rand() % 256;
	target.color.b = rand() % 256;
	target.radius = TARGET_RADIUS;
	draw = false;
}

//
// key function for ASCII charachters like ESC, a,b,c..,A,B,..Z
//
void onKeyDown(unsigned char key, int x, int y)
{
	// exit when ESC is pressed.
	if (key == 27)
		exit(0);
	if (key == ' ')
		spacebar = true;
	if (key == 'a') {
		contA = true;
		stat = true;
	}
	if (key == 'd') {
		contD = true;
		stat = true;
	}
	if (key == 'w') {
		keyw = true;
	}

	// to refresh the window it calls display() function
	glutPostRedisplay();
}

void onKeyUp(unsigned char key, int x, int y)
{
	// exit when ESC is pressed.
	if (key == 27)
		exit(0);
	if (key == ' ')
		spacebar = false;
	if (key == 'a')
		contA = false;
	if (key == 'd')
		contD = false;
	if (key == 'w')
		keyw = false;

	// to refresh the window it calls display() function
	glutPostRedisplay();
}

//
// Special Key like GLUT_KEY_F1, F2, F3,...
// Arrow Keys, GLUT_KEY_UP, GLUT_KEY_DOWN, GLUT_KEY_RIGHT, GLUT_KEY_RIGHT
//
void onSpecialKeyDown(int key, int x, int y)
{
	// Write your codes here.
	switch (key) {
	case GLUT_KEY_UP: up = true; break;
	case GLUT_KEY_DOWN: down = true; break;
	case GLUT_KEY_LEFT: left = true; stat = false; break;
	case GLUT_KEY_RIGHT: right = true; stat = false; break;
	}

	// to refresh the window it calls display() function
	glutPostRedisplay();
}

//
// Special Key like GLUT_KEY_F1, F2, F3,...
// Arrow Keys, GLUT_KEY_UP, GLUT_KEY_DOWN, GLUT_KEY_RIGHT, GLUT_KEY_RIGHT
//
void onSpecialKeyUp(int key, int x, int y)
{
	// Write your codes here.
	switch (key) {
	case GLUT_KEY_UP: up = false; break;
	case GLUT_KEY_DOWN: down = false; break;
	case GLUT_KEY_LEFT: left = false; break;
	case GLUT_KEY_RIGHT: right = false; break;
	}

	// to refresh the window it calls display() function
	glutPostRedisplay();
}

//
// When a click occurs in the window,
// It provides which button
// buttons : GLUT_LEFT_BUTTON , GLUT_RIGHT_BUTTON
// states  : GLUT_UP , GLUT_DOWN
// x, y is the coordinate of the point that mouse clicked.
//
void onClick(int button, int stat, int x, int y)
{
	// Write your codes here.



	// to refresh the window it calls display() function
	glutPostRedisplay();
}

//
// This function is called when the window size changes.
// w : is the new width of the window in pixels.
// h : is the new height of the window in pixels.
//
void onResize(int w, int h)
{
	winWidth = w;
	winHeight = h;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-w / 2, w / 2, -h / 2, h / 2, -1, 1);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	display(); // refresh window.
}

void onMoveDown(int x, int y) {
	// Write your codes here.



	// to refresh the window it calls display() function
	glutPostRedisplay();
}

// GLUT to OpenGL coordinate conversion:
//   x2 = x1 - winWidth / 2
//   y2 = winHeight / 2 - y1
void onMove(int x, int y) {
	// Write your codes here.
	mouse.xM = x - winWidth / 2;
	mouse.yM = winHeight / 2 - y;


	// to refresh the window it calls display() function
	glutPostRedisplay();
}

#if TIMER_ON == 1
void onTimer(int v) {

	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
	// Write your codes here.

	//To test with mouse and spacebar
	if (testCollision(mouse, target)) {
		resetTarget();
	}

	if (right) {
		turnPlayerR(&tR, -1);
		//turnPlayerL(&tL, -2);
		rightw = true;
		leftw = false;
	}
	
	if (up) {
		if (leftw) {
			turnPlayerR(&tR, 1);
		}
		if (rightw) {
			turnPlayerR(&tR, -1);
		}
	}
	if (angB > 180 && angB < 240) {
		turnPlayerR(&tR, 1);
	}
	if (angB > 180 && angB < 240 && up) {
		turnPlayerR(&tR, 1);
	}
	if (angB > 150 && angB < 180 && up) {
		turnPlayerR(&tR, -1);
	}
	if (angB > 150 && angB < 180) {
		turnPlayerR(&tR, -1);
	}	
	if (left) {
		turnPlayerR(&tR, 1);
		//turnPlayerL(&tL, 2);
		leftw = true;
		rightw = false;
	}
	if (keyw) {
		if (leftw) {
			turnPlayerL(&tL, 1);
		}
		if (rightw) {
			turnPlayerL(&tL, -1);
		}
	}

	if (contD) {
		turnPlayerL(&tL, -1);
		rightw = true;
		leftw = false;
	}
	if (contA) {
		turnPlayerL(&tL, 1);
		leftw = true;
		rightw = false;
	}
	if (angB2 < 30) {
		turnPlayerL(&tL, 1);
	}
	if (angB2 < 30 && keyw) {
		turnPlayerL(&tL, 1);
	}
	if (angB2 > 300 && angB2 < 360 && keyw) {
		turnPlayerL(&tL, -1);
	}
	if (angB2 > 300 && angB2 < 360) {
		turnPlayerL(&tL, -1);
	}

	if (spacebar && fr.active == false && stat == false) {
		fr.pos = tR.pos;
		fr.angle = angB;
		fr.active = true;
	}

	if (spacebar && fr.active == false && stat == true) {
		fr.pos = { -110,73 };
		fr.angle = angB2;
		fr.active = true;
	}



	/*if (target.center.x > 0 && a > 150 && counter > 0) {
		if (angnew1 > angnew2 + 0.5) {
			turnPlayerR(&tR, -1);
		}
		if (angnew1 < angnew2 - 0.5) {
			turnPlayerR(&tR, 1);
		}
		if ((angB < angRB + 0.5) && (angB > angRB - 0.5) && fr.active == false && fabs(angnew1 - angnew2) < 1) {
			fr.pos = tR.pos;
			fr.angle = angB;
			fr.active = true;
		}
	}
	else if (target.center.x < 0 && a > 150 && counter > 0) {
		if (angB2 > angLB + 0.5) {
			turnPlayerL(&tL, -1);
		}
		if (angB2 < angLB - 0.5) {
			turnPlayerL(&tL, 1);
		}
		if ((angB2 < angLB + 0.5) && (angB2 > angLB - 0.5) && fr.active == false) {
			fr.pos = { -110,73 };
			fr.angle = angB2;
			fr.active = true;
		}
	}*/

	if (fr.active) {
		fr.pos.x += 10 * cos(fr.angle * D2R);
		fr.pos.y += 10 * sin(fr.angle * D2R);

		if (fr.pos.x > 500 || fr.pos.x < -500 || fr.pos.y>300 || fr.pos.y < -300) {
			fr.active = false;
		}
		if (testCollision2(fr, target)) {
			fr.active = false;
			resetTarget();
			draw = false;
		}
	}

	//if ufo is too close
	if (a < 150) {
		cw = cw + 1;
		if (cw % 5 == 0)
			draw = !(draw);
	}
	if (cw >= a) {
		resetTarget();
		cw = 0;
		draw = false;
	}

	

	if (spacebar && fr.active == false) {
		cw = cw + 1;
		if (cw % 5 == 0)
			draw = !(draw);
	}
	if (cw >= a) {
		resetTarget();
		cw = 0;
		draw = false;
	}

	//Timer
	//counter = counter - 1 / 62.5;

	//castleFire
	if (counter > 0) {
		castleFire -= 0.6;
	}
	if (castleFire < -10) {
		castleFire = 2.5;
	}

	//moving clouds
	if (counter > 0) {
		cloudY1 -= 0.8;
		cloudY2 -= 0.5;
		cloudY3 -= 0.2;
	}
	if (cloudY1 < -500)
		cloudY1 = 132;
	if (cloudY2 < -416)
		cloudY2 = 252;
	if (cloudY3 < -180)
		cloudY3 = 488;

	// to refresh the window it calls display() function
	glutPostRedisplay(); // display()

}
#endif

void Init() {

	// Smoothing shapes
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	srand(time(NULL));
	resetTarget();
}

void main(int argc, char* argv[]) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	//glutInitWindowPosition(100, 100);
	glutCreateWindow("HW-2: \"Castle Defence\" by Rýfat Kaan Öz");

	glutDisplayFunc(display);
	glutReshapeFunc(onResize);

	//
	// keyboard registration
	//
	glutKeyboardFunc(onKeyDown);
	glutSpecialFunc(onSpecialKeyDown);

	glutKeyboardUpFunc(onKeyUp);
	glutSpecialUpFunc(onSpecialKeyUp);

	//
	// mouse registration
	//
	glutMouseFunc(onClick);
	glutMotionFunc(onMoveDown);
	glutPassiveMotionFunc(onMove);

#if  TIMER_ON == 1
	// timer event
	glutTimerFunc(TIMER_PERIOD, onTimer, 0);
#endif

	Init();

	glutMainLoop();
}