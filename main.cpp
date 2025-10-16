#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>

// Struct for planets
struct Planet {
    std::string name;
    float orbitRadius;
    float size;
    float orbitSpeed;
    float color[3];
    bool hasMoon;
    float moonOrbitRadius, moonSize, moonSpeed;
    float angle; // current orbit angle
};

// Solar system planets: scaled for visualization!
std::vector<Planet> planets = {
    {"Mercury", 7.0f, 0.35f, 1.60f, {0.55f, 0.52f, 0.48f}, false, 0, 0, 0, 0},
    {"Venus", 10.0f, 0.55f, 1.18f, {0.91f, 0.78f, 0.52f}, false, 0, 0, 0, 0},
    {"Earth", 13.0f, 0.60f, 1.00f, {0.20f, 0.50f, 0.90f}, true, 1.0f, 0.15f, 3.0f, 0},
    {"Mars", 16.0f, 0.45f, 0.80f, {0.80f, 0.35f, 0.15f}, false, 0, 0, 0, 0},
    {"Jupiter", 20.0f, 1.2f, 0.43f, {0.95f, 0.90f, 0.75f}, false, 0, 0, 0, 0},
    {"Saturn", 25.0f, 1.1f, 0.32f, {0.95f, 0.90f, 0.60f}, false, 0, 0, 0, 0},
    {"Uranus", 30.0f, 0.8f, 0.23f, {0.82f, 0.95f, 1.0f}, false, 0, 0, 0, 0},
    {"Neptune", 34.0f, 0.8f, 0.18f, {0.15f, 0.38f, 0.82f}, false, 0, 0, 0, 0}
};

float cam_angle = 0, cam_dist = 60, cam_y = 14;
bool animate = true;
int focusPlanet = -1; // -1: center, 0-7: planet index
float t = 0;

// Camera controls
void keyboard(unsigned char key, int, int) {
    if (key == 'p' || key == 'P') animate = !animate;
    if (key == 'r' || key == 'R') { focusPlanet = -1; cam_dist = 60; cam_angle = 0; cam_y = 14; }
    if (key >= '1' && key <= '8') focusPlanet = (key - '1');
}

void special(int key, int, int) {
    if (key == GLUT_KEY_LEFT) cam_angle -= 0.045f;
    if (key == GLUT_KEY_RIGHT) cam_angle += 0.045f;
    if (key == GLUT_KEY_UP) cam_y += 1.5f;
    if (key == GLUT_KEY_DOWN) cam_y -= 1.5f;
}

void drawSun() {
    GLfloat sun_emission[] = {1.0f, 0.85f + 0.15f*sin(t*0.7f), 0.25f + 0.40f*sin(t*0.4f), 1.0f};
    glPushMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, sun_emission);
    glutSolidSphere(2.6, 60, 50);
    GLfloat no_emission[] = {0, 0, 0, 1};
    glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
    glPopMatrix();

    // Glow effect (billboard transparent)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    for (int i = 1; i < 5; i++) {
        glColor4f(1.0f, 0.85f, 0.25f, 0.13f/i);
        glutSolidSphere(2.6 + 0.6*i, 30, 25);
    }
    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);
}

// Draw orbit trails
void drawOrbits() {
    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.3f, 0.38f);
    for (auto& p : planets) {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 180; i++) {
            float ang = 2*M_PI*i/180.0f;
            glVertex3f(p.orbitRadius*cos(ang), 0, p.orbitRadius*sin(ang));
        }
        glEnd();
    }
    glEnable(GL_LIGHTING);
}

// Draw planet, optionally with moon
void drawPlanet(const Planet& p) {
    float ang = p.angle;
    float px = p.orbitRadius*cos(ang);
    float pz = p.orbitRadius*sin(ang);

    glPushMatrix();
    glTranslatef(px, 0, pz);
    glColor3fv(p.color);
    GLfloat diffuse[] = { p.color[0], p.color[1], p.color[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glutSolidSphere(p.size, 35, 28);

    // Saturn rings
    if (p.name == "Saturn") {
        glDisable(GL_LIGHTING);
        glColor4f(0.85, 0.80, 0.55, 0.35);
        glPushMatrix();
        glRotatef(30, 1, 0, 0);
        glutSolidTorus(0.07, p.size*1.7, 24, 60);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    // Earth moon
    if (p.hasMoon) {
        glPushMatrix();
        float m_ang = t * p.moonSpeed;
        float mx = p.moonOrbitRadius*cos(m_ang);
        float mz = p.moonOrbitRadius*sin(m_ang);
        glTranslatef(mx, 0, mz);
        glColor3f(0.85f, 0.85f, 0.89f);
        glutSolidSphere(p.moonSize, 14, 12);
        glPopMatrix();
    }

    glPopMatrix();
}

// Draw all planets
void drawPlanets() {
    for (auto& p : planets) drawPlanet(p);
}

// Update planet positions
void updatePlanets() {
    if (!animate) return;
    t += 0.012f;
    for (auto& p : planets) p.angle = t * p.orbitSpeed;
}

// Info panel
void drawInfoPanel() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1, 0, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glColor3f(0.98f, 0.98f, 0.98f);
    std::string txt = "Solar System Explorer  |  Arrow keys: Rotate/Up/Down  |  [p] Pause  [r] Reset  [1-8] Focus planet";
    glRasterPos2f(0.02, 0.96);
    for (char c : txt) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

    if (focusPlanet >= 0 && focusPlanet < planets.size()) {
        std::string name = "Focusing: " + planets[focusPlanet].name;
        glRasterPos2f(0.02, 0.92);
        for (char c : name) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    glEnable(GL_LIGHTING);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// Scene rendering
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera positioning
    float cx, cy, cz, tx = 0, ty = 0, tz = 0;
    if (focusPlanet >= 0 && focusPlanet < planets.size()) {
        float ang = planets[focusPlanet].angle;
        tx = planets[focusPlanet].orbitRadius*cos(ang);
        tz = planets[focusPlanet].orbitRadius*sin(ang);
        ty = 0;
    }
    cx = tx + cam_dist * sin(cam_angle);
    cz = tz + cam_dist * cos(cam_angle);
    cy = cam_y;
    gluLookAt(cx, cy, cz, tx, ty, tz, 0, 1, 0);

    drawOrbits();
    drawSun();
    drawPlanets();
    drawInfoPanel();

    glutSwapBuffers();
}

// Timer for animation
void idle() {
    updatePlanets();
    glutPostRedisplay();
}

// Lighting setup
void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat light_pos[] = { 0, 0, 0, 1 };
    GLfloat diffuse[] = { 1, 1, 1, 1 };
    GLfloat ambient[] = { 0.18, 0.18, 0.19, 1 };
    GLfloat specular[] = { 1, 1, 0.7, 1 };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
}

// OpenGL setup
void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.04f, 0.05f, 0.07f, 1.0f);
    initLighting();
    srand((unsigned)time(0));
}

// Reshape
void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, w/(float)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1100, 850);
    glutCreateWindow("Solar System Explorer - Realistic OpenGL");

    init();
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutReshapeFunc(reshape);
    glutSpecialFunc(special);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
