// Justificación de funciones no miembro: ver líneas 26-31 y 76-94.
// Es necesaria cuando el operando izquierdo no es un objeto de Vector
// (como en "4.0f * v1", donde el operando izquierdo es float) o cuando el
// operando izquierdo es un flujo de E/S ("cin >> v1" o "cout << v1",
// donde el operando izquierdo es istream/ostream y no se modifica esa clase).

#include <iostream>
#include <limits>

using namespace std;

// Error: Vector se usaba en main antes de estar declarado.
// Solución: definir la clase antes de main.
class Vector {
private:
    float x;
    float y;

public:
    Vector(float x = 0.0f, float y = 0.0f);

    // Operadores binarios heredados del Ejemplo 1
    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;

    // Operador unario heredado del Ejemplo 1
    Vector operator-() const;

    // Multiplicación por un escalar a la derecha: v * k
    Vector operator*(float k) const;

    // Producto escalar: a . b = ax*bx + ay*by
    float operator*(const Vector& v) const;

    // Suma y resta con asignación
    Vector& operator+=(const Vector& v);
    Vector& operator-=(const Vector& v);

    // Multiplicación por un escalar a la izquierda: k * v (función no miembro amiga)
    // Necesaria porque el operando izquierdo es float y no un objeto Vector.
    friend Vector operator*(float k, const Vector& v);

    // Entrada y salida
    // Necesarias como funciones no miembro porque el operando izquierdo es ostream/istream.
    friend ostream& operator<<(ostream& os, const Vector& v);
    friend istream& operator>>(istream& is, Vector& v);
};

// Constructor
Vector::Vector(float x, float y) : x(x), y(y) {}

// Suma y resta de vectores
Vector Vector::operator+(const Vector& v) const {
    return Vector(x + v.x, y + v.y);
}

Vector Vector::operator-(const Vector& v) const {
    return Vector(x - v.x, y - v.y);
}

// Negación unaria
Vector Vector::operator-() const {
    return Vector(-x, -y);
}

// Multiplicación por escalar (Vector * float)
Vector Vector::operator*(float k) const {
    return Vector(x * k, y * k);
}

// Producto escalar (Vector * Vector)
float Vector::operator*(const Vector& v) const {
    return (x * v.x) + (y * v.y);
}

// Suma con asignación (+=)
Vector& Vector::operator+=(const Vector& v) {
    x += v.x;
    y += v.y;
    return *this;
}

// Resta con asignación (-=)
Vector& Vector::operator-=(const Vector& v) {
    x -= v.x;
    y -= v.y;
    return *this;
}

// Multiplicación por escalar (float * Vector)
// Función no miembro para permitir "escalar * vector" (ej. 4.0f * v1).
Vector operator*(float k, const Vector& v) {
    return Vector(k * v.x, k * v.y);
}

// Salida
// Función no miembro porque el primer operando es ostream (cout).
ostream& operator<<(ostream& os, const Vector& v) {
    os << "(" << v.x << ", " << v.y << ")";
    return os;
}

// Entrada
// Función no miembro porque el primer operando es istream (cin) y modifica v.
istream& operator>>(istream& is, Vector& v) {
    is >> v.x >> v.y;
    return is;
}

int main() {
    Vector v1(3.0f, 1.0f), v2(1.0f, 2.0f), res;
    int opcion = 0;

    do {
        cout << "\n=== MENU VECTOR ===" << endl;
        cout << "1. Ingresar componentes de v1 y v2 (>>)" << endl;
        cout << "2. Multiplicacion por escalar (v1 * k y k * v1)" << endl;
        cout << "3. Producto escalar (v1 * v2)" << endl;
        cout << "4. Suma con asignacion (v1 += v2)" << endl;
        cout << "5. Resta con asignacion (v1 -= v2)" << endl;
        cout << "6. Mostrar vectores actuales (v1 y v2)" << endl;
        cout << "7. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada no valida. Intente de nuevo." << endl;
            continue;
        }

        switch (opcion) {
            case 1: {
                cout << "Ingrese x e y para v1 (separados por espacio): ";
                cin >> v1;
                cout << "Ingrese x e y para v2 (separados por espacio): ";
                cin >> v2;
                break;
            }
            case 2: {
                float k;
                cout << "Ingrese el escalar k: ";
                cin >> k;
                res = v1 * k;
                cout << "v1 * " << k << " = " << res << endl;
                res = k * v1;
                cout << k << " * v1 = " << res << endl;
                v2 = v1 * 4.0f;
                cout << "Prueba v2 = v1 * 4 -> " << v2 << endl;
                v2 = 4.0f * v1;
                cout << "Prueba v2 = 4 * v1 -> " << v2 << endl;
                break;
            }
            case 3: {
                float productoEscalar = v1 * v2;
                cout << "Producto escalar " << v1 << " * " << v2 << " = " << productoEscalar << endl;
                break;
            }
            case 4: {
                v1 += v2;
                cout << "Tras v1 += v2 -> v1 = " << v1 << endl;
                break;
            }
            case 5: {
                v1 -= v2;
                cout << "Tras v1 -= v2 -> v1 = " << v1 << endl;
                break;
            }
            case 6: {
                cout << "v1 = " << v1 << " | v2 = " << v2 << endl;
                break;
            }
            case 7: {
                cout << "Saliendo del programa..." << endl;
                break;
            }
            default: {
                cout << "Opcion no valida." << endl;
                break;
            }
        }
    } while (opcion != 7);

    return 0;
}