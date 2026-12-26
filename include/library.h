#ifndef BIBLIOTEKA_NUMERYCZNA_LIBRARY_H
#define BIBLIOTEKA_NUMERYCZNA_LIBRARY_H

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#define ACCURACY 1e-6

using namespace std;

void hello();

struct Node {
    float value;
    Node* next;
};

// =============== Interpolacja Lagrange'a ===============
void addNode(Node*& list, float value);
void displayListsInCollumns(Node* list1, Node* list2);
int length(Node* list);
float valueOfInterpol(Node* x, int interval, float usrPoint, float* tabOfX, float* tabOfY);
void fillListsFromFile(fstream& inputFile, Node*& x, Node*& y);
void fillTabsWithMainNodes(Node* x, Node* y, int interval, float* tabOfX, float* tabOfY);
void userInputInterpolation(Node* x, int interval, float* tabOfX, float* tabOfY);
vector<vector<float>> countInterpolValues(Node* x, Node* y, float* tabOfX, float* tabOfY, int interval);
template<typename T>
void listsToVectors(Node* xi, Node* yi, vector<T>& x, vector<T>& y) {
    while (xi != nullptr && yi != nullptr) {
        x.push_back(static_cast<T>(xi->value));
        y.push_back(static_cast<T>(yi->value));
        xi = xi->next;
        yi = yi->next;
    }
}

template<typename T>
void squareError(vector<T> interValues, vector<T> betweenY, int interval) {
    T difference = 0;
    T sumOfSquares = 0;

    for (int i = 0; i < interValues.size(); i++) {
        difference = betweenY[i] - interValues[i];
        difference *= difference;
        sumOfSquares += difference;
    }

    T meanSquareError = sumOfSquares / interValues.size();

    cout << "Średni błąd kwadratowy dla interwału = " << interval
         << ", wynosi: " << meanSquareError << endl;
}

// =============== Interpolacja Newton'a ===============
void fillListsFromFile2(fstream& inputFile, Node*& x, Node*& y);
void fillVecsWithMainNodes(Node* x, Node* y, int interval, vector<double>& mainX, vector<double>& mainY);
double calcInterValue(vector<double> NewtonFactors, double x, vector<double> mainX);
vector<double> interpolacjaNewtona(vector<double> mainX, vector<double> mainY, Node* x);

// =============== Rozwiązywanie układów równań - metoda eliminacji gaussa ===============
// a - macierz n x n albo n x (n+1) z dopisaną kolumną wyrazów wolnych
// dla macierzy osobliwej wypisuje komunikat i zwraca wektor zer
void display(vector<vector<double>> a);
int findMaxInCol(vector<vector<double>> a, int i, int j, int n);
void swapRows(vector<vector<double>> &a, int i, int row);
void multiplyRow(vector<vector<double>> &a, int i, int x, double multiplier);
vector<double> gaussElimination(int n, vector<vector<double>> a, vector<double> b);

// =============== Rozwiązywanie układów równań - metoda dekompozycji L i U ===============
vector<double> solveLUDecomp(int n, vector<vector<double>> a, vector<double> b);

// =============== Całkowanie numeryczne wielomianów - metoda trapezów, prostokątów i Simpsona ===============
// factors - współczynniki wielomianu od wyrazu wolnego, N - stopień wielomianu, k - liczba podprzedziałów
double horPolyValue (double x, Node* factors, int n);
double obliczBlad(double refValue, double x);
vector<double>  metodaTrapezów(Node* factors, double a, double b, int N, int k);
vector<double> metodaProstokątów(Node* factors, double a, double b, int N, int k);
vector<double> metodaSimpsona(Node* factors, double a, double b, int N, int k);

// =============== Całkowanie metodą kwadratury Gaussa dla 2,3 i 4 węzłów ===============
// k - liczba podprzedziałów
double kwadraturaGaussa2(int k, double a1, double b1, double (*fun)(double));
double kwadraturaGaussa3(int k, double a1, double b1, double (*fun)(double));
double kwadraturaGaussa4(int k, double a1, double b1, double (*fun)(double));

// =============== Aproksymacja ===============
// n - liczba współczynników wielomianu (stopień + 1)
double jednomian(int power, double x);
double SimpsonFun(double a, double b, int power, double (*fun)(double));
double SimpsonJednomianowy(double a, double b, int power);
void createSystemOfEquations(vector<vector<double>> &A, vector<double> &B, int n, double a, double b, double (*fun)(double));
vector<double> aproksymacja(int n, vector<vector<double>> A, vector<double> B);

// =============== Rozwiązywanie równań różniczkowych - Metoda Eulera ===============
// wszystkie metody zwracają {czasy, wartości}, po n+1 elementów (punkt startowy + n kroków)
std::vector<std::vector<double>> EulerDiffSolver(double cooling_time, double starting_time, int n, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double));

// =============== Rozwiązywanie równań różniczkowych liniowych metodami Heuna, Punktu Środkowego i Rungego-Kutty ===============
std::vector<std::vector<double>> metodaHeuna(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double));
std::vector<std::vector<double>> metodaPunktuSrodkowego(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double));
std::vector<std::vector<double>> metodaRungegoKutty(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double));

// =============== Rozwiązywanie równań nieliniowych metodami Bisekcji, Newtona (analitycznie i numerycznie) oraz Siecznych ===============
std::vector<double> MetodaBisekcji(double aBis, double bBis, double(*fun)(double));
std::vector<double> NewtonAnalitycal(std::vector<double> potSol, double (*fun)(double), double (*derivative)(double));
std::vector<double> NewtonNumerical(std::vector<double> potSol, double (*fun)(double), double (*numerical_derivative)(double (*func)(double), double, double));
std::vector<double> metodaSiecznych(std::vector<double> potSol, double(*fun)(double));


#endif //BIBLIOTEKA_NUMERYCZNA_LIBRARY_H