#include <iostream>
#include <string>
#include <cmath>

using namespace std;

class Figura{
   protected:
   string color ;
   public:
   Figura(string color): color(color){
    // Constructor de la clase Figura
   }
};
class Circulo : public Figura {
    private:
        double radio;
        const double PI= 3.1415;
    public:
        Circulo ( string color , double r) : Figura(color), radio (r){
        //constructor de circulo 
        }
    double calcularPerimetro() const { 
        // const indica que el metodo no modifica los atributos del objeto
        return 2.0 * PI * radio;
    }
    double calcularArea() const {
        return PI * radio * radio;
    }

   void mostrarInfo() const {
    cout << "circulo"; cout << " color: " << color << " radio: " << radio << endl;
    cout << " Area: " << calcularArea()<< endl;
    cout << "perimetro: " << calcularPerimetro() << endl;
}
};
class Rectangulo : public Figura {
private:
    double base;
    double altura;

public:
    Rectangulo(string col, double b, double h) : Figura(col), base(b), altura(h) {}

    double calcularArea() const {
        return base * altura;
    }

    double calcularPerimetro() const {
        return 2.0 * (base + altura);
    }

    void mostrarInfo() const {
        cout << "--- Rectangulo ---" << endl;
        cout << "Color: " << color << " | Base: " << base << " | Altura: " << altura << endl;
        cout << "Area: " << calcularArea() << endl;
        cout << "Perimetro: " << calcularPerimetro() << endl;
    }
};

class Triangulo : public Figura {
private:
    double base;
    double altura;
    string tipo;

public:
    Triangulo(string col, double b, double h, string tip)
        : Figura(col), base(b), altura(h), tipo(tip) {}

    double calcularArea() const {
        return (base * altura) / 2.0;
    }

    void mostrarInfo() const {
        cout << "--- Triangulo ---" << endl;
        cout << "Color: " << color << " | Tipo: " << tipo
             << " | Base: " << base << " | Altura: " << altura << endl;
        cout << "Area: " << calcularArea() << endl;
    }
};

int main() {
    Circulo c("Azul", 5.0);
    Rectangulo r("Verde", 6.0, 4.0);
    Triangulo t("Amarillo", 8.0, 5.0, "Isosceles");

    c.mostrarInfo();
    cout << endl;
    r.mostrarInfo();
    cout << endl;
    t.mostrarInfo();

    return 0;
}