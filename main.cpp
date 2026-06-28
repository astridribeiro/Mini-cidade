#include <GLUT/glut.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath> 

using namespace std;
struct Point {
    float x, y;
};

struct Object2D {
    string primitive;
    float r, g, b;
    vector<Point> vertices;
};

vector<Object2D> scene;

bool modoNoite      = false; 
bool luzesLigadas   = true;  
bool mostrarCarros  = true; 
const int JANELAS_IDX[] = {14, 15, 16, 17, 18, 19, 22, 23, 24, 25};
const int NUM_JANELAS = 10;
bool janelaLigada = true; 

int WIDTH  = 1100;
int HEIGHT = 750;

float BASE_W = 100.0;
float BASE_H = 100.0;

void drawText(float x, float y, const char* text);

Object2D loadDat(const string& path) {
    Object2D obj;
    ifstream file(path);

    if (!file.is_open()) {
        cerr << "Erro ao abrir: " << path << endl;
        return obj;
    }

    file >> obj.primitive;
    file >> obj.r >> obj.g >> obj.b;

    int n;
    file >> n;

    for (int i = 0; i < n; i++) {
        Point p;
        file >> p.x >> p.y;
        obj.vertices.push_back(p);
    }
    return obj;
}

GLenum getPrimitive(const string& primitive) {
    if (primitive == "POLYGON")    return GL_POLYGON;
    if (primitive == "LINES")      return GL_LINES;
    if (primitive == "LINE_STRIP") return GL_LINE_STRIP;
    if (primitive == "LINE_LOOP")  return GL_LINE_LOOP;
    return GL_POLYGON; 
}

void drawObject(const Object2D& obj) {
    float sx = WIDTH  / BASE_W;
    float sy = HEIGHT / BASE_H;

    glColor3f(obj.r, obj.g, obj.b);
    glBegin(getPrimitive(obj.primitive));

    for (const auto& p : obj.vertices) {
        float x = p.x * sx; 
        float y = p.y * sy; 
        glVertex2f(x, y);
    }
    glEnd();
}

void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

void loadScene() {
    vector<string> files = {
        "data/ceu.dat", "data/sol.dat", 
        "data/nuvem1.dat", "data/nuvem2.dat",
        "data/grama.dat", "data/estrada.dat", "data/calcada.dat",
        "data/faixa1.dat", "data/faixa2.dat",
        "data/faixa3.dat", "data/faixa4.dat",
        "data/edificio1.dat", "data/edificio2.dat", "data/edificio3.dat",
        "data/edificio1_janela1.dat", "data/edificio1_janela2.dat",
        "data/edificio2_janela1.dat", "data/edificio2_janela2.dat",
        "data/edificio3_janela1.dat", "data/edificio3_janela2.dat",
        "data/main_construcao.dat",
        "data/main_construcao_porta.dat",
        "data/main_construcao_janela1.dat",
        "data/main_construcao_janela2.dat",
        "data/main_construcao_janela3.dat",
        "data/main_construcao_janela4.dat",
        "data/tronco_arvore1.dat", "data/folhas_arvore1.dat",
        "data/tronco_arvore2.dat", "data/folhas_arvore2.dat",
        "data/lampada1.dat", "data/lampada1_topo.dat",
        "data/lampada2.dat", "data/lampada2_topo.dat",
        "data/canteiro_flores1.dat", "data/canteiro_flores2.dat",
        "data/carro1_corpo.dat", "data/carro1_teto.dat",
        "data/carro1_roda1.dat", "data/carro1_roda2.dat",
        "data/carro2_corpo.dat", "data/carro2_teto.dat",
        "data/carro2_roda1.dat", "data/carro2_roda2.dat",
        "data/carro3_corpo.dat", "data/carro3_teto.dat",
        "data/carro3_roda1.dat", "data/carro3_roda2.dat",
        "data/carro4_corpo.dat", "data/carro4_teto.dat",
        "data/carro4_roda1.dat", "data/carro4_roda2.dat"
    };

    for (const auto& file : files) {
        Object2D obj = loadDat(file);
        if (!obj.primitive.empty()) {
            scene.push_back(obj);
        }
    }
}

