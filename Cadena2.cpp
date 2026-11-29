#include <iostream>
#include <sting >
#include <limits>

using namespace std;

class Cadena {
    private:
    string texto;
    public:
    Cadena(string texto = "");
    int longitud ();

    // concatena 
    Cadena operator+(const Cadena& c ) const ;

    // tabla de comparacion de cadenas
    bool operator == (const Cadena& c) const;
    bool operator!= (const Cadena& c) const;
    bool operator>(const Cadena &c) const;
    bool operator<= ( const Cadena &c) const;
    bool operator >= (const Cadena &c) const ;

    // operador unario: trues si esta vacia
    bool operator!() const ;
    // operador de subindice con validacion de rango
    char operator[] ( int i) const ;
    // entrada y salida 
    friend ostream& operator << (ostream& os , const Cadena& c );
    friend istream& operator >>(istream& is ; Cadena c);
};
