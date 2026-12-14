#include <iostream>
#include <string>

using namespace std;

// Clase abstracta base Figura
class Figura {
protected:
    string denominacion;

public:
    Figura(string d) : denominacion(d) {}
    virtual ~Figura() {}

    // Funciones virtuales puras
    virtual double calcularArea() = 0;
    virtual void dibujarFigura() = 0;

    // Funcion comun heredada que invoca a la funcion virtual calcularArea()
    void identificar() {
        cout << "Nombre: " << denominacion << endl;
        cout << "Area: " << calcularArea() << endl;
    }
};

// Clase derivada Rectangulo
class Rectangulo : public Figura {
private:
    double base;
    double altura;

public:
    Rectangulo(double b, double h) : Figura("Rectangulo"), base(b), altura(h) {}

    double calcularArea() override {
        return base * altura;
    }

    void dibujarFigura() override {
        cout << "**********" << endl;
        cout << "*        *" << endl;
        cout << "*        * Altura = " << altura << endl;
        cout << "*        *" << endl;
        cout << "**********" << endl;
        cout << "Base = " << base << endl;
    }
};

// Clase derivada Triangulo
class Triangulo : public Figura {
private:
    double base;
    double altura;

public:
    Triangulo(double b, double h) : Figura("Triangulo"), base(b), altura(h) {}

    double calcularArea() override {
        return (base * altura) / 2.0;
    }

    void dibujarFigura() override {
        cout << "    *    " << endl;
        cout << "   * *   " << endl;
        cout << "  *   *  Altura = " << altura << endl;
        cout << " *     * " << endl;
        cout << "*********" << endl;
        cout << "Base = " << base << endl;
    }
};

void mostrarFigura(Figura &f) {
    f.identificar();
    f.dibujarFigura();
}

int main() {
    Rectangulo r1(10, 5);
    Rectangulo r2(15, 15);
    Triangulo t1(6, 4);
    Triangulo t2(3, 5);

    cout << "--- Polimorfismo por referencia ---" << endl;
    mostrarFigura(r1);
    cout << endl;
    mostrarFigura(t1);
    cout << endl;

    cout << "--- Polimorfismo por arreglo de punteros ---" << endl;
    Figura *figuras[4] = {&r1, &r2, &t1, &t2};
    for (int i = 0; i < 4; i++) {
        figuras[i]->identificar();
        figuras[i]->dibujarFigura();
        cout << endl;
    }

    return 0;
}
