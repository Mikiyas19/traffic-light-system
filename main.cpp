#include <GL/freeglut.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace std;

float PI = 3.14159265358979323846;
enum LightState { RED, YELLOW, GREEN, ALL_OFF };
enum LightType { VERTICAL, HORIZONTAL };

struct TrafficLight {
    float x, y;
    LightType type;
    LightState state;
    float redDuration, yellowDuration, greenDuration;
    float timer;
    bool pedestrianRequest;
    bool isEnabled;
};

vector<TrafficLight> lights;
int selectedLight = 0;
bool autoMode = true;
float globalTimer = 0.0f;
bool nightMode = false;
float timeScale = 1.0f;

struct Color { float r, g, b; };
Color RED_COLOR = {1.0f, 0.0f, 0.0f};
Color YELLOW_COLOR = {1.0f, 1.0f, 0.0f};
Color GREEN_COLOR = {0.0f, 1.0f, 0.0f};
Color DIM_RED = {0.4f, 0.0f, 0.0f};
Color DIM_YELLOW = {0.4f, 0.4f, 0.0f};
Color DIM_GREEN = {0.0f, 0.4f, 0.0f};
Color GRAY = {0.3f, 0.3f, 0.3f};
Color BOX_COLOR = {0.1f, 0.1f, 0.1f};
Color ROAD_COLOR = {0.2f, 0.2f, 0.2f};
Color WHITE = {1.0f, 1.0f, 1.0f};

void drawCircle(float cx, float cy, float radius, Color color) {
    glColor3f(color.r, color.g, color.b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * PI * float(i) / 100.0f;
        glVertex2f(cx + radius * cos(angle), cy + radius * sin(angle));
    }
    glEnd();
}

