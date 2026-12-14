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

    virtual double calcularArea() = 0;
    virtual void dibujarFigura() = 0;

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

// Clase derivada Rombo
class Rombo : public Figura {
private:
    double diagonalMayor;
    double diagonalMenor;

public:
    Rombo(double D, double d) : Figura("Rombo"), diagonalMayor(D), diagonalMenor(d) {}

    double calcularArea() override {
        return (diagonalMayor * diagonalMenor) / 2.0;
    }

    void dibujarFigura() override {
        cout << "    /\\    " << endl;
        cout << "   /  \\   Diagonal mayor (D) = " << diagonalMayor << endl;
        cout << "  /    \\  Diagonal menor (d) = " << diagonalMenor << endl;
        cout << "  \\    /  " << endl;
        cout << "   \\  /   " << endl;
        cout << "    \\/    " << endl;
    }
};

int main() {
    // Al menos dos objetos de cada clase derivada
    Rectangulo r1(10.0, 5.0);
    Rectangulo r2(8.0, 4.0);

    Triangulo t1(6.0, 4.0);
    Triangulo t2(12.0, 5.0);

    Rombo rm1(10.0, 6.0);
    Rombo rm2(14.0, 8.0);

    const int TOTAL = 6;
    Figura *figuras[TOTAL] = {&r1, &r2, &t1, &t2, &rm1, &rm2};

    double sumaAreas = 0.0;
    Figura *mayorFigura = figuras[0];
    double mayorArea = figuras[0]->calcularArea();

    // Unico bucle para mostrar datos, dibujo, acumular area y buscar mayor area
    for (int i = 0; i < TOTAL; i++) {
        figuras[i]->identificar();
        figuras[i]->dibujarFigura();

        double areaActual = figuras[i]->calcularArea();
        sumaAreas += areaActual;

        if (areaActual > mayorArea) {
            mayorArea = areaActual;
            mayorFigura = figuras[i];
        }

        cout << "----------------------------------------" << endl;
    }

    cout << "Suma total de areas: " << sumaAreas << endl;
    cout << "Figura con mayor area:" << endl;
    mayorFigura->identificar();

    return 0;
}
