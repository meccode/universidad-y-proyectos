#include <iostream>
#include <cmath>
#include <string>

using namespace std;

const int MAX_FIGURAS = 100;

// Clase abstracta base Figura
class Figura {
protected:
    string nombre;

public:
    Figura(string n = "Figura") : nombre(n) {}
    virtual ~Figura() {}

    string getNombre() const { return nombre; }

    virtual double calcularArea() const = 0;
    virtual double calcularPerimetro() const = 0;
    virtual void mostrarDatos() const = 0;
};

// Triangulo general
class Triangulo : public Figura {
protected:
    double ladoA;
    double ladoB;
    double ladoC;

public:
    Triangulo(double a, double b, double c, string n = "Triangulo")
        : Figura(n), ladoA(a), ladoB(b), ladoC(c) {}

    double calcularPerimetro() const override {
        return ladoA + ladoB + ladoC;
    }

    double calcularArea() const override {
        double s = calcularPerimetro() / 2.0;
        double radicando = s * (s - ladoA) * (s - ladoB) * (s - ladoC);
        return (radicando > 0.0) ? sqrt(radicando) : 0.0;
    }

    void mostrarDatos() const override {
        cout << nombre << " | Lados: a=" << ladoA << ", b=" << ladoB << ", c=" << ladoC
             << " | Area: " << calcularArea()
             << " | Perimetro: " << calcularPerimetro() << endl;
    }
};

// Triangulo equilatero (hereda de Triangulo)
class Equilatero : public Triangulo {
private:
    double lado;

public:
    Equilatero(double a)
        : Triangulo(a, a, a, "Triangulo Equilatero"), lado(a) {}

    double calcularArea() const override {
        return (sqrt(3.0) / 4.0) * lado * lado;
    }

    double calcularPerimetro() const override {
        return 3.0 * lado;
    }

    void mostrarDatos() const override {
        cout << nombre << " | Lado: " << lado
             << " | Area: " << calcularArea()
             << " | Perimetro: " << calcularPerimetro() << endl;
    }
};

// Triangulo rectangulo (hereda de Triangulo; catetos a y b, hipotenusa c = sqrt(a^2 + b^2))
class TRectangulo : public Triangulo {
private:
    double catetoA;
    double catetoB;
    double hipotenusa;

public:
    TRectangulo(double a, double b)
        : Triangulo(a, b, sqrt(a * a + b * b), "Triangulo Rectangulo"),
          catetoA(a), catetoB(b), hipotenusa(sqrt(a * a + b * b)) {}

    double calcularArea() const override {
        return (catetoA * catetoB) / 2.0;
    }

    double calcularPerimetro() const override {
        return catetoA + catetoB + hipotenusa;
    }

    void mostrarDatos() const override {
        cout << nombre << " | Catetos: a=" << catetoA << ", b=" << catetoB
             << " (hip=" << hipotenusa << ")"
             << " | Area: " << calcularArea()
             << " | Perimetro: " << calcularPerimetro() << endl;
    }
};

// Rectangulo
class Rectangulo : public Figura {
protected:
    double base;
    double altura;

public:
    Rectangulo(double b, double h, string n = "Rectangulo")
        : Figura(n), base(b), altura(h) {}

    double calcularArea() const override {
        return base * altura;
    }

    double calcularPerimetro() const override {
        return 2.0 * (base + altura);
    }

    void mostrarDatos() const override {
        cout << nombre << " | Base: " << base << ", Altura: " << altura
             << " | Area: " << calcularArea()
             << " | Perimetro: " << calcularPerimetro() << endl;
    }
};

// Cuadrado (hereda de Rectangulo)
class Cuadrado : public Rectangulo {
private:
    double lado;

public:
    Cuadrado(double l)
        : Rectangulo(l, l, "Cuadrado"), lado(l) {}

    double calcularArea() const override {
        return lado * lado;
    }

    double calcularPerimetro() const override {
        return 4.0 * lado;
    }

    void mostrarDatos() const override {
        cout << nombre << " | Lado: " << lado
             << " | Area: " << calcularArea()
             << " | Perimetro: " << calcularPerimetro() << endl;
    }
};

void limpiarBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

double leerDimensionPositiva(const string &etiqueta) {
    double valor;
    while (true) {
        cout << "Ingrese " << etiqueta << " (> 0): ";
        if (cin >> valor && valor > 0.0) {
            limpiarBuffer();
            return valor;
        }
        limpiarBuffer();
        cout << "Valor invalido. Debe ser un numero mayor que cero." << endl;
    }
}

bool cumpleDesigualdadTriangular(double a, double b, double c) {
    return (a + b > c) && (a + c > b) && (b + c > a);
}

