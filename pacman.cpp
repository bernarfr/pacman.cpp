#include <iostream>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#define CLEAR "cls"
#else
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#define CLEAR "clear"

if (_kbhit()) {
    entrada = _getch();
    int novoX = pacX;
    int novoY = pacY;

#ifdef _WIN32
    // --------------------------
    // SETAS NO WINDOWS
    // --------------------------
    if (entrada == 224) {   // tecla especial
        entrada = _getch(); // segundo c�digo

        switch (entrada) {
            case 72: novoX--; break; // ?
            case 80: novoX++; break; // ?
            case 75: novoY--; break; // ?
            case 77: novoY++; break; // ?
        }
    } else {
        // WASD tamb�m funcionam
        if (entrada == 'w' || entrada == 'W') novoX--;
        if (entrada == 's' || entrada == 'S') novoX++;
        if (entrada == 'a' || entrada == 'A') novoY--;
        if (entrada == 'd' || entrada == 'D') novoY++;
    }

#else
    // --------------------------
    // SETAS NO LINUX / MAC
    // --------------------------
    if (entrada == 27) {          // ESC
        if (_kbhit() && _getch() == 91) {  // [
            entrada = _getch();            // c�digo final
            switch (entrada) {
                case 'A': novoX--; break; // ?
                case 'B': novoX++; break; // ?
                case 'D': novoY--; break; // ?
                case 'C': novoY++; break; // ?
            }
        }
    } else {
        // WASD continuam funcionando
        if (entrada == 'w') novoX--;
        if (entrada == 's') novoX++;
        if (entrada == 'a') novoY--;
        if (entrada == 'd') novoY++;
    }
#endif

    // Movimento v�lido
    if (mapa[novoX][novoY] != '#') {
        mapa[pacX][pacY] = ' ';
        pacX = novoX;
        pacY = novoY;
        mapa[pacX][pacY] = 'C';
    }
}


// _getch
int _getch() {
    termios oldt, newt;
    int ch;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    return ch;
}
#endif

using namespace std;

#define ALT 9
#define LARG 21

// Mapa inicial
const char mapaInicial[ALT][LARG] = {
    "####################",
    "#..................#",
    "#.#####.#####.#####",
    "#........C.........#",
    "#.#####.#####.#####",
    "#..................#",
    "#.#####.#####.#####",
    "#..................#",
    "####################"
};

char mapa[ALT][LARG];
int pacX = 3;
int pacY = 9;

// ---- FANTASMAS ----
struct Fantasma {
    int x, y;
    char simbolo;
};

Fantasma fantasmas[2] = {
    {3, 5, 'F'},
    {5,15, 'F'}
};
int numFantasmas = 2;

// Reset jogo
void resetJogo() {
    for (int i = 0; i < ALT; i++)
        for (int j = 0; j < LARG; j++)
            mapa[i][j] = mapaInicial[i][j];

    pacX = 3;
    pacY = 9;

    // Reset fantasmas
    fantasmas[0] = {3, 5, 'F'};
    fantasmas[1] = {5, 15, 'F'};

    for (int i = 0; i < numFantasmas; i++)
        mapa[fantasmas[i].x][fantasmas[i].y] = fantasmas[i].simbolo;
}

// Desenha mapa
void desenharMapa() {
    system(CLEAR);
    for (int i = 0; i < ALT; i++)
        cout << mapa[i] << endl;
}

// Conta pontos
int totalPontos() {
    int c = 0;
    for (int i = 0; i < ALT; i++)
        for (int j = 0; j < LARG; j++)
            if (mapa[i][j] == '.')
                c++;
    return c;
}

// Movimento dos fantasmas
void moverFantasmas() {
    for (int i = 0; i < numFantasmas; i++) {

        int dx[4] = {-1, 1, 0, 0};
        int dy[4] = {0, 0, -1, 1};
        int dir = rand() % 4;

        int nx = fantasmas[i].x + dx[dir];
        int ny = fantasmas[i].y + dy[dir];

        if (mapa[nx][ny] == '#') continue;

        // Pegou o Pac-Man
        if (nx == pacX && ny == pacY) {
            cout << "\nVOC� FOI PEG0 POR UM FANTASMA!\n";
            cout << "Pressione R para reiniciar.\n";
            while (true) {
                if (_kbhit()) {
                    char c = _getch();
                    if (c == 'r' || c == 'R') {
                        resetJogo();
                        return;
                    }
                }
            }
        }

        mapa[fantasmas[i].x][fantasmas[i].y] = ' ';
        fantasmas[i].x = nx;
        fantasmas[i].y = ny;
        mapa[nx][ny] = fantasmas[i].simbolo;
    }
}

int main() {
    char entrada;
    resetJogo();

    while (true) {
        desenharMapa();
        cout << "\nUse W A S D para mover, R para reset, Q para sair  Pontos restantes: "
             << totalPontos() << endl;

        if (totalPontos() == 0) {
            cout << "\nVOCE VENCEU!!!\n";
            cout << "Pressione R para reiniciar ou Q para sair.\n";
        }

        if (_kbhit()) {
            entrada = _getch();

            if (entrada == 'q' || entrada == 'Q') break;
            if (entrada == 'r' || entrada == 'R') {
                resetJogo();
                continue;
            }

            int novoX = pacX;
            int novoY = pacY;

            if (entrada == 'w') novoX--;
            if (entrada == 's') novoX++;
            if (entrada == 'a') novoY--;
            if (entrada == 'd') novoY++;
            
            

            if (mapa[novoX][novoY] != '#') {
                mapa[pacX][pacY] = ' ';
                pacX = novoX;
                pacY = novoY;
                mapa[pacX][pacY] = 'C';
            }
        }

        // ---- Mover os fantasmas ----
        moverFantasmas();

#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif
    }

    cout << "\nJogo encerrado.\n";
    return 0;
}

