#include <iostream>

using namespace std;

    struct nodo{
        int primero;
        nodo* siguiente;
    };

int main(){
    nodo* cabeza = new nodo{1, nullptr};
    nodo* cuelpo = new nodo{2, nullptr};
    nodo* bajo = new nodo{3, nullptr};


    cabeza->primero = 1;
    cuelpo->primero = 2;
    bajo->primero = 3;

    cabeza->siguiente = cuelpo;
    cuelpo->siguiente = bajo;

    cout << cabeza->primero << " -> " << cabeza->siguiente->primero << " -> " << cabeza->siguiente->siguiente->primero << endl;



    return 0;
}