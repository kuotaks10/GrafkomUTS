#include <GL/glut.h>
#include <cmath>
#include <string>
#define PI 3.1415926535

// ==========================
// Fungsi Membuat Lingkaran
// ==========================
void drawCircle(float cx, float cy, float radius, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= num_segments; i++) {
        float angle = i * 2.0f * PI / num_segments;
        glVertex2f(cx + radius * cos(angle), cy + radius * sin(angle));
    }
    glEnd();
}

// ==========================
// Matahari Sempurna
// ==========================
void drawPerfectSun(float cx, float cy, float innerRadius, float outerRadius) {
    int rays = 8;
    float angleStep = 2 * PI / rays;

    // Warna kuning sinar
    glColor3f(1.0f, 0.9f, 0.0f);
    for (int i = 0; i < rays; i++) {
        float angle = i * angleStep;
        float nextAngle = angle + angleStep / 2.0f;

        glBegin(GL_TRIANGLES);
        glVertex2f(cx, cy);
        glVertex2f(cx + outerRadius * cos(angle), cy + outerRadius * sin(angle));
        glVertex2f(cx + outerRadius * cos(nextAngle), cy + outerRadius * sin(nextAngle));
        glEnd();
    }

    // Lingkaran tengah oranye
    glColor3f(1.0f, 0.6f, 0.0f);
    drawCircle(cx, cy, innerRadius, 100);
}

// ==========================
// Awan Kartun (kiri langit)
// ==========================
void drawCloud(float x, float y, float scale) {
    glColor3f(1.0f, 1.0f, 1.0f);  // putih
    drawCircle(x, y, 30 * scale, 50);
    drawCircle(x + 25 * scale, y + 10 * scale, 35 * scale, 50);
    drawCircle(x + 55 * scale, y, 30 * scale, 50);
    drawCircle(x + 25 * scale, y - 10 * scale, 25 * scale, 50);
}

// ==========================
// Pohon sederhana di samping
// ==========================
void drawTree(float x, float y) {
    // Batang
    glColor3f(0.55f, 0.27f, 0.07f);
    glRectf(x - 5, y, x + 5, y + 30);

    // Daun hijau
    glColor3f(0.0f, 0.6f, 0.0f);
    drawCircle(x, y + 45, 20, 30);
    drawCircle(x - 15, y + 35, 15, 30);
    drawCircle(x + 15, y + 35, 15, 30);
}

// ==========================
// Gedung Graha UNESA
// ==========================
void drawRoof() {
    glColor3f(0.87f, 0.87f, 0.87f);
    glBegin(GL_POLYGON);
    glVertex2f(180, 500);
    for (int i = 0; i <= 180; ++i) {
        float angle = i * PI / 180.0f;
        glVertex2f(500 - 320 * cos(angle), 500 + 80 * sin(angle));
    }
    glVertex2f(820, 500);
    glEnd();

    glColor3f(0.92f, 0.92f, 0.92f);
    glBegin(GL_POLYGON);
    glVertex2f(380, 530);
    for (int i = 0; i <= 180; ++i) {
        float angle = i * PI / 180.0f;
        glVertex2f(500 - 120 * cos(angle), 530 + 40 * sin(angle));
    }
    glVertex2f(620, 530);
    glEnd();
}

void drawGrahaUnesaText() {
    glColor3f(0.0f, 0.0f, 0.0f);
    std::string text = "GRAHA UNESA (GRANESA)";
    int textWidth = 0;
    for (char c : text)
        textWidth += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);

    glRasterPos2f(500.0f - (textWidth / 2.0f), 505.0f);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawBuilding() {
    glColor3f(0.3f, 0.3f, 0.3f);
    glRectf(130, 150, 200, 500);
    glRectf(800, 150, 870, 500);

    glColor3f(0.4f, 0.4f, 0.4f);
    glRectf(200, 250, 800, 500);

    glColor3f(0.6f, 0.6f, 0.6f);
    glRectf(400, 150, 600, 520);

    glColor3f(0.1f, 0.1f, 0.15f);
    glRectf(450, 170, 550, 260);

    glColor3f(0.92f, 0.92f, 0.92f);
    glRectf(200, 150, 400, 250);
    glRectf(600, 150, 800, 250);

    glColor3f(0.0f, 0.6f, 1.0f);
    for (int i = 0; i < 3; i++) {
        float y = 270 + i * 75;
        glRectf(230, y, 370, y + 50);
        glRectf(630, y, 770, y + 50);
    }

    glColor3f(0.85f, 0.45f, 0.05f);
    float pilarX[] = { 270, 330, 690, 750 };
    for (float x : pilarX)
        glRectf(x, 150, x + 15, 250);

    glColor3f(0.8f, 0.8f, 0.8f);
    for (int i = 0; i < 6; i++)
        glRectf(380 - i * 8, 120 + i * 5, 620 + i * 8, 125 + i * 5);

    drawRoof();
    drawGrahaUnesaText();
}

// ==========================
// Tampilan Utama
// ==========================
void display() {
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Tanah
    glColor3f(0.4f, 0.6f, 0.3f);
    glRectf(0, 0, 1000, 150);
    glColor3f(0.7f, 0.6f, 0.4f);
    glRectf(0, 0, 1000, 120);

    // Matahari di kanan atas
    drawPerfectSun(870, 620, 50, 90);

    // Awan di kiri atas
    drawCloud(120, 600, 1.2f);
    drawCloud(250, 550, 0.9f);
    drawCloud(180, 500, 1.0f);

    // Gedung utama
    drawBuilding();

    // Pohon
    drawTree(80, 150);
    drawTree(930, 150);
    drawTree(60, 140);
    drawTree(950, 140);

    glutSwapBuffers();
}

// ==========================
// Pengaturan Kamera
// ==========================
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 700);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_MODELVIEW);
}

// ==========================
// Main Program
// ==========================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Graha UNESA - Tugas Grafkom - Raka Izza Sabilillah");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
