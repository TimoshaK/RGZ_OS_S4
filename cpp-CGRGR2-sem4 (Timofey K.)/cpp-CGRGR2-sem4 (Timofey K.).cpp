#include <windows.h>
#include <cmath>
#include <stdio.h>
#include <iostream>
#include <locale>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
GLuint texture;
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

//float eyeX = 0.0f, eyeY = -5.5f, eyeZ = -0.5f;
float eyeX = 0.0f, eyeY = 5.5f, eyeZ = 0.5f;

float lightX = 10.0f, lightY = -5.5f, lightZ = -0.5f;
float diff = 2.0f, amb = 0.8f;
float matR = 0.7f, matG = 0.2f, matB = 0.2f;
GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat shininess[] = { 50.0f };

int choice = 1;

bool mousePressed = false;
int lastX = 0, lastY = 0;
float objX = 0.0f, objY = 0.0f;

void drawCylinder()
{
    const float Rc = 1.0f;
    const float H = 2.0f;

    int hStep = 40;
    int phiStep = 40;

    glBindTexture(GL_TEXTURE_2D, texture);

    for (int i = 0; i < hStep; i++)
    {
        float h1 = (float)i / hStep;
        float h2 = (float)(i + 1) / hStep;

        float z1 = H * (h1 - 0.5f);
        float z2 = H * (h2 - 0.5f);

        float R1 = Rc * (1.0f - 0.3f * fabs(sin(4.0f * 3.1415926f * h1)));
        float R2 = Rc * (1.0f - 0.3f * fabs(sin(4.0f * 3.1415926f * h2)));

        float sign1 = (sin(4.0f * 3.1415926f * h1) >= 0) ? 1.0f : -1.0f;
        float dR1_dh = -0.3f * Rc * 4.0f * 3.1415926f * sign1 * cos(4.0f * 3.1415926f * h1);

        float sign2 = (sin(4.0f * 3.1415926f * h2) >= 0) ? 1.0f : -1.0f;
        float dR2_dh = -0.3f * Rc * 4.0f * 3.1415926f * sign2 * cos(4.0f * 3.1415926f * h2);

        for (int j = 0; j < phiStep; j++)
        {
            float phi1 = 2.0f * 3.1415926f * j / phiStep;
            float phi2 = 2.0f * 3.1415926f * (j + 1) / phiStep;

            float u1 = (float)j / phiStep;
            float u2 = (float)(j + 1) / phiStep;

            float nx1, ny1, nz1;
            float tx_theta1 = -R1 * sin(phi1);
            float ty_theta1 = R1 * cos(phi1);
            float tx_h1 = dR1_dh * cos(phi1);
            float ty_h1 = dR1_dh * sin(phi1);
            nx1 = ty_theta1 * H - 0 * ty_h1;
            ny1 = 0 * tx_h1 - tx_theta1 * H;
            nz1 = tx_theta1 * ty_h1 - ty_theta1 * tx_h1;
            float len1 = sqrt(nx1 * nx1 + ny1 * ny1 + nz1 * nz1);
            if (len1 > 0) { nx1 /= len1; ny1 /= len1; nz1 /= len1; }

            float nx2, ny2, nz2;
            float tx_theta2 = -R2 * sin(phi1);
            float ty_theta2 = R2 * cos(phi1);
            float tx_h2 = dR2_dh * cos(phi1);
            float ty_h2 = dR2_dh * sin(phi1);
            nx2 = ty_theta2 * H;
            ny2 = -tx_theta2 * H;
            nz2 = tx_theta2 * ty_h2 - ty_theta2 * tx_h2;
            float len2 = sqrt(nx2 * nx2 + ny2 * ny2 + nz2 * nz2);
            if (len2 > 0) { nx2 /= len2; ny2 /= len2; nz2 /= len2; }

            float nx3, ny3, nz3;
            float tx_theta3 = -R2 * sin(phi2);
            float ty_theta3 = R2 * cos(phi2);
            float tx_h3 = dR2_dh * cos(phi2);
            float ty_h3 = dR2_dh * sin(phi2);
            nx3 = ty_theta3 * H;
            ny3 = -tx_theta3 * H;
            nz3 = tx_theta3 * ty_h3 - ty_theta3 * tx_h3;
            float len3 = sqrt(nx3 * nx3 + ny3 * ny3 + nz3 * nz3);
            if (len3 > 0) { nx3 /= len3; ny3 /= len3; nz3 /= len3; }

            float nx4, ny4, nz4;
            float tx_theta4 = -R1 * sin(phi2);
            float ty_theta4 = R1 * cos(phi2);
            float tx_h4 = dR1_dh * cos(phi2);
            float ty_h4 = dR1_dh * sin(phi2);
            nx4 = ty_theta4 * H;
            ny4 = -tx_theta4 * H;
            nz4 = tx_theta4 * ty_h4 - ty_theta4 * tx_h4;
            float len4 = sqrt(nx4 * nx4 + ny4 * ny4 + nz4 * nz4);
            if (len4 > 0) { nx4 /= len4; ny4 /= len4; nz4 /= len4; }

            glBegin(GL_QUADS);

            glNormal3f(nx1, ny1, nz1);
            glTexCoord2f(u1, h1);
            glVertex3f(R1 * cos(phi1), R1 * sin(phi1), z1);

            glNormal3f(nx2, ny2, nz2);
            glTexCoord2f(u1, h2);
            glVertex3f(R2 * cos(phi1), R2 * sin(phi1), z2);

            glNormal3f(nx3, ny3, nz3);
            glTexCoord2f(u2, h2);
            glVertex3f(R2 * cos(phi2), R2 * sin(phi2), z2);

            glNormal3f(nx4, ny4, nz4);
            glTexCoord2f(u2, h1);
            glVertex3f(R1 * cos(phi2), R1 * sin(phi2), z1);

            glEnd();
        }
    }
}

