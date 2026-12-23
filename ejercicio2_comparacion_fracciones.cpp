#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cstdlib>
using namespace std;

class Fraccion {
private:
    long long num, den;

    static long long mcd(long long a, long long b) {
        return b == 0 ? llabs(a) : mcd(b, a % b);
    }

public:
    Fraccion(long long n = 0, long long d = 1) : num(n), den(d) {
        if (den == 0)
            throw invalid_argument("El denominador no puede ser cero");
        if (den < 0) {
            num = -num;
            den = -den;
        }
        long long divisor = mcd(num, den);
        num /= divisor;
        den /= divisor;
    }

    Fraccion operator+(const Fraccion& f) const {
        return Fraccion(num * f.den + f.num * den, den * f.den);
    }

    Fraccion operator-(const Fraccion& f) const {
        return Fraccion(num * f.den - f.num * den, den * f.den);
    }

    Fraccion operator/(const Fraccion& f) const {
        if (f.num == 0)
            throw runtime_error("No se puede dividir entre una fraccion igual a cero");
        return Fraccion(num * f.den, den * f.num);
    }

    bool operator==(const Fraccion& f) const {
        return num == f.num && den == f.den;
    }

    bool operator<(const Fraccion& f) const {
        return num * f.den < f.num * den;
    }

    friend ostream& operator<<(ostream& salida, const Fraccion& f) {
        return salida << f.num << "/" << f.den;
    }
};

string leerLinea(const string& mensaje) {
    cout << mensaje;
    string linea;
    if (!getline(cin, linea)) {
        cout << endl;
        exit(0);
    }
    return linea;
}

int leerEntero(const string& mensaje) {
    istringstream flujo(leerLinea(mensaje));
    int valor;
    char sobrante;
    if (!(flujo >> valor) || (flujo >> sobrante))
        throw invalid_argument("Debe ingresar un numero entero");
    return valor;
}

Fraccion leerFraccion(const string& titulo) {
    cout << titulo << endl;
    int n = leerEntero("  Numerador: ");
    int d = leerEntero("  Denominador: ");
    if (abs((long long)n) > 10000 || abs((long long)d) > 10000)
        throw out_of_range("Use valores entre -10000 y 10000");
    return Fraccion(n, d);
}

int main() {
    try {
        Fraccion f1 = leerFraccion("Primera fraccion");
        Fraccion f2 = leerFraccion("Segunda fraccion");
        if (f1 == f2)
            cout << "Las fracciones son equivalentes" << endl;
        else if (f1 < f2)
            cout << f1 << " es menor que " << f2 << endl;
        else
            cout << f2 << " es menor que " << f1 << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
