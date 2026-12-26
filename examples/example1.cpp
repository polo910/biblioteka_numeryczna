#include "library.h"
#include <cstdlib>
#include <iostream>

// dokładna wartość całki z funkcji fun1 na przedziale [1, 4.764798248]
#define REF (-10.1010101105917)

using namespace std;

double fun1(double x) {
    return pow(x,2) * pow(sin(x),3);
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul"); // polskie znaki w konsoli Windowsa
#endif

    cout<<"Przykład 1 - kwadratura Gaussa"<<endl;
    hello();

    double a = 1.0;
    double b = 4.764798248;

    cout<<"Całka z x^2 * sin(x)^3 na przedziale ["<<a<<", "<<b<<"]"<<endl;

    // k - na ile części dzielimy przedział całkowania
    for (int k = 1; k <= 100; k *= 10) {
        double wynik2 = kwadraturaGaussa2(k, a, b, fun1);
        double wynik3 = kwadraturaGaussa3(k, a, b, fun1);
        double wynik4 = kwadraturaGaussa4(k, a, b, fun1);

        cout<<"\nk = "<<k<<endl;
        cout<<"2 węzły: "<<wynik2<<", błąd = "<<abs(wynik2-REF)<<endl;
        cout<<"3 węzły: "<<wynik3<<", błąd = "<<abs(wynik3-REF)<<endl;
        cout<<"4 węzły: "<<wynik4<<", błąd = "<<abs(wynik4-REF)<<endl;
    }
    return 0;
}
