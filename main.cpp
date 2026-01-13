#include <GL/glut.h>
#include <cmath>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//variable kontrol
float angle = 45.0f;           
float zoom = 25.0f;             
float objectRotation = 0.0f;   
float swingAngle = 0.0f;       
float timer = 0.0f;            
bool autoRotate = false;       
bool isNight = false; 

//variable kontrol kamera
float rotX = 0.0f;
float rotY = 0.0f;
float rotZ = 0.0f;
float treeHeightScale = 1.0f;

//variable pergerakan orang
float personPosX = 0.0f;
float personPosZ = 8.0f; // Posisi awal di depan pagar
float personLegAngle = 0.0f; // Untuk animasi kaki/tangan saat jalan

//fungsi geometri dasar

void drawStud(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y + 0.05f, z); 
    glRotatef(-90, 1, 0, 0);
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH); 
    gluDisk(quad, 0, 0.12, 16, 1);
    gluCylinder(quad, 0.12, 0.12, 0.08, 16, 1);
    glTranslatef(0, 0, 0.08);
    gluDisk(quad, 0, 0.12, 16, 1);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

void drawLegoBrick(float x, float y, float z, float w, float h, float d, float r, float g, float b, float alpha = 1.0) {
    glPushMatrix();
    glTranslatef(x, y + (h / 2.0f), z);
    GLfloat mat_ambient[] = { r * 0.4f, g * 0.4f, b * 0.4f, alpha };
    GLfloat mat_diffuse[] = { r, g, b, alpha };
    GLfloat mat_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f }; 
    GLfloat mat_shininess[] = { 60.0f }; 
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    glColor4f(r, g, b, alpha);
    glPushMatrix();
    glScalef(w, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();
    if (alpha > 0.9) {
        for(float i = -w/2.0f + 0.25f; i < w/2.0f; i += 0.5f) {
            for(float j = -d/2.0f + 0.25f; j < d/2.0f; j += 0.5f) {
                drawStud(i, h/2.0f, j);
            }
        }
    }
    glPopMatrix();
}

//fungsi matahari dan bulan

void drawCelestialBody() {
    glPushMatrix();
    glDisable(GL_LIGHTING); 
    glTranslatef(12.0f, 20.0f, -10.0f); 

    if (!isNight) {
        glColor3f(1.0f, 0.9f, 0.0f);
        glutSolidSphere(2.5f, 32, 32);
    } else {
        glColor3f(0.9f, 0.9f, 0.95f);
        glutSolidSphere(1.8f, 32, 32);
        glColor3f(0.75f, 0.75f, 0.8f);
        glPushMatrix();
        glTranslatef(0.5, 0.5, 1.5);
        glutSolidSphere(0.3, 10, 10);
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

//fungsi objek

void drawStreetLight(float x, float z, float rotation) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glRotatef(rotation, 0, 1, 0); 
    drawLegoBrick(0, 0, 0, 0.3, 4.5, 0.3, 0.2, 0.2, 0.2); 
    drawLegoBrick(0, 4.3, 0.5, 0.3, 0.2, 1.0, 0.2, 0.2, 0.2); 
    drawLegoBrick(0, 4.0, 1.0, 0.7, 0.4, 0.7, 0.3, 0.3, 0.3); 
    glDisable(GL_LIGHTING);
    if (isNight) glColor3f(1.0, 1.0, 0.6); else glColor3f(0.3, 0.3, 0.3);
    glPushMatrix(); glTranslatef(0, 3.9, 1.0); glutSolidSphere(0.2, 16, 16); glPopMatrix();
    glEnable(GL_LIGHTING);
    if (isNight) {
        GLfloat light1_pos[] = { 0.0f, 3.8f, 1.0f, 1.0f }; 
        GLfloat light1_diffuse[] = { 1.0f, 0.9f, 0.5f, 1.0f };
        glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05);
        glEnable(GL_LIGHT1);
    } else glDisable(GL_LIGHT1);
    glPopMatrix();
}