void drawCylinderWithFrame()
{
    const float Rc = 1.0f;
    const float H = 2.0f;

    for (int i = 0; i <= 40; i++)
    {
        float h = (float)i / 40.0f;

        float z = H * (h - 0.5f);
        float R = Rc * (1.0f - 0.3f * fabs(sin(4.0f * 3.1415926f * h)));

        glBegin(GL_LINE_LOOP);
        for (int j = 0; j <= 360; j += 5)
        {
            float phi = j * 3.1415926f / 180.0f;
            glVertex3f(R * cos(phi), R * sin(phi), z);
        }
        glEnd();
    }

    for (int j = 0; j < 360; j += 10)
    {
        float phi = j * 3.1415926f / 180.0f;

        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 40; i++)
        {
            float h = (float)i / 40.0f;

            float z = H * (h - 0.5f);
            float R = Rc * (1.0f - 0.3f * fabs(sin(4.0f * 3.1415926f * h)));

            glVertex3f(R * cos(phi), R * sin(phi), z);
        }
        glEnd();
    }
}

GLuint loadTexture(const char* filename)
{
    int width, height, channels;

    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);

    if (!data)
    {
        printf("Texture load error\n");
        return 0;
    }

    GLuint texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    GLenum format = GL_RGB;

    if (channels == 4)
        format = GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    return texture;
}

void setupOrtho(int w, int h)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-3.0, 3.0, -3.0, 3.0, 1.0, 20.0);
}

void setupPerspective(int w, int h)
{
    float aspect = (float)w / (float)h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 1.0, 20.0);
}

void display()
{
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(eyeX, eyeY, eyeZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // добавление света
    GLfloat lightPos[] = { lightX, lightY, lightZ, 1.0f };
    GLfloat diffuse[] = { diff, diff, diff, 1.0f };
    GLfloat ambient[] = { amb, amb, amb, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);

    // материал
    GLfloat matDiffuse[] = { matR, matG, matB, 1.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);

    if (choice == 1) {
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);

        glColor3f(1, 1, 1);

        glViewport(0.0, 0.0, w, h);
        setupOrtho(w, h);

        glPushMatrix();
        glTranslatef(objX, objY, 0.0);
        drawCylinderWithFrame();
        glPopMatrix();
    }
    else if (choice == 2) {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);

        glColor3f(1, 1, 1);

        glViewport(0, h / 2, w / 2, h / 2);
        setupOrtho(w / 2, h / 2);
        drawCylinder();

        glViewport(w / 2, 0, w / 2, h);
        setupPerspective(w / 2, h);
        drawCylinder();

        glDisable(GL_TEXTURE_2D);
    }
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    float step = 0.5f, colorstep = 0.05f;
    switch (key) {
        // камера
    case 'w': eyeY += step; break;
    case 's': eyeY -= step; break;
    case 'a': eyeX -= step; break;
    case 'd': eyeX += step; break;
    case 'q': eyeZ -= step; break;
    case 'e': eyeZ += step; break;

        // свет
    case '8': lightY += step; break;
    case '5': lightY -= step; break;
    case '4': lightX -= step; break;
    case '6': lightX += step; break;
    case '7': lightZ -= step; break;
    case '9': lightZ += step; break;
    case '+': diff += step; break;
    case '-': diff -= step; break;
    case 'p': amb += step; break;
    case 'o': amb -= step; break;

        // материал
    case 'r': matR += colorstep; if (matR > 1.0) matR = 1.0; break;
    case 't': matR -= colorstep; if (matR < 0.0) matR = 0.0; break;
    case 'g': matG += colorstep; if (matG > 1.0) matG = 1.0; break;
    case 'h': matG -= colorstep; if (matG < 0.0) matG = 0.0; break;
    case 'b': matB += colorstep; if (matB > 1.0) matB = 1.0; break;
    case 'n': matB -= colorstep; if (matB < 0.0) matB = 0.0; break;

        // интерфейс
    case '1': choice = 1; break;
    case '2': choice = 2; break;
    case 27: exit(0);
    }

    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mousePressed = true;
            lastX = x;
            lastY = y;
        }
        else {
            mousePressed = false;
        }
    }
}

void mouseMotion(int x, int y) {
    if (mousePressed) {
        objX += (x - lastX) * 0.01f;
        objY -= (y - lastY) * 0.01f;

        lastX = x;
        lastY = y;
        glutPostRedisplay();
    }
}

void start()
{
    std::cout << "1 - Каркасное изображение объекта\n";
    std::cout << "2 - Изображение фигуры в виде многогранника с удалением невидимых линий\n";

    std::cout << "Выберите режим: ";
    std::cin >> choice;
}

void init()
{
    glClearColor(0, 0, 0, 1);

    glEnable(GL_DEPTH_TEST); // удаление невидимых линий

    glEnable(GL_TEXTURE_2D);

    texture = loadTexture("texture.jpg");
}

int main(int argc, char** argv)
{
    setlocale(LC_ALL, "Russian");
    start();

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 600);

    glutCreateWindow("РГР2КомпГраф");

    init();

    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}