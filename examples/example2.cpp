#include "library.h"
#include <iostream>



double fun(double T, double a, double b) {
    return -1*a*(pow(T,4)-b);
}

double long accurateFun(double t) {
    return 23670000.0/pow((1000000000000 + 278492862123 * t),1.0/3.0);
}

int main() {
    std::cout<<"Przykład 2"<<std::endl;
    hello();
    double T0 = 2367.0;
    double b = 0;
    double a = 7 * pow(10,-12);
    double cooling_time = 2367.0; //seconds
    double starting_time = 0.0;
    int n = 10000;
    std::vector<double> x(n);
    std::vector<double> y(n);

    std::cout<<"\n1. Metoda Heuna"<<std::endl;
    metodaHeuna(n, starting_time, cooling_time, T0, a, b, fun, accurateFun);
    std::cout<<"\n2. Metoda Punktu Środkowego"<<std::endl;
    metodaPunktuSrodkowego(n, starting_time, cooling_time, T0, a, b, fun, accurateFun);
    std::cout<<"\n3. Metoda Rungego-Kutty"<<std::endl;
    metodaRungegoKutty(n, starting_time, cooling_time, T0, a, b, fun, accurateFun);


    return 0;
}