void drawFence() {
    float r = 0.85f, g = 0.85f, b = 0.85f; 
    for(float i = -5.0f; i <= 5.0f; i += 1.0f) {
        drawLegoBrick(i, 0, -6.0f, 0.8, 0.6, 0.2, r, g, b);
        drawLegoBrick(i, 0.6, -6.0f, 0.3, 0.4, 0.2, r, g, b);
        if (i < -1.5f || i > 1.5f) {
            drawLegoBrick(i, 0, 6.0f, 0.8, 0.6, 0.2, r, g, b);
            drawLegoBrick(i, 0.6, 6.0f, 0.3, 0.4, 0.2, r, g, b);
        }
    }
    for(float i = -6.0f; i <= 6.0f; i += 1.0f) {
        drawLegoBrick(-5.0f, 0, i, 0.2, 0.6, 0.8, r, g, b);
        drawLegoBrick(-5.0f, 0.6, i, 0.2, 0.4, 0.3, r, g, b);
        drawLegoBrick(5.0f, 0, i, 0.2, 0.6, 0.8, r, g, b);
        drawLegoBrick(5.0f, 0.6, i, 0.2, 0.4, 0.3, r, g, b);
    }
}

void drawLegoTree(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    float currentTrunkHeight = 1.5f * treeHeightScale;
    drawLegoBrick(0, 0, 0, 0.6, currentTrunkHeight, 0.6, 0.4, 0.2, 0.1); 
    float sway = sin(timer * 2.0f + (x * 0.1f)) * 1.5f; 
    glPushMatrix(); 
    glTranslatef(0, currentTrunkHeight, 0); glRotatef(sway, 1, 0, 1);
    drawLegoBrick(0, 0, 0, 2.5, 0.6, 2.5, 0.1, 0.4, 0.1); 
    glPopMatrix();
    glPushMatrix(); 
    glTranslatef(0, currentTrunkHeight + 0.6f, 0); glRotatef(sway * 1.5f, 1, 0, 1);
    drawLegoBrick(0, 0, 0, 1.8, 0.6, 1.8, 0.1, 0.5, 0.1); 
    glPopMatrix();
    glPopMatrix();
}

void drawLegoPerson(float x, float y, float z, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z);
    GLUquadric* q = gluNewQuadric();
    
    //kaki
    drawLegoBrick(-0.2, 0, 0, 0.35, 0.8, 0.35, 0.1, 0.1, 0.8);
    drawLegoBrick(0.2, 0, 0, 0.35, 0.8, 0.35, 0.1, 0.1, 0.8);
    
    //pinggang
    drawLegoBrick(0, 0.8, 0, 0.75, 0.15, 0.35, 0.1, 0.1, 0.8);
    
    //badan
    glPushMatrix();
    glTranslatef(0, 0.95, 0);
    for(float h = 0; h < 0.8; h += 0.1) {
        float scale = 1.0f - (h * 0.25f); 
        drawLegoBrick(0, h, 0, 0.8 * scale, 0.11, 0.4, r, g, b);
    }
    glPopMatrix();

    //lengan kiri
    glPushMatrix(); 
    glTranslatef(-0.4, 1.6, 0); 
    glRotatef(personLegAngle, 1, 0, 0);
    drawLegoBrick(0, -0.3, 0, 0.2, 0.6, 0.2, r, g, b);
    glPopMatrix();

    //lengan kanan
    glPushMatrix(); 
    glTranslatef(0.4, 1.6, 0); 
    glRotatef(-personLegAngle, 1, 0, 0);
    drawLegoBrick(0, -0.3, 0, 0.2, 0.6, 0.2, r, g, b);
    glPopMatrix();

    //kepala
    glPushMatrix(); 
    glTranslatef(0, 1.8, 0);
    glColor3f(1.0, 0.8, 0.0);
    glPushMatrix(); glRotatef(-90, 1, 0, 0);
    gluCylinder(q, 0.15, 0.15, 0.1, 16, 1); 
    glTranslatef(0, 0, 0.1); gluCylinder(q, 0.3, 0.3, 0.45, 16, 1);  
    glTranslatef(0, 0, 0.45); gluDisk(q, 0, 0.3, 16, 1);
    glPopMatrix();
    
    //mata
    glDisable(GL_LIGHTING);
    glColor3f(0, 0, 0); glPointSize(5.0);
    glBegin(GL_POINTS); glVertex3f(-0.12, 0.35, 0.28); glVertex3f(0.12, 0.35, 0.28); glEnd();
    glEnable(GL_LIGHTING);
    glPopMatrix();

    gluDeleteQuadric(q);
    glPopMatrix();
}

