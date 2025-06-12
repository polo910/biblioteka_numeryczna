#include "library.h"
#include <fstream>
#include <vector>
#include <iostream>
#define REF1 (-10.101)
#define REF2 (-9876.54)
#define REF3 (527.27619047619)
using namespace std;
auto fun1(auto x) {
    return pow(x,2) * pow(sin(x),3);
}
int main() {
    std::cout<<"Przykład 1"<<std::endl;
    hello();

    double b1 = 4.764798248;
    double a1 = 1.0;

    vector<int> liczba_wezlow;
    vector<double> bT2, bT3, bT4;

    for (int i = 10; i <=100; i++) {
        liczba_wezlow.push_back(i);
    }
    double BigSum1, BigSum2, BigSum3;

    //cout<<"Trygonomoteryczna:\n";
    for (int a = 10; a <=100; a++) {
        double k = static_cast<double>(a);

        // 2 punkty kwadratury z zagęszczeniem
        BigSum1 = kwadraturaGaussa2(k, a1, b1, fun1);
        bT2.push_back(abs(BigSum1-REF2));

        // 3 punkty kwadratury z zagęszczeniem
        BigSum2 = kwadraturaGaussa3(k, a1, b1, fun1);
        bT3.push_back(abs(BigSum2-REF1));

        // 4 punkty kwadratury z zagęszczeniem
        BigSum3 = kwadraturaGaussa4(k, a1, b1, fun1);
        bT4.push_back(abs(BigSum3-REF1));
    }
    cout << "Funkcja trygonometryczna:" << endl;
    cout << "2 węzły: " << BigSum1 << ", błąd = " << abs(BigSum1-REF1) << endl;
    cout << "3 węzły: " << BigSum2 << ", błąd = " << abs(BigSum2-REF1) << endl;
    cout << "4 węzły: " << BigSum3 << ", błąd = " << abs(BigSum3-REF1) << endl;
    return 0;
}
