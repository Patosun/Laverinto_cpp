#include <iostream>

using namespace std;

const int SIZE = 16;

struct Point {
    int r, c;
};


int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

void resolverLaberinto(char maze[SIZE][SIZE + 1]) {
    Point inicio = {-1, -1}, fin = {-1, -1};
    bool visitado[SIZE][SIZE] = {false};
    Point padre[SIZE][SIZE];
    Point cola[SIZE * SIZE];
    
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 'I') inicio = {i, j};
            if (maze[i][j] == 'T') fin = {i, j};
        }
    }

    
    if (inicio.r == -1 || fin.r == -1) {
        cout << "ERROR: El laberinto debe tener un Inicio (I) y un Tesoro (T)." << endl;
        return;
    }

    
    int frente = 0, final = 0;
    cola[final++] = inicio;
    visitado[inicio.r][inicio.c] = true;
    
    bool encontrado = false;

    while (frente < final) {
        Point actual = cola[frente++];

        if (actual.r == fin.r && actual.c == fin.c) {
            encontrado = true;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = actual.r + dr[i];
            int nc = actual.c + dc[i];

            if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE &&
                maze[nr][nc] != 'X' && !visitado[nr][nc]) {
                
                visitado[nr][nc] = true;
                padre[nr][nc] = actual;
                cola[final++] = {nr, nc};
            }
        }
    }

    
    if (encontrado) {
        
        Point p = padre[fin.r][fin.c];
        while (!(p.r == inicio.r && p.c == inicio.c)) {
            maze[p.r][p.c] = '.'; 
            p = padre[p.r][p.c];
        }

        cout << "¡SOLUCION ENCONTRADA!" << endl;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) cout << maze[i][j] << " ";
            cout << endl;
        }
    } else {
        
        cout << "------------------------------------------" << endl;
        cout << "RESULTADO: No existe un camino posible." << endl;
        cout << "El tesoro (T) es inaccesible desde el inicio (I)." << endl;
        cout << "------------------------------------------" << endl;
    }
}

int main() {
    
    char laberinto[SIZE][SIZE + 1] = {
        "IOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOXXXOOOOOO",
        "OOOOOOOXTXOOOOOO", 
        "OOOOOOOXOXOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO",
        "OOOOOOOOOOOOOOOO"
    };

    resolverLaberinto(laberinto);

    return 0;
}