void drawAnimatedSwing(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    drawLegoBrick(-1.5, 0, 0, 0.2, 4.0, 0.2, 0.5, 0.5, 0.5); 
    drawLegoBrick(1.5, 0, 0, 0.2, 4.0, 0.2, 0.5, 0.5, 0.5);  
    drawLegoBrick(0, 3.8, 0, 3.2, 0.2, 0.2, 0.5, 0.5, 0.5);  
    glPushMatrix();
    glTranslatef(0, 3.8, 0); glRotatef(swingAngle, 1, 0, 0);   
    glLineWidth(3.0);
    glBegin(GL_LINES);
        glColor3f(0.1, 0.1, 0.1);
        glVertex3f(-0.8, 0, 0); glVertex3f(-0.8, -2.8, 0);
        glVertex3f(0.8, 0, 0);  glVertex3f(0.8, -2.8, 0);
    glEnd();
    drawLegoBrick(0, -3.0, 0, 2.0, 0.2, 0.8, 0.8, 0.1, 0.1);
    glPopMatrix();
    glPopMatrix();
}

//glut func

void setupEnvironment() {
    if (isNight) {
        glClearColor(0.01, 0.01, 0.05, 1.0); 
        GLfloat ambient[] = { 0.05f, 0.05f, 0.15f, 1.0f };
        GLfloat diffuse[] = { 0.1f, 0.1f, 0.3f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    } else {
        glClearColor(0.53, 0.81, 0.92, 1.0); 
        GLfloat ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
        GLfloat diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    }
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    GLfloat light0_pos[] = { 15.0, 25.0, 15.0, 1.0 };
    glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void display() {
    setupEnvironment();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    float camX = zoom * sin(angle * M_PI / 180.0f);
    float camZ = zoom * cos(angle * M_PI / 180.0f);
    
    gluLookAt(camX, 15.0, camZ, 0.0, 2.0, 0.0, 0.0, 1.0, 0.0);
    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);
    glRotatef(objectRotation, 0, 1, 0);

    drawCelestialBody();
    drawLegoBrick(0, -0.4, 0, 40, 0.4, 40, 0.2, 0.4, 0.1); 
    
    //hutan
    for(float x = -18.0; x <= 18.0; x += 3.5) {
        for(float z = -8.5; z >= -18.0; z -= 3.5) {
            float offsetX = sin(x * 1.5f + z) * 1.2f;
            float offsetZ = cos(z * 1.2f + x) * 1.2f;
            drawLegoTree(x + offsetX, z + offsetZ);
        }
    }
    
    for(float z = -5.0; z <= 5.0; z += 4.0) drawLegoTree(-8.5, z + sin(z)); 
    for(float z = -5.0; z <= 5.0; z += 4.0) {
        if (z > -1.0 && z < 4.0) drawLegoTree(14.0, z + cos(z)); 
        else drawLegoTree(8.5, z + cos(z));  
    }

    drawFence();
    drawStreetLight(-6.5, 7.5, 135.0f); 
    drawStreetLight(6.5, 7.5, 225.0f);
    drawStreetLight(-6.5, -7.5, 45.0f);
    drawStreetLight(6.5, -7.5, 315.0f);

    //rumah
    for(float h = 0; h < 3.0; h += 0.5) {
        drawLegoBrick(0, h, -2.5, 6, 0.5, 0.5, 0.3, 0.15, 0.05); 
        drawLegoBrick(-2.75, h, 0, 0.5, 0.5, 5.5, 0.3, 0.15, 0.05); 
        drawLegoBrick(2.75, h, 0, 0.5, 0.5, 5.5, 0.3, 0.15, 0.05);
    }
    drawLegoBrick(-1.75, 0, 2.5, 2.5, 3.5, 0.5, 0.3, 0.15, 0.05); 
    drawLegoBrick(1.75, 0, 2.5, 2.5, 3.5, 0.5, 0.3, 0.15, 0.05);
    drawLegoBrick(0, 2.5, 2.5, 1.0, 1.0, 0.5, 0.3, 0.15, 0.05);
    drawLegoBrick(0, 0.1, 2.6, 1.2, 2.4, 0.1, 0.4, 0.8, 1.0, 0.6); 
    for(int i = 0; i < 7; i++) drawLegoBrick(0, 3.0 + (i*0.4), 0, 7.5 - i, 0.4, 6.5, 0.6, 0.1, 0.1);

    //orang bergerak
    drawLegoPerson(personPosX, 0, personPosZ, 0.8, 0.1, 0.1); 
    
    drawAnimatedSwing(10.0, 0, 2.0);

    glutSwapBuffers();
}

void update(int value) {
    timer += 0.05f;
    swingAngle = 25.0f * sin(timer);
    
    //kembalikan tangan ke semula
    if(personLegAngle > 0) personLegAngle -= 1.0f;
    if(personLegAngle < 0) personLegAngle += 1.0f;

    if (autoRotate) objectRotation += 0.5f;
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    float moveSpeed = 0.3f;
    
    //kontrol orang
    if(key == 'w' || key == 'W') { personPosZ -= moveSpeed; personLegAngle = 20.0f * sin(timer * 5); }
    if(key == 's' || key == 'S') { personPosZ += moveSpeed; personLegAngle = 20.0f * sin(timer * 5); }
    if(key == 'a' || key == 'A') { personPosX -= moveSpeed; personLegAngle = 20.0f * sin(timer * 5); }
    if(key == 'd' || key == 'D') { personPosX += moveSpeed; personLegAngle = 20.0f * sin(timer * 5); }

    if(key == 'n' || key == 'N') isNight = !isNight;
    
    if(key == '+' || key == '=') {
        zoom -= 1.0f;
        if(zoom < 5.0f) zoom = 5.0f;
    }
    if(key == '-' || key == '_') {
        zoom += 1.0f;
        if(zoom > 80.0f) zoom = 80.0f;
    }

    if(key == 'i' || key == 'I') rotX += 5.0f;
    if(key == 'k' || key == 'K') rotX -= 5.0f;
    if(key == 'j' || key == 'J') rotY -= 5.0f;
    if(key == 'l' || key == 'L') rotY += 5.0f;
    if(key == 'q' || key == 'Q') rotZ += 5.0f;
    if(key == 'e' || key == 'E') rotZ -= 5.0f;
    if(key == ' ') { rotX = rotY = rotZ = 0.0f; zoom = 25.0f; personPosX = 0; personPosZ = 8; } 
    if(key == 'r' || key == 'R') objectRotation += 5.0f;
    if(key == 't' || key == 'T') autoRotate = !autoRotate;
    if(key == 'p' || key == 'P') treeHeightScale += 0.15f;
    if(key == 'o' || key == 'O') {
        treeHeightScale -= 0.15f;
        if(treeHeightScale < 0.5f) treeHeightScale = 0.5f;
    }
    if(key == 27) exit(0);
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (GLfloat)w/(GLfloat)h, 1.0, 150.0);
    glMatrixMode(GL_MODELVIEW);
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_RIGHT) angle += 2.0f;
    if (key == GLUT_KEY_LEFT) angle -= 2.0f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("TB Dunia Lego Kelompok 10");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
