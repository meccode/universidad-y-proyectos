#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Cadena {
private:
    string texto;

public:
    Cadena(string texto = "");
    int longitud();

    // Concatenación
    Cadena operator+(const Cadena& c) const;

    // Comparación lexicográfica
    bool operator==(const Cadena& c) const;
    bool operator!=(const Cadena& c) const;
    bool operator<(const Cadena& c) const;
    bool operator>(const Cadena& c) const;
    bool operator<=(const Cadena& c) const;
    bool operator>=(const Cadena& c) const;

    // Operador unario: true si está vacía
    bool operator!() const;

    // Operador de subíndice con validación de rango
    char operator[](int i) const;

    // Entrada y salida
    friend ostream& operator<<(ostream& os, const Cadena& c);
    friend istream& operator>>(istream& is, Cadena& c);
};

// Constructor
Cadena::Cadena(string texto) : texto(texto) {}

// Longitud de la cadena
int Cadena::longitud() {
    return static_cast<int>(texto.length());
}

// Concatenación sin modificar las cadenas originales
Cadena Cadena::operator+(const Cadena& c) const {
    return Cadena(texto + c.texto);
}

// Operadores relacionales (orden lexicográfico)
bool Cadena::operator==(const Cadena& c) const {
    return texto == c.texto;
}

bool Cadena::operator!=(const Cadena& c) const {
    return texto != c.texto;
}

bool Cadena::operator<(const Cadena& c) const {
    return texto < c.texto;
}

bool Cadena::operator>(const Cadena& c) const {
    return texto > c.texto;
}

bool Cadena::operator<=(const Cadena& c) const {
    return texto <= c.texto;
}

bool Cadena::operator>=(const Cadena& c) const {
    return texto >= c.texto;
}

// Operador unario !
bool Cadena::operator!() const {
    return texto.empty();
}

// Operador de subíndice []
char Cadena::operator[](int i) const {
    if (i < 0 || i >= static_cast<int>(texto.length())) {
        cout << "Índice no válido" << endl;
        return '\0';
    }
    return texto[i];
}

// Salida
ostream& operator<<(ostream& os, const Cadena& c) {
    os << c.texto;
    return os;
}

// Entrada (admite espacios y líneas vacías)
istream& operator>>(istream& is, Cadena& c) {
    getline(is, c.texto);
    return is;
}

void mostrarMenu() {
    cout << "\n=== MENU CADENA ===" << endl;
    cout << "1. Ingresar cadenas (>>)" << endl;
    cout << "2. Concatenar cadenas (+)" << endl;
    cout << "3. Comparar cadenas (==, !=, <, >, <=, >=)" << endl;
    cout << "4. Determinar si una cadena esta vacia (!)" << endl;
    cout << "5. Acceder a un caracter individual ([])" << endl;
    cout << "6. Determinar la longitud (longitud())" << endl;
    cout << "7. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

int main() {
    Cadena c1, c2;
    int opcion = 0;

    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada no valida. Intente de nuevo." << endl;
            continue;
        }
        // Limpiar salto de línea pendiente antes de usar getline en >>
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                cout << "Ingrese la cadena 1: ";
                cin >> c1;
                cout << "Ingrese la cadena 2: ";
                cin >> c2;
                break;
            }
            case 2: {
                Cadena resultado = c1 + c2;
                cout << "Concatenacion (c1 + c2): " << resultado << endl;
                cout << "c1 original: \"" << c1 << "\" | c2 original: \"" << c2 << "\"" << endl;
                break;
            }
            case 3: {
                cout << boolalpha;
                cout << "c1 == c2 : " << (c1 == c2) << endl;
                cout << "c1 != c2 : " << (c1 != c2) << endl;
                cout << "c1 <  c2 : " << (c1 <  c2) << endl;
                cout << "c1 >  c2 : " << (c1 >  c2) << endl;
                cout << "c1 <= c2 : " << (c1 <= c2) << endl;
                cout << "c1 >= c2 : " << (c1 >= c2) << endl;
                cout << noboolalpha;
                break;
            }
            case 4: {
                cout << boolalpha;
                cout << "!c1 (c1 vacia): " << (!c1) << endl;
                cout << "!c2 (c2 vacia): " << (!c2) << endl;
                cout << noboolalpha;
                break;
            }
            case 5: {
                int sel, idx;
                cout << "Elija cadena (1 para c1, 2 para c2): ";
                cin >> sel;
                cout << "Ingrese el indice (desde 0): ";
                cin >> idx;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                char ch = (sel == 2) ? c2[idx] : c1[idx];
                if (ch != '\0') {
                    cout << "Caracter en indice " << idx << ": '" << ch << "'" << endl;
                }
                break;
            }
            case 6: {
                cout << "Longitud de c1: " << c1.longitud() << endl;
                cout << "Longitud de c2: " << c2.longitud() << endl;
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