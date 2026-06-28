// COD ASTRID SEM COMENTÁRIOS DE RAYSSA
#include <GLUT/glut.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>  // para a lua

using namespace std;
struct Point {
    float x, y;
};

// Representa um objeto 2D com primitiva, cor e lista de vértices
struct Object2D {
    string primitive;
    float r, g, b;
    vector<Point> vertices;
};

// Cena: lista de todos os objetos carregados
vector<Object2D> scene;

bool modoNoite      = false; // N: alterna entre dia e noite
bool luzesLigadas   = true;  // L: liga/desliga topos das lâmpadas
bool mostrarCarros  = true;  // C: mostra/esconde os carros
const int JANELAS_IDX[] = {14, 15, 16, 17, 18, 19, 22, 23, 24, 25};
const int NUM_JANELAS = 10;
bool janelaLigada = true; // J: liga/desliga janelas

int WIDTH  = 1100;
int HEIGHT = 750;

// Espaço lógico usado nos arquivos .dat
// Os vértices são definidos de 0 a 100 nesse espaço
float BASE_W = 100.0;
float BASE_H = 100.0;

void drawText(float x, float y, const char* text);

// Lê um arquivo .dat e retorna um Object2D com primitiva, cor e vértices.
// Formato do arquivo:
//   linha 1: tipo de primitiva (ex: POLYGON, LINES...)
//   linha 2: r g b (componentes de cor entre 0.0 e 1.0)
//   linha 3: n (número de vértices)
//   linhas 4..n+3: x y (coordenadas de cada vértice)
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

// Converte o nome da primitiva (string do .dat) para a constante OpenGL correspondente
GLenum getPrimitive(const string& primitive) {
    if (primitive == "POLYGON")    return GL_POLYGON;
    if (primitive == "LINES")      return GL_LINES;
    if (primitive == "LINE_STRIP") return GL_LINE_STRIP;
    if (primitive == "LINE_LOOP")  return GL_LINE_LOOP;
    return GL_POLYGON; // padrão
}

// Desenha um Object2D aplicando escala do espaço lógico para o espaço da janela
void drawObject(const Object2D& obj) {
    // Fatores de escala: converte coordenadas lógicas (0..100) para pixels da janela
    float sx = WIDTH  / BASE_W;
    float sy = HEIGHT / BASE_H;

    glColor3f(obj.r, obj.g, obj.b);
    glBegin(getPrimitive(obj.primitive));

    for (const auto& p : obj.vertices) {
        float x = p.x * sx; // escala horizontal
        float y = p.y * sy; // escala vertical
        glVertex2f(x, y);
    }
    glEnd();
}

// Desenha uma string de texto na posição (x, y) da janela
// NÃO ESTÁ NO MATERIAL
void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

