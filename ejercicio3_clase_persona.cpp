#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cstdlib>
using namespace std;

class Persona {
private:
    string nombre;
    int anios, meses, dias;

public:
    Persona(const string& n, int a, int m, int d) : nombre(n), anios(a), meses(m), dias(d) {
        if (a < 0 || a > 120 || m < 0 || m > 11 || d < 0 || d > 29)
            throw out_of_range("Edad no valida (anios 0-120, meses 0-11, dias 0-29)");
    }

    int totalDias() const {
        return anios * 360 + meses * 30 + dias;
    }

    static string formato(int total) {
        ostringstream texto;
        texto << total / 360 << " anios, " << total % 360 / 30 << " meses, " << total % 30 << " dias";
        return texto.str();
    }

    int operator+(const Persona& p) const {
        return totalDias() + p.totalDias();
    }

    int operator-(const Persona& p) const {
        return abs(totalDias() - p.totalDias());
    }

    bool operator==(const Persona& p) const {
        return totalDias() == p.totalDias();
    }

    friend ostream& operator<<(ostream& salida, const Persona& p) {
        return salida << p.nombre << ": " << formato(p.totalDias());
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

Persona leerPersona(const string& titulo) {
    cout << titulo << endl;
    string nombre = leerLinea("  Nombre: ");
    int a = leerEntero("  Anios: ");
    int m = leerEntero("  Meses: ");
    int d = leerEntero("  Dias: ");
    return Persona(nombre, a, m, d);
}

int main() {
    try {
        Persona p1 = leerPersona("Primera persona");
        Persona p2 = leerPersona("Segunda persona");
        cout << "\n" << p1 << "\n" << p2 << endl;
        cout << "Suma de edades: " << Persona::formato(p1 + p2) << endl;
        cout << "Diferencia de edades: " << Persona::formato(p1 - p2) << endl;
        cout << (p1 == p2 ? "Tienen la misma edad" : "Tienen distinta edad") << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
