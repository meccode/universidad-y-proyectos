#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Display {
private:
    string tipo;

public:
    Display(string tipo = "digital") {
        this->tipo = tipo;
    }

    string getTipo() const {
        return tipo;
    }
};

class Hora {
private:
    int hora;
    int minutos;
    int segundos;

public:
    Hora(int h, int m, int s) {
        hora = h;
        minutos = m;
        segundos = s;
    }

    int getHora() const {
        return hora;
    }

    int getMinutos() const {
        return minutos;
    }

    int getSegundos() const {
        return segundos;
    }
};

class Reloj {
private:
    Display* pDisplay; // Agregación (1..1)
    Hora* pHora;       // Composición (1..1)

public:
    Reloj(int h, int m, int s) {
        pHora = new Hora(h, m, s);
        pDisplay = nullptr;
    }

    ~Reloj() {
        delete pHora;
        pHora = nullptr;
    }

    void asignarDisplay(Display* pD) {
        pDisplay = pD;
    }

    void mostrarReloj() const {
        if (pHora == nullptr) {
            return;
        }

        string formatoHora =
            (pHora->getHora() < 10 ? "0" : "") + to_string(pHora->getHora()) + ":" +
            (pHora->getMinutos() < 10 ? "0" : "") + to_string(pHora->getMinutos()) + ":" +
            (pHora->getSegundos() < 10 ? "0" : "") + to_string(pHora->getSegundos());

        if (pDisplay == nullptr) {
            cout << formatoHora << endl;
            return;
        }

        if (pDisplay->getTipo() == "digital") {
            cout << "[" << formatoHora << "]" << endl;
        } else if (pDisplay->getTipo() == "analogico") {
            cout << "-->" << formatoHora << "<--" << endl;
        } else {
            cout << formatoHora << endl;
        }
    }
};

int main() {
    Display dispDigital("digital");
    Display dispAnalogico("analogico");

    Reloj reloj1(10, 15, 55);
    reloj1.asignarDisplay(&dispDigital);

    Reloj reloj2(10, 15, 55);
    reloj2.asignarDisplay(&dispAnalogico);

    reloj1.mostrarReloj();
    reloj2.mostrarReloj();

    return 0;
}