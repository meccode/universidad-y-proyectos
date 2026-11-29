#include <iostream>
#include <cmath>

using namespace std;

class Punto {
private:
    double x;
    double y;

public:
    Punto(double xVal = 0.0, double yVal = 0.0) : x(xVal), y(yVal) {}

    double getX() const { return x; }
    double getY() const { return y; }

    void setX(double xVal) { x = xVal; }
    void setY(double yVal) { y = yVal; }
    void setXY(double xVal, double yVal) {
        x = xVal;
        y = yVal;
    }

    double distancia(const Punto& otro) const {
        double dx = otro.x - x;
        double dy = otro.y - y;
        return sqrt(dx * dx + dy * dy);
    }

    void mostrarPunto() const {
        cout << "(" << x << ", " << y << ")";
    }
};

class Poligono {
private:
    Punto* vertices;
    int cant;
    bool valido;

public:
    Poligono(const Punto* arrPuntos, int n) : vertices(nullptr), cant(0), valido(false) {
        if (arrPuntos == nullptr || n < 3) {
            cout << "Advertencia: Un poligono requiere al menos 3 vertices." << endl;
            return;
        }

        cant = n;
        vertices = new Punto[cant];
        for (int i = 0; i < cant; i++) {
            vertices[i] = arrPuntos[i];
        }
        valido = true;
    }

    ~Poligono() {
        delete[] vertices;
        vertices = nullptr;
    }

    int numVertices() const {
        return valido ? cant : 0;
    }

    void trasladar(double dx, double dy) {
        if (!valido) return;
        for (int i = 0; i < cant; i++) {
            vertices[i].setX(vertices[i].getX() + dx);
            vertices[i].setY(vertices[i].getY() + dy);
        }
    }

    void escalar(double sx, double sy) {
        if (!valido) return;
        for (int i = 0; i < cant; i++) {
            vertices[i].setX(vertices[i].getX() * sx);
            vertices[i].setY(vertices[i].getY() * sy);
        }
    }

    double perimetro() const {
        if (!valido || cant < 3) return 0.0;

        double total = 0.0;
        for (int i = 0; i < cant - 1; i++) {
            total += vertices[i].distancia(vertices[i + 1]);
        }
        // Cierra el polígono uniendo el último vértice con el primero
        total += vertices[cant - 1].distancia(vertices[0]);
        return total;
    }

    void mostrarVertices() const {
        if (!valido) {
            cout << "Poligono no valido." << endl;
            return;
        }
        for (int i = 0; i < cant; i++) {
            vertices[i].mostrarPunto();
            if (i < cant - 1) cout << " - ";
        }
        cout << endl;
    }
};

int main() {
    Punto trianguloPts[3] = {
        Punto(0.0, 0.0),
        Punto(3.0, 0.0),
        Punto(0.0, 4.0)
    };

    Poligono pol(trianguloPts, 3);
    cout << "vertices iniciales: ";
    pol.mostrarVertices();
    cout << "Numero de vetices: " << pol.numVertices() << endl;
    cout << "Perimetro inicial : " << pol.perimetro() << endl;

    pol.trasladar(2.0, 1.0);
    cout << "Trasladado (+2,+1): ";
    pol.mostrarVertices();

    pol.escalar(2.0, 2.0);
    cout << "Escalado (x2,y2): ";
    pol.mostrarVertices();
    cout << "Perimetro final   : " << pol.perimetro() << endl;

    return 0;
}