int main() {
    Figura *figuras[MAX_FIGURAS];
    int total = 0;

    int opcion;
    do {
        cout << "\n==== GESTION DE FIGURAS =========" << endl;
        cout << "1. Registrar figura geometrica" << endl;
        cout << "2. Listar figuras registradas" << endl;
        cout << "3. Calcular el area de una figura" << endl;
        cout << "4. Calcular el perimetro de una figura" << endl;
        cout << "5. Calcular la suma de las areas" << endl;
        cout << "6. Mostrar la figura de mayor area" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            limpiarBuffer();
            cout << "Entrada invalida." << endl;
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1: {
                if (total >= MAX_FIGURAS) {
                    cout << "Capacidad maxima alcanzada." << endl;
                    break;
                }
                int tipo;
                cout << "\nTipo de figura:" << endl;
                cout << "1. Triangulo" << endl;
                cout << "2. Triangulo Equilatero" << endl;
                cout << "3. Triangulo Rectangulo" << endl;
                cout << "4. Rectangulo" << endl;
                cout << "5. Cuadrado" << endl;
                cout << "Seleccione tipo: ";
                if (!(cin >> tipo)) {
                    limpiarBuffer();
                    cout << "Tipo invalido." << endl;
                    break;
                }
                limpiarBuffer();

                if (tipo == 1) {
                    double a = leerDimensionPositiva("lado a");
                    double b = leerDimensionPositiva("lado b");
                    double c = leerDimensionPositiva("lado c");
                    if (!cumpleDesigualdadTriangular(a, b, c)) {
                        cout << "Error: no se cumple la desigualdad triangular." << endl;
                        break;
                    }
                    figuras[total++] = new Triangulo(a, b, c);
                    cout << "Triangulo registrado." << endl;
                } else if (tipo == 2) {
                    double l = leerDimensionPositiva("lado a");
                    figuras[total++] = new Equilatero(l);
                    cout << "Triangulo Equilatero registrado." << endl;
                } else if (tipo == 3) {
                    double a = leerDimensionPositiva("cateto a");
                    double b = leerDimensionPositiva("cateto b");
                    figuras[total++] = new TRectangulo(a, b);
                    cout << "Triangulo Rectangulo registrado." << endl;
                } else if (tipo == 4) {
                    double base = leerDimensionPositiva("base");
                    double altura = leerDimensionPositiva("altura");
                    figuras[total++] = new Rectangulo(base, altura);
                    cout << "Rectangulo registrado." << endl;
                } else if (tipo == 5) {
                    double lado = leerDimensionPositiva("lado");
                    figuras[total++] = new Cuadrado(lado);
                    cout << "Cuadrado registrado." << endl;
                } else {
                    cout << "Opcion de figura no valida." << endl;
                }
                break;
            }
            case 2: {
                if (total == 0) {
                    cout << "No hay figuras registradas." << endl;
                    break;
                }
                for (int i = 0; i < total; i++) {
                    cout << (i + 1) << ". ";
                    figuras[i]->mostrarDatos();
                }
                break;
            }
            case 3: {
                if (total == 0) {
                    cout << "No hay figuras registradas." << endl;
                    break;
                }
                int idx;
                cout << "Ingrese indice de figura (1 a " << total << "): ";
                cin >> idx;
                limpiarBuffer();
                if (idx >= 1 && idx <= total) {
                    cout << "Area: " << figuras[idx - 1]->calcularArea() << endl;
                } else {
                    cout << "Indice invalido." << endl;
                }
                break;
            }
            case 4: {
                if (total == 0) {
                    cout << "No hay figuras registradas." << endl;
                    break;
                }
                int idx;
                cout << "Ingrese indice de figura (1 a " << total << "): ";
                cin >> idx;
                limpiarBuffer();
                if (idx >= 1 && idx <= total) {
                    cout << "Perimetro: " << figuras[idx - 1]->calcularPerimetro() << endl;
                } else {
                    cout << "Indice invalido." << endl;
                }
                break;
            }
            case 5: {
                double suma = 0.0;
                for (int i = 0; i < total; i++) {
                    suma += figuras[i]->calcularArea();
                }
                cout << "Suma de las areas: " << suma << endl;
                break;
            }
            case 6: {
                if (total == 0) {
                    cout << "No hay figuras registradas." << endl;
                    break;
                }
                Figura *mayor = figuras[0];
                double maxArea = figuras[0]->calcularArea();
                for (int i = 1; i < total; i++) {
                    double areaAct = figuras[i]->calcularArea();
                    if (areaAct > maxArea) {
                        maxArea = areaAct;
                        mayor = figuras[i];
                    }
                }
                cout << "Figura con mayor area:" << endl;
                mayor->mostrarDatos();
                break;
            }
            case 0:
                cout << "Saliendo..." << endl;
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opcion != 0);

    for (int i = 0; i < total; i++) {
        delete figuras[i];
    }

    return 0;
}