void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < (int)scene.size(); i++) {
        const Object2D& obj = scene[i];

        if (modoNoite && i == 0) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.05f, 0.05f, 0.2f); 
            glBegin(getPrimitive(obj.primitive));
            for (const auto& p : obj.vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }

        if (modoNoite && i == 1) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            float cx = 90 * sx, cy = 88 * sy, r = 4 * sx;

            glColor3f(0.95f, 0.95f, 0.8f);
            glBegin(GL_POLYGON);
            for (int k = 0; k < 20; k++) {
                float ang = 2.0f * 3.14159f * k / 20;
                glVertex2f(cx + r * cos(ang), cy + r * sin(ang));
            }
            glEnd();

            glColor3f(0.05f, 0.05f, 0.2f);
            glBegin(GL_POLYGON);
            for (int k = 0; k < 20; k++) {
                float ang = 2.0f * 3.14159f * k / 20;
                glVertex2f((cx + r * 0.5f) + r * cos(ang), cy + r * sin(ang));
            }
            glEnd();

            continue;
        }

        if (modoNoite && (i == 2 || i == 3)) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.3f, 0.3f, 0.4f); 
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }
        
        if (!luzesLigadas && (i == 31 || i == 33)) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.5f, 0.5f, 0.5f); 
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }

        if (!mostrarCarros && i >= 36 && i <= 53) continue;
        bool ehJanela = false;
        for (int j = 0; j < NUM_JANELAS; j++) {
            if (JANELAS_IDX[j] == i) { 
                ehJanela = true; break;
            }
        }

        if (ehJanela) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;

            if (janelaLigada) {
                glColor3f(1.0f, 0.9f, 0.3f); 
            } else {
                glColor3f(obj.r, obj.g, obj.b); 
            }
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }
        drawObject(obj);
    }
    if (modoNoite) {
        glColor3f(1.0f, 1.0f, 1.0f); 
    }
    else {
        glColor3f(0.0f, 0.0f, 0.0f); 
    }          

    drawText(20, HEIGHT - 50,  "N - Modo Noite");
    drawText(20, HEIGHT - 75,  "L - Luzes");
    drawText(20, HEIGHT - 100, "C - Carros");
    drawText(20, HEIGHT - 125, "J - Janelas");
    drawText(20, HEIGHT - 150, "ESC - Sair");

    glColor3f(0.1f, 0.4f, 0.1f);
    drawText(200, HEIGHT - 50,  modoNoite     ? "[NOITE]" : "[DIA]");
    drawText(200, HEIGHT - 75,  luzesLigadas  ? "[ON]"    : "[OFF]");
    drawText(200, HEIGHT - 100, mostrarCarros ? "[ON]"    : "[OFF]");
    drawText(200, HEIGHT - 125, janelaLigada  ? "[ON]"    : "[OFF]"); 

    glutSwapBuffers(); 
}

void reshape(int w, int h) {
    WIDTH  = w;
    HEIGHT = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, w, 0.0, h);
}

void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f); 

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WIDTH, 0.0, HEIGHT);

    loadScene();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {

        case 'n':
        case 'N':
            modoNoite = !modoNoite;
        
            if (modoNoite) {
                glClearColor(0.05f, 0.05f, 0.15f, 0.0f);
            } else {
                glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
            }
            break; 

        case 'l':
        case 'L':
            luzesLigadas = !luzesLigadas;
            break;

        case 'c':
        case 'C':
            mostrarCarros = !mostrarCarros;
            break;

        case 'j':
        case 'J':
            janelaLigada = !janelaLigada;
            break;
    
        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); 
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cidade Urbana");
    glutSetWindowTitle("Cidade Urbana");

    myInit();

    glutDisplayFunc(myDisplay);  
    glutReshapeFunc(reshape);    
    glutKeyboardFunc(keyboard);  

    glutMainLoop(); 
    return 0;
}
