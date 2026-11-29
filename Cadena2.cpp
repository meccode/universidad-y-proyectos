#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Cadena {
    protected:
    string texto;
    public:
    Cadena(string texto = "");
    int longitud ();

    // concatena 
    Cadena operator+(const Cadena& c ) const ;

    // tabla de comparacion de cadenas
    bool operator == (const Cadena& c) const;
    bool operator!= (const Cadena& c) const;
    bool operator< (const Cadena& c) const;
    bool operator>(const Cadena &c) const;
    bool operator<= ( const Cadena &c) const;
    bool operator >= (const Cadena &c) const ;

    // operador unario: trues si esta vacia
    bool operator!() const ;
    // operador de subindice con validacion de rango
    char operator[] ( int i) const ;
    // entrada y salida 
    friend ostream& operator << (ostream& os , const Cadena& c );
    friend istream& operator >>(istream& is , Cadena& c);
};

// Definicion 

// constructor 
Cadena :: Cadena(string texto ) : texto (texto){}

int Cadena:: longitud(){
    // metdoo para ver la longitud de la cadena
    return static_cast<int> ( texto.length());
}
Cadena Cadena :: operator +(const Cadena &c) const {
    return Cadena ( texto + c.texto ) ;
    // &c copia el valor de c y se la suma a la otra cadena

}
// Operadores relacionales 
bool Cadena::operator==(const Cadena& c) const {
    return texto == c.texto;
}

bool Cadena::operator!=(const Cadena& c) const {
    return texto != c.texto;
}

bool Cadena::operator < (const Cadena& c) const {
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
    cout << " menu" << endl;
    cout << " 1. ingresas cadenas " << endl;
    cout << "2. Concatenar" << endl;
    cout << "3. Comparar " << endl;
    cout << "4. vacio?" << endl;
    cout << "5. caracter individual " << endl;
    cout << "6.longitud" << endl;
    cout << "7. Salir" << endl;
    cout << "Seleccione una opcion: ";
}
int main () {
    Cadena c1, c2;
    int opcion = 0 ;
    do {
        mostrarMenu();
        if (!( cin >> opcion) ){
            cin.clear();
            //  limpia
            cin.ignore(numeric_limits<streamsize>:: max(), '\n');
            // ignora '\n' el usar el cin , para que no se lea una linea vacia
            cout << "Entrada no valida. intente de nuevo " << endl ;
            continue;


        }
         cin.ignore(numeric_limits<streamsize>:: max(), '\n');
         switch ( opcion ) {
            case 1:{
                cout << " ingrese la cadena 1: ";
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
    }while (opcion != 7);
    return 0;
}