void drawRectangle(float x, float y, float width, float height, Color color) {
    glColor3f(color.r, color.g, color.b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void drawTrafficLight(TrafficLight& light) {
    glColor3f(0.4f, 0.4f, 0.4f);
    glLineWidth(8.0f);
    glBegin(GL_LINES);
    if (light.type == VERTICAL) {
        glVertex2f(light.x, light.y - 100);
        glVertex2f(light.x, light.y + 10);
    } else {
        glVertex2f(light.x - 100, light.y);
        glVertex2f(light.x + 10, light.y);
    }
    glEnd();
    
    drawRectangle(light.x - 20, light.y - 20, 40, 120, BOX_COLOR);
    
    Color redColor, yellowColor, greenColor;
    
    if (light.state == RED || light.state == ALL_OFF) {
        if (nightMode) redColor = DIM_RED;
        else redColor = RED_COLOR;
    } else {
        redColor = GRAY;
    }
    
    if (light.state == YELLOW) {
        if (nightMode) yellowColor = DIM_YELLOW;
        else yellowColor = YELLOW_COLOR;
    } else {
        yellowColor = GRAY;
    }
    
    if (light.state == GREEN) {
        if (nightMode) greenColor = DIM_GREEN;
        else greenColor = GREEN_COLOR;
    } else {
        greenColor = GRAY;
    }
    
    if (&light == &lights[selectedLight]) {
        drawRectangle(light.x - 25, light.y - 25, 50, 130, YELLOW_COLOR);
    }
    
    if (light.type == VERTICAL) {
        drawCircle(light.x, light.y + 80, 15, redColor);
        drawCircle(light.x, light.y + 40, 15, yellowColor);
        drawCircle(light.x, light.y, 15, greenColor);
    } else {
        drawCircle(light.x - 80, light.y, 15, redColor);
        drawCircle(light.x - 40, light.y, 15, yellowColor);
        drawCircle(light.x, light.y, 15, greenColor);
    }
    
    if (light.pedestrianRequest) {
        glColor3f(1.0f, 0.5f, 0.0f);
        glPointSize(10.0f);
        glBegin(GL_POINTS);
        glVertex2f(light.x + 30, light.y + 50);
        glEnd();
    }
    
    if (!light.isEnabled) {
        glColor3f(1.0f, 0.0f, 0.0f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(light.x - 15, light.y - 15);
        glVertex2f(light.x + 15, light.y + 15);
        glVertex2f(light.x + 15, light.y - 15);
        glVertex2f(light.x - 15, light.y + 15);
        glEnd();
    }
}

void drawRoad() {
    drawRectangle(-400, -10, 800, 20, ROAD_COLOR);
    drawRectangle(-10, -300, 20, 600, ROAD_COLOR);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    
    for (int i = -350; i <= 350; i += 40) {
        glBegin(GL_LINES);
        glVertex2f(i, 0);
        glVertex2f(i + 20, 0);
        glEnd();
    }
    
    for (int i = -250; i <= 250; i += 40) {
        glBegin(GL_LINES);
        glVertex2f(0, i);
        glVertex2f(0, i + 20);
        glEnd();
    }
    
    for (int i = -50; i <= 50; i += 10) {
        drawRectangle(i - 2, -60, 4, 10, WHITE);
        drawRectangle(i - 2, 50, 4, 10, WHITE);
        drawRectangle(-60, i - 2, 10, 4, WHITE);
        drawRectangle(50, i - 2, 10, 4, WHITE);
    }
}

void drawInfoPanel() {
    Color panelColor;
    panelColor.r = 0.9f; panelColor.g = 0.9f; panelColor.b = 0.9f;
    drawRectangle(-400, -350, 800, 50, panelColor);
    
    glColor3f(0.0f, 0.0f, 0.0f);
    
    char stateStr[20];
    switch (lights[selectedLight].state) {
        case RED: strcpy(stateStr, "RED"); break;
        case YELLOW: strcpy(stateStr, "YELLOW"); break;
        case GREEN: strcpy(stateStr, "GREEN"); break;
        case ALL_OFF: strcpy(stateStr, "ALL OFF"); break;
    }
    
    char info[100];
    sprintf(info, "Light %d | %s | %s | Speed: %.1f | Night: %s", 
            selectedLight + 1, 
            stateStr, 
            autoMode ? "AUTO" : "MANUAL",
            timeScale,
            nightMode ? "ON" : "OFF");
    
    glRasterPos2f(-380, -330);
    for (int i = 0; info[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, info[i]);
    }
    
    glRasterPos2f(-380, -315);
    char controls[] = "R/Y/G-SPACE-N-+/-1-4-P-D-ARROWS-ESC";
    for (int i = 0; controls[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, controls[i]);
    }
}

void initializeLights() {
    lights.clear();
    
    TrafficLight light1;
    light1.x = -150.0f; light1.y = 150.0f; light1.type = VERTICAL; light1.state = RED;
    light1.redDuration = 5.0f; light1.yellowDuration = 2.0f; light1.greenDuration = 5.0f;
    light1.timer = 0.0f; light1.pedestrianRequest = false; light1.isEnabled = true;
    lights.push_back(light1);
    
    TrafficLight light2;
    light2.x = 150.0f; light2.y = 150.0f; light2.type = HORIZONTAL; light2.state = GREEN;
    light2.redDuration = 5.0f; light2.yellowDuration = 2.0f; light2.greenDuration = 5.0f;
    light2.timer = 2.0f; light2.pedestrianRequest = false; light2.isEnabled = true;
    lights.push_back(light2);
    
    TrafficLight light3;
    light3.x = -150.0f; light3.y = -150.0f; light3.type = HORIZONTAL; light3.state = RED;
    light3.redDuration = 5.0f; light3.yellowDuration = 2.0f; light3.greenDuration = 5.0f;
    light3.timer = 0.0f; light3.pedestrianRequest = false; light3.isEnabled = true;
    lights.push_back(light3);
    
    TrafficLight light4;
    light4.x = 150.0f; light4.y = -150.0f; light4.type = VERTICAL; light4.state = GREEN;
    light4.redDuration = 5.0f; light4.yellowDuration = 2.0f; light4.greenDuration = 5.0f;
    light4.timer = 2.0f; light4.pedestrianRequest = false; light4.isEnabled = true;
    lights.push_back(light4);
}

void updateLightState(TrafficLight& light, float deltaTime) {
    if (!light.isEnabled) return;
    light.timer += deltaTime;
    
    if (autoMode) {
        switch (light.state) {
            case RED:
                if (light.timer >= light.redDuration) {
                    light.state = GREEN;
                    light.timer = 0.0f;
                    light.pedestrianRequest = false;
                }
                break;
            case YELLOW:
                if (light.timer >= light.yellowDuration) {
                    light.state = RED;
                    light.timer = 0.0f;
                }
                break;
            case GREEN:
                if (light.timer >= light.greenDuration) {
                    if (light.pedestrianRequest && light.timer < light.greenDuration + 2.0f) return;
                    light.state = YELLOW;
                    light.timer = 0.0f;
                }
                break;
            case ALL_OFF:
                light.state = RED;
                light.timer = 0.0f;
                break;
        }
    }
}

void synchronizeLights() {
    if (autoMode && lights.size() >= 4) {
        if (lights[0].state == RED) {
            lights[1].state = GREEN;
            lights[3].state = GREEN;
        } else if (lights[0].state == GREEN) {
            lights[1].state = RED;
            lights[3].state = RED;
        }
        lights[2].state = lights[0].state;
        lights[2].timer = lights[0].timer;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    
    drawRoad();
    for (unsigned int i = 0; i < lights.size(); i++) {
        drawTrafficLight(lights[i]);
    }
    drawInfoPanel();
    
    glutSwapBuffers();
}

void update(int value) {
    float deltaTime = 0.05f * timeScale;
    globalTimer += deltaTime;
    
    for (unsigned int i = 0; i < lights.size(); i++) {
        updateLightState(lights[i], deltaTime);
    }
    
    if (autoMode) synchronizeLights();
    if (fmod(globalTimer, 30.0f) < 0.05f) nightMode = !nightMode;
    
    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    TrafficLight& current = lights[selectedLight];
    
    switch (key) {
        case 'r': case 'R': 
            if (!autoMode) current.state = RED; 
            current.timer = 0.0f; 
            break;
        case 'y': case 'Y': 
            if (!autoMode) current.state = YELLOW; 
            current.timer = 0.0f; 
            break;
        case 'g': case 'G': 
            if (!autoMode) current.state = GREEN; 
            current.timer = 0.0f; 
            break;
        case 'o': case 'O': 
            if (!autoMode) current.state = ALL_OFF; 
            break;
        case ' ': 
            autoMode = !autoMode; 
            if (!autoMode) {
                for (unsigned int i = 0; i < lights.size(); i++) {
                    lights[i].timer = 0.0f;
                }
            }
            break;
        case 'n': case 'N': 
            nightMode = !nightMode; 
            break;
        case '+': 
            if (timeScale + 0.2f < 3.0f) timeScale += 0.2f;
            else timeScale = 3.0f;
            break;
        case '-': 
            if (timeScale - 0.2f > 0.2f) timeScale -= 0.2f;
            else timeScale = 0.2f;
            break;
        case '1': 
            selectedLight = 0; 
            break;
        case '2': 
            selectedLight = 1; 
            break;
        case '3': 
            selectedLight = 2; 
            break;
        case '4': 
            selectedLight = 3; 
            break;
        case 'p': case 'P': 
            if (current.state == GREEN && current.isEnabled) 
                current.pedestrianRequest = true; 
            break;
        case 'd': case 'D': 
            current.isEnabled = !current.isEnabled; 
            current.state = current.isEnabled ? RED : ALL_OFF; 
            break;
        case 27: 
            exit(0); 
            break;
    }
    
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT: 
            selectedLight = (selectedLight - 1 + (int)lights.size()) % (int)lights.size(); 
            break;
        case GLUT_KEY_RIGHT: 
            selectedLight = (selectedLight + 1) % (int)lights.size(); 
            break;
        case GLUT_KEY_UP:
            if (!autoMode) {
                switch (lights[selectedLight].state) {
                    case RED: lights[selectedLight].redDuration += 0.5f; break;
                    case YELLOW: lights[selectedLight].yellowDuration += 0.5f; break;
                    case GREEN: lights[selectedLight].greenDuration += 0.5f; break;
                }
            }
            break;
        case GLUT_KEY_DOWN:
            if (!autoMode) {
                switch (lights[selectedLight].state) {
                    case RED: 
                        if (lights[selectedLight].redDuration - 0.5f > 1.0f) 
                            lights[selectedLight].redDuration -= 0.5f;
                        else 
                            lights[selectedLight].redDuration = 1.0f;
                        break;
                    case YELLOW: 
                        if (lights[selectedLight].yellowDuration - 0.5f > 0.5f) 
                            lights[selectedLight].yellowDuration -= 0.5f;
                        else 
                            lights[selectedLight].yellowDuration = 0.5f;
                        break;
                    case GREEN: 
                        if (lights[selectedLight].greenDuration - 0.5f > 1.0f) 
                            lights[selectedLight].greenDuration -= 0.5f;
                        else 
                            lights[selectedLight].greenDuration = 1.0f;
                        break;
                }
            }
            break;
    }
    glutPostRedisplay();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-400, 400, -400, 400);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    
    initializeLights();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Interactive Traffic Light System");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(50, update, 0);
    
    cout << "=== Interactive Traffic Light System ===" << endl;
    cout << "CONTROLS:" << endl;
    cout << "  R/Y/G   - Set light to Red/Yellow/Green (Manual Mode)" << endl;
    cout << "  SPACE   - Toggle Auto/Manual mode" << endl;
    cout << "  N       - Toggle Night Mode" << endl;
    cout << "  +/-     - Increase/Decrease time speed" << endl;
    cout << "  1-4     - Select traffic light (1-4)" << endl;
    cout << "  P       - Request pedestrian crossing" << endl;
    cout << "  D       - Toggle light On/Off" << endl;
    cout << "  ARROWS  - Navigate lights & adjust timings" << endl;
    cout << "  ESC     - Exit program" << endl;
    
    glutMainLoop();
    return 0;
}