// Carrega todos os arquivos .dat da pasta data/ e popula o vetor scene.
// A ordem dos arquivos determina o índice de cada objeto em scene[],
// o que é utilizado em myDisplay para identificar subconjuntos (carros, lâmpadas).
void loadScene() {
    vector<string> files = {
        // Índices 0-1: Fundo (céu e sol)
        "data/ceu.dat", "data/sol.dat", // "data/lua.dat",
        // Índices 2-3: Nuvens
        "data/nuvem1.dat", "data/nuvem2.dat",
        // Índices 4-6: Chão (grama, estrada, calçada)
        "data/grama.dat", "data/estrada.dat", "data/calcada.dat",
        // Índices 7-10: Faixas da estrada
        "data/faixa1.dat", "data/faixa2.dat",
        "data/faixa3.dat", "data/faixa4.dat",
        // Índices 11-13: Edifícios
        "data/edificio1.dat", "data/edificio2.dat", "data/edificio3.dat",
        // Índices 14-19: Janelas dos edifícios
        "data/edificio1_janela1.dat", "data/edificio1_janela2.dat",
        "data/edificio2_janela1.dat", "data/edificio2_janela2.dat",
        "data/edificio3_janela1.dat", "data/edificio3_janela2.dat",
        // Índices 20-25: Construção principal e suas aberturas
        "data/main_construcao.dat",
        "data/main_construcao_porta.dat",
        "data/main_construcao_janela1.dat",
        "data/main_construcao_janela2.dat",
        "data/main_construcao_janela3.dat",
        "data/main_construcao_janela4.dat",
        // Índices 26-29: Árvores (tronco + folhas)
        "data/tronco_arvore1.dat", "data/folhas_arvore1.dat",
        "data/tronco_arvore2.dat", "data/folhas_arvore2.dat",
        // Índices 30-33: Lâmpadas (poste + topo luminoso)
        "data/lampada1.dat", "data/lampada1_topo.dat",
        "data/lampada2.dat", "data/lampada2_topo.dat",
        // Índices 34-35: Canteiros de flores
        "data/canteiro_flores1.dat", "data/canteiro_flores2.dat",
        // Índices 36-53: Carros (corpo + teto + 2 rodas cada)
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

// Índices dos objetos na cena (baseados na ordem de loadScene)
// Topos luminosos das lâmpadas: índices 31 e 33
// Carros: índices 36 a 53
void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < (int)scene.size(); i++) {
        const Object2D& obj = scene[i];

        // Modo Noite: recolore o céu (índice 0) com azul escuro
        // Os demais objetos mantêm suas cores originais dos arquivos .dat
        if (modoNoite && i == 0) {
            // Desenha o céu noturno com cor substituída
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.05f, 0.05f, 0.2f); // azul noturno
            glBegin(getPrimitive(obj.primitive));
            for (const auto& p : obj.vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }

        // Aparecer a lua 
        if (modoNoite && i == 1) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            float cx = 90 * sx, cy = 88 * sy, r = 4 * sx;

            // círculo da lua (amarelo claro)
            glColor3f(0.95f, 0.95f, 0.8f);
            glBegin(GL_POLYGON);
            for (int k = 0; k < 20; k++) {
                float ang = 2.0f * 3.14159f * k / 20;
                glVertex2f(cx + r * cos(ang), cy + r * sin(ang));
            }
            glEnd();

            // círculo por cima deslocado (cor do céu noturno)
            // cria o efeito de meia lua
            glColor3f(0.05f, 0.05f, 0.2f);
            glBegin(GL_POLYGON);
            for (int k = 0; k < 20; k++) {
                float ang = 2.0f * 3.14159f * k / 20;
                glVertex2f((cx + r * 0.5f) + r * cos(ang), cy + r * sin(ang));
            }
            glEnd();

            continue;
        }

        // --- Modo Noite: recolore as nuvens (índices 2 e 3) com cinza escuro ---
        if (modoNoite && (i == 2 || i == 3)) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.3f, 0.3f, 0.4f); // cinza azulado noturno
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }
        

        // Liga/desliga os topos das lâmpadas (índices 31 e 33) 
        if (!luzesLigadas && (i == 31 || i == 33)) {
            float sx = WIDTH  / BASE_W;
            float sy = HEIGHT / BASE_H;
            glColor3f(0.5f, 0.5f, 0.5f); // cinza = lâmpada apagada
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }

        // Esconde os carros (índices 36 a 53) 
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
                glColor3f(1.0f, 0.9f, 0.3f); // amarelo
            } else {
                glColor3f(obj.r, obj.g, obj.b); // apagada
            }
            glBegin(getPrimitive(scene[i].primitive));
            for (const auto& p : scene[i].vertices) {
                glVertex2f(p.x * sx, p.y * sy);
            }
            glEnd();
            continue;
        }
        // Desenha o objeto normalmente
        drawObject(obj);
    }

    // Instruções de teclado no canto da tela
    if (modoNoite) {
        glColor3f(1.0f, 1.0f, 1.0f); // branco
    }
    else {
        glColor3f(0.0f, 0.0f, 0.0f);  // preto
    }          

    drawText(20, HEIGHT - 50,  "N - Modo Noite");
    drawText(20, HEIGHT - 75,  "L - Luzes");
    drawText(20, HEIGHT - 100, "C - Carros");
    drawText(20, HEIGHT - 125, "J - Janelas");
    drawText(20, HEIGHT - 150, "ESC - Sair");

    // Exibe o estado atual das opções
    glColor3f(0.1f, 0.4f, 0.1f);
    drawText(200, HEIGHT - 50,  modoNoite     ? "[NOITE]" : "[DIA]");
    drawText(200, HEIGHT - 75,  luzesLigadas  ? "[ON]"    : "[OFF]");
    drawText(200, HEIGHT - 100, mostrarCarros ? "[ON]"    : "[OFF]");
    drawText(200, HEIGHT - 125, janelaLigada  ? "[ON]"    : "[OFF]"); 

    glutSwapBuffers(); // double buffering: exibe o frame renderizado
}

// Ajusta o viewport e a projeção ortográfica ao redimensionar a janela,
// mantendo a correspondência entre pixels e coordenadas de tela
void reshape(int w, int h) {
    WIDTH  = w;
    HEIGHT = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, w, 0.0, h);
}

// Inicializa a cor de fundo, a projeção e carrega a cena
void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f); // fundo branco (modo dia)

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WIDTH, 0.0, HEIGHT);

    loadScene();
}

// Trata as teclas pressionadas pelo usuário
// Cada tecla alterna um estado booleano e solicita redesenho
void keyboard(unsigned char key, int x, int y) {
    switch (key) {

        // N: alterna entre modo dia e modo noite
        case 'n':
        case 'N':
            modoNoite = !modoNoite;
            // Muda a cor de fundo (céu ao redor dos objetos)
            if (modoNoite) {
                glClearColor(0.05f, 0.05f, 0.15f, 0.0f);
            } else {
                glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
            }
            break; // CORRIGIDO: break estava faltando, causando fall-through para 'L'

        // L: liga ou desliga os topos luminosos das lâmpadas
        case 'l':
        case 'L':
            luzesLigadas = !luzesLigadas;
            break;

        // C: mostra ou esconde todos os carros da cena
        case 'c':
        case 'C':
            mostrarCarros = !mostrarCarros;
            break;

        // J: Luzes da janela
        case 'j':
        case 'J':
            janelaLigada = !janelaLigada;
            break;
    
         // ESC: encerra a aplicação
        case 27:
            exit(0);
    }

    glutPostRedisplay(); // solicita novo frame após mudança de estado
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // double buffering para evitar flickering
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cidade Urbana");
    glutSetWindowTitle("Cidade Urbana");

    myInit();

    // Registra os callbacks do GLUT
    glutDisplayFunc(myDisplay);   // renderização
    glutReshapeFunc(reshape);     // redimensionamento
    glutKeyboardFunc(keyboard);   // entrada de teclado

    glutMainLoop(); // loop principal do GLUT
    return 0;
}