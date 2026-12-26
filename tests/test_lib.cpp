#include "library.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <fstream>

class TestRunner {
private:
    int totalTests = 0;
    int passedTests = 0;

public:
    void runTest(const std::string& testName, bool condition) {
        totalTests++;
        if (condition) {
            std::cout << "[PASSED] " << testName << std::endl;
            passedTests++;
        } else {
            std::cout << "[FAILED] " << testName << std::endl;
        }
    }

    void printSummary() {
        std::cout << "\n=== PODSUMOWANIE TESTÓW ===" << std::endl;
        std::cout << "Przeszło: " << passedTests << "/" << totalTests << " testów" << std::endl;
        if (passedTests == totalTests) {
            std::cout << "Wszystkie testy przeszły pomyślnie! ✓" << std::endl;
        } else {
            std::cout << "Nie wszystkie testy przeszły pomyślnie. ✗" << std::endl;
        }
    }

    bool allPassed() {
        return passedTests == totalTests;
    }
};


TestRunner testRunner;

void testAddNode() {
    std::cout << "\n--- Testy dla addNode() ---" << std::endl;

    // Test 1 - dodawanie do pustej listy
    Node* list1 = nullptr;
    addNode(list1, 5.5f);
    testRunner.runTest("addNode - dodawanie do pustej listy",
                      list1 != nullptr && list1->value == 5.5f && list1->next == nullptr);

    // Test 2 - dodawanie do istniejącej listy
    addNode(list1, 10.2f);
    testRunner.runTest("addNode - dodawanie do istniejącej listy",
                      list1->next != nullptr && list1->next->value == 10.2f);

    // Cleanup
    delete list1->next;
    delete list1;
}

void testLength() {
    std::cout << "\n--- Testy dla length() ---" << std::endl;

    // Test 1 - pusta lista
    Node* emptyList = nullptr;
    testRunner.runTest("length - pusta lista",
                      length(emptyList) == 0);

    // Test 2 - lista z 3 elementami
    Node* list = nullptr;
    addNode(list, 1.0f);
    addNode(list, 2.0f);
    addNode(list, 3.0f);
    testRunner.runTest("length - lista z 3 elementami",
                      length(list) == 3);

    // Cleanup
    while (list != nullptr) {
        Node* temp = list;
        list = list->next;
        delete temp;
    }
}

void testValueOfInterpol() {
    std::cout << "\n--- Testy dla valueOfInterpol() ---" << std::endl;

    // Test 1 - interpolacja liniowa (2 punkty)
    Node* x = nullptr;
    addNode(x, 0.0f);
    addNode(x, 1.0f);
    addNode(x, 2.0f);
    addNode(x, 3.0f);
    addNode(x, 4.0f);
    addNode(x, 5.0f);
    float tabX[] = {0.0f, 1.0f,2.0f,3.0f,4.0f,5.0f};
    float tabY[] = {0.0f, 2.0f,4.0f,6.0f,8.0f,9.0f};
    float result1 = valueOfInterpol(x, 3, 3.5f, tabX, tabY);
    testRunner.runTest("valueOfInterpol - interpolacja liniowa w środku",
                      abs(result1 - 7.0f) < 0.001f);

    // Test 2 - interpolacja kwadratowa (3 punkty)
    float tabX2[] = {0.0f, 1.0f, 2.0f,3.0f,4.0f,5.0f};
    float tabY2[] = {0.0f, 1.0f, 4.0f,9.0f,16.0f,25.0f}; // y = x^2
    float result2 = valueOfInterpol(x, 2, 1.5f, tabX2, tabY2);
    testRunner.runTest("valueOfInterpol - interpolacja kwadratowa",
                      abs(result2 - 2.25f) < 0.01f);

    // Cleanup
    while (x != nullptr) {
        Node* temp = x;
        x = x->next;
        delete temp;
    }
}

void testFillListsFromFile() {
    std::cout << "\n--- Testy dla fillListsFromFile() ---" << std::endl;

    // Test 1 - tworzenie pliku testowego i wczytywanie
    std::ofstream testFile("test_data.txt");
    testFile << "xi: 1.0 2.0 3.0 \nf(xi): 2.0 4.0 6.0";
    testFile.close();

    std::fstream inputFile("test_data.txt", std::ios::in);
    Node* x = nullptr;
    Node* y = nullptr;
    fillListsFromFile(inputFile, x, y);
    inputFile.close();

    testRunner.runTest("fillListsFromFile - wczytywanie x i y",
                      length(x) == 3 && length(y) == 3 && x->value == 1.0f);

    // Test 2 - sprawdzenie poprawności wartości
    testRunner.runTest("fillListsFromFile - poprawność pierwszych wartości",
                      x->value == 1.0f && y->value == 2.0f);

    // Cleanup
    while (x != nullptr) {
        Node* temp = x;
        x = x->next;
        delete temp;
    }
    while (y != nullptr) {
        Node* temp = y;
        y = y->next;
        delete temp;
    }
    std::remove("test_data.txt");
}

void testFillTabsWithMainNodes() {
    std::cout << "\n--- Testy dla fillTabsWithMainNodes() ---" << std::endl;

    // Test 1 - wypełnianie tablic z intervalem 1
    Node* x = nullptr;
    Node* y = nullptr;
    addNode(x, 1.0f); addNode(x, 2.0f); addNode(x, 3.0f); addNode(x, 4.0f);
    addNode(y, 10.0f); addNode(y, 20.0f); addNode(y, 30.0f); addNode(y, 40.0f);

    float tabX[4], tabY[4];
    fillTabsWithMainNodes(x, y, 1, tabX, tabY);
    testRunner.runTest("fillTabsWithMainNodes - interval 1",
                      tabX[0] == 1.0f && tabX[1] == 2.0f && tabY[0] == 10.0f && tabY[1] == 20.0f);

    // Test 2 - wypełnianie tablic z intervalem 2
    float tabX2[2], tabY2[2];
    fillTabsWithMainNodes(x, y, 2, tabX2, tabY2);
    testRunner.runTest("fillTabsWithMainNodes - interval 2",
                      tabX2[0] == 1.0f && tabX2[1] == 3.0f && tabY2[0] == 10.0f && tabY2[1] == 30.0f);

    // Cleanup
    while (x != nullptr) { Node* temp = x; x = x->next; delete temp; }
    while (y != nullptr) { Node* temp = y; y = y->next; delete temp; }
}

void testCountInterpolValues() {
    std::cout << "\n--- Testy dla countInterpolValues() ---" << std::endl;

    // Test 1 - podstawowy test z prostymi wartościami
    Node* x = nullptr;
    Node* y = nullptr;
    addNode(x, 0.0f); addNode(x, 1.0f); addNode(x, 2.0f); addNode(x, 3.0f);
    addNode(y, 0.0f); addNode(y, 2.0f); addNode(y, 4.0f); addNode(y, 6.0f);

    float tabX[] = {0.0f, 2.0f};
    float tabY[] = {0.0f, 4.0f};
    vector<vector<float>> result = countInterpolValues(x, y, tabX, tabY, 2);

    testRunner.runTest("countInterpolValues - rozmiar zwracanego wektora",
                      result.size() == 3 && result[1].size() == 2);

    // Test 2 - sprawdzenie wartości między węzłami
    testRunner.runTest("countInterpolValues - wartości między węzłami",
                      result[1][0] == 1.0f && result[1][1] == 3.0f && result[2][0] == 2.0f && result[2][1] == 6.0f);

    // Cleanup
    while (x != nullptr) { Node* temp = x; x = x->next; delete temp; }
    while (y != nullptr) { Node* temp = y; y = y->next; delete temp; }
}

void testFillListsFromFile2() {
    std::cout << "\n--- Testy dla fillListsFromFile2() ---" << std::endl;

    // Test 1 - tworzenie pliku testowego i wczytywanie
    std::ofstream testFile("test_data2.txt");
    testFile << "dane xi: 1.0 2.0 3.0 \nf(xi): 2.0 4.0 6.0";
    testFile.close();

    std::fstream inputFile("test_data2.txt", std::ios::in);
    Node* x = nullptr;
    Node* y = nullptr;
    fillListsFromFile2(inputFile, x, y);
    inputFile.close();

    testRunner.runTest("fillListsFromFile2 - wczytywanie x i y",
                      length(x) == 3 && length(y) == 3 && x->value == 1.0f);

    // Test 2 - sprawdzenie poprawności ostatnich wartości
    Node* lastX = x;
    Node* lastY = y;
    while (lastX->next != nullptr) { lastX = lastX->next; lastY = lastY->next; }
    testRunner.runTest("fillListsFromFile2 - poprawność ostatnich wartości",
                      lastX->value == 3.0f && lastY->value == 6.0f);

    // Cleanup
    while (x != nullptr) { Node* temp = x; x = x->next; delete temp; }
    while (y != nullptr) { Node* temp = y; y = y->next; delete temp; }
    std::remove("test_data2.txt");
}

void testFillVecsWithMainNodes() {
    std::cout << "\n--- Testy dla fillVecsWithMainNodes() ---" << std::endl;

    // Test 1 - wypełnianie wektorów z intervalem 1
    Node* x = nullptr;
    Node* y = nullptr;
    addNode(x, 1.5f); addNode(x, 2.5f); addNode(x, 3.5f); addNode(x, 4.5f);
    addNode(y, 15.0f); addNode(y, 25.0f); addNode(y, 35.0f); addNode(y, 45.0f);

    vector<double> mainX, mainY;
    fillVecsWithMainNodes(x, y, 1, mainX, mainY);
    testRunner.runTest("fillVecsWithMainNodes - interval 1",
                      mainX.size() == 4 && mainY.size() == 4 && mainX[0] == 1.5 && mainY[0] == 15.0);

    // Test 2 - wypełnianie wektorów z intervalem 2
    vector<double> mainX2, mainY2;
    fillVecsWithMainNodes(x, y, 2, mainX2, mainY2);
    testRunner.runTest("fillVecsWithMainNodes - interval 2",
                      mainX2.size() == 2 && mainY2.size() == 2 && mainX2[0] == 1.5 && mainX2[1] == 3.5);

    // Cleanup
    while (x != nullptr) { Node* temp = x; x = x->next; delete temp; }
    while (y != nullptr) { Node* temp = y; y = y->next; delete temp; }
}

void testCalcInterValue() {
    std::cout << "\n--- Testy dla calcInterValue() ---" << std::endl;

    // Test 1 - interpolacja liniowa (2 punkty)
    vector<double> factors1 = {2.0, 3.0}; // f[x0] = 2, f[x0,x1] = 3
    vector<double> mainX1 = {1.0, 2.0};
    double result1 = calcInterValue(factors1, 1.5, mainX1);
    // Oczekiwany wynik: 2 + 3*(1.5-1) = 2 + 1.5 = 3.5
    testRunner.runTest("calcInterValue - interpolacja liniowa",
                      abs(result1 - 3.5) < 0.001);

    // Test 2 - interpolacja kwadratowa (3 punkty)
    vector<double> factors2 = {1.0, 2.0, 1.0}; // f[x0], f[x0,x1], f[x0,x1,x2]
    vector<double> mainX2 = {0.0, 1.0, 2.0};
    double result2 = calcInterValue(factors2, 0.5, mainX2);
    // f(0.5) = 1 + 2*(0.5-0) + 1*(0.5-0)*(0.5-1) = 1 + 1 - 0.25 = 1.75
    testRunner.runTest("calcInterValue - interpolacja kwadratowa",
                      abs(result2 - 1.75) < 0.001);
}

void testInterpolacjaNewtona() {
    std::cout << "\n--- Testy dla interpolacjaNewtona() ---" << std::endl;

    // Test 1 - interpolacja dla prostej funkcji liniowej
    vector<double> mainX1 = {0.0, 1.0, 2.0};
    vector<double> mainY1 = {1.0, 3.0, 5.0}; // y = 2x + 1
    Node* x1 = nullptr;
    addNode(x1, 0.5); addNode(x1, 1.5);

    vector<double> result1 = interpolacjaNewtona(mainX1, mainY1, x1);
    testRunner.runTest("interpolacjaNewtona - funkcja liniowa",
                      result1.size() == 2 && abs(result1[0] - 2.0) < 0.01 && abs(result1[1] - 4.0) < 0.01);

    // Test 2 - sprawdzenie czy zwraca poprawną liczbę wartości
    Node* x2 = nullptr;
    addNode(x2, 0.0); addNode(x2, 1.0); addNode(x2, 2.0); addNode(x2, 3.0);
    vector<double> result2 = interpolacjaNewtona(mainX1, mainY1, x2);
    testRunner.runTest("interpolacjaNewtona - liczba zwracanych wartości",
                      result2.size() == 4);

    // Cleanup
    while (x1 != nullptr) { Node* temp = x1; x1 = x1->next; delete temp; }
    while (x2 != nullptr) { Node* temp = x2; x2 = x2->next; delete temp; }
}

void testFindMaxInCol() {
    std::cout << "\n--- Testy dla findMaxInCol() ---" << std::endl;

    // Test 1 - znajdowanie maksimum w kolumnie
    vector<vector<double>> a1 = {{1.0, 2.0}, {3.0, 4.0}, {2.0, 1.0}};
    int maxIndex1 = findMaxInCol(a1, 0, 0, 3);
    testRunner.runTest("findMaxInCol - maksimum w pierwszej kolumnie",
                      maxIndex1 == 1); // wartość 3.0 w wierszu 1

    // Test 2 - znajdowanie maksimum w drugiej kolumnie
    int maxIndex2 = findMaxInCol(a1, 0, 1, 3);
    testRunner.runTest("findMaxInCol - maksimum w drugiej kolumnie",
                      maxIndex2 == 1); // wartość 4.0 w wierszu 1
}

void testSwapRows() {
    std::cout << "\n--- Testy dla swapRows() ---" << std::endl;

    // Test 1 - zamiana wierszy
    vector<vector<double>> a1 = {{1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0}};
    swapRows(a1, 0, 2);
    testRunner.runTest("swapRows - zamiana pierwszego z trzecim",
                      a1[0][0] == 5.0 && a1[0][1] == 6.0 && a1[2][0] == 1.0 && a1[2][1] == 2.0);

    // Test 2 - zamiana tego samego wiersza (bez zmiany)
    vector<vector<double>> a2 = {{1.0, 2.0}, {3.0, 4.0}};
    swapRows(a2, 1, 1);
    testRunner.runTest("swapRows - zamiana tego samego wiersza",
                      a2[1][0] == 3.0 && a2[1][1] == 4.0);
}

void testMultiplyRow() {
    std::cout << "\n--- Testy dla multiplyRow() ---" << std::endl;

    // Test 1 - dodawanie pomnożonego wiersza
    vector<vector<double>> a1 = {{2.0, 4.0}, {1.0, 2.0}};
    multiplyRow(a1, 1, 0, -0.5); // a[1] = a[1] + (-0.5) * a[0]
    testRunner.runTest("multiplyRow - eliminacja",
                      abs(a1[1][0]) < 0.001 && abs(a1[1][1]) < 0.001);

    // Test 2 - sprawdzenie czy pierwotny wiersz pozostał niezmieniony
    vector<vector<double>> a2 = {{3.0, 6.0}, {2.0, 4.0}};
    multiplyRow(a2, 1, 0, -1.0);
    testRunner.runTest("multiplyRow - wiersz źródłowy niezmieniony",
                      a2[0][0] == 3.0 && a2[0][1] == 6.0);
}

void testGaussElimination() {
    std::cout << "\n--- Testy dla gaussElimination() ---" << std::endl;

    // Test 1 - prosty układ równań 2x2
    vector<vector<double>> a1 = {{2.0, 1.0, 5.0}, {1.0, 3.0, 6.0}};
    vector<double> b1 = {5.0, 6.0};
    vector<double> result1 = gaussElimination(2, a1, b1);

    // Sprawdzenie czy rozwiązanie spełnia równania (x=2, y=1)
    double check1_eq1 = 2.0*result1[0] + 1.0*result1[1];
    double check1_eq2 = 1.0*result1[0] + 3.0*result1[1];
    bool test1_passed = abs(check1_eq1 - 5.0) < 0.01 && abs(check1_eq2 - 6.0) < 0.01;
    testRunner.runTest("gaussElimination - układ 2x2 podstawowy", test1_passed);

    // Test 2 - układ równań 3x3
    vector<vector<double>> a2 = {{1.0, 1.0, 1.0, 6.0}, {2.0, 1.0, -1.0, 1.0}, {1.0, -1.0, 2.0, 5.0}};
    vector<double> b2 = {6.0, 1.0, 5.0};
    vector<double> result2 = gaussElimination(3, a2, b2);

    // Sprawdzenie pierwszego równania: x + y + z = 6
    double check2_eq1 = result2[0] + result2[1] + result2[2];
    bool test2_passed = abs(check2_eq1 - 6.0) < 0.01;
    testRunner.runTest("gaussElimination - układ 3x3 sprawdzenie sumy", test2_passed);
}

void testSolveLUDecomp() {
    std::cout << "\n--- Testy dla solveLUDecomp() ---" << std::endl;

    // Test 1 - prosty układ równań 2x2
    vector<vector<double>> a1 = {{2.0, 1.0}, {1.0, 3.0}};
    vector<double> b1 = {5.0, 6.0};
    vector<double> result1 = solveLUDecomp(2, a1, b1);

    // Sprawdzenie czy rozwiązanie jest poprawne: x=2, y=1 (2*2+1*1=5, 1*2+3*1=6)
    bool test1_passed = (abs(result1[0] - 2.0) < 0.001 && abs(result1[1] - 1.0) < 0.001) ||
                        (abs(2.0*result1[0] + 1.0*result1[1] - 5.0) < 0.001 &&
                         abs(1.0*result1[0] + 3.0*result1[1] - 6.0) < 0.001);
    testRunner.runTest("solveLUDecomp - układ 2x2 podstawowy", test1_passed);

    // Test 2 - układ równań 3x3
    vector<vector<double>> a2 = {{1.0, 2.0, 3.0}, {2.0, 5.0, 3.0}, {1.0, 0.0, 8.0}};
    vector<double> b2 = {1.0, 3.0, 1.0};
    vector<double> result2 = solveLUDecomp(3, a2, b2);

    // Sprawdzenie czy rozwiązanie spełnia pierwsze równanie
    double check_eq1 = a2[0][0]*result2[0] + a2[0][1]*result2[1] + a2[0][2]*result2[2];
    bool test2_passed = abs(check_eq1 - b2[0]) < 0.01;
    testRunner.runTest("solveLUDecomp - układ 3x3 sprawdzenie pierwszego równania", test2_passed);
}

void testHorPolyValue() {
    std::cout << "\n--- Testy dla horPolyValue() ---" << std::endl;

    // Test 1 - wielomian liniowy (2x + 3)
    Node* factors1 = nullptr;
    addNode(factors1, 3.0f); // a0 = 3
    addNode(factors1, 2.0f); // a1 = 2
    double result1 = horPolyValue(2.0, factors1, 2);
    testRunner.runTest("horPolyValue - wielomian liniowy 2x+3 dla x=2",
                      abs(result1 - 7.0) < 0.001); // 2*2 + 3 = 7

    // Test 2 - wielomian kwadratowy (x^2 + 3x + 2)
    Node* factors2 = nullptr;
    addNode(factors2, 2.0f); // a0 = 2
    addNode(factors2, 3.0f); // a1 = 3
    addNode(factors2, 1.0f); // a2 = 1
    double result2 = horPolyValue(1.0, factors2, 3);
    testRunner.runTest("horPolyValue - wielomian kwadratowy x^2+3x+2 dla x=1",
                      abs(result2 - 6.0) < 0.001); // 1 + 3 + 2 = 6

    // Cleanup
    while (factors1 != nullptr) { Node* temp = factors1; factors1 = factors1->next; delete temp; }
    while (factors2 != nullptr) { Node* temp = factors2; factors2 = factors2->next; delete temp; }
}

void testObliczBlad() {
    std::cout << "\n--- Testy dla obliczBlad() ---" << std::endl;

    // Test 1 - błąd dodatni
    double blad1 = obliczBlad(10.0, 7.0);
    testRunner.runTest("obliczBlad - wartość referencyjna większa",
                      abs(blad1 - 3.0) < 0.001);

    // Test 2 - błąd ujemny (wartość bezwzględna)
    double blad2 = obliczBlad(5.0, 8.0);
    testRunner.runTest("obliczBlad - wartość referencyjna mniejsza",
                      abs(blad2 - 3.0) < 0.001);
}

void testMetodaTrapezow() {
    std::cout << "\n--- Testy dla metodaTrapezów() ---" << std::endl;

    // Test 1 - całkowanie funkcji liniowej
    Node* factors1 = nullptr;
    addNode(factors1, 0.0f); // a0 = 0
    addNode(factors1, 1.0f); // a1 = 1 (funkcja f(x) = x)
    vector<double> result1 = metodaTrapezów(factors1, 0.0, 2.0, 1, 4);
    testRunner.runTest("metodaTrapezów - funkcja liniowa",
                      result1.size() == 1 && abs(result1[0] - 2.0) < 0.001); // całka z x od 0 do 2 = 2

    // Test 2 - sprawdzenie czy zwraca wektor z jednym elementem
    Node* factors2 = nullptr;
    addNode(factors2, 1.0f); // funkcja stała f(x) = 1
    vector<double> result2 = metodaTrapezów(factors2, 0.0, 1.0, 0, 2);
    testRunner.runTest("metodaTrapezów - rozmiar wyniku",
                      result2.size() == 1);

    // Cleanup
    while (factors1 != nullptr) { Node* temp = factors1; factors1 = factors1->next; delete temp; }
    while (factors2 != nullptr) { Node* temp = factors2; factors2 = factors2->next; delete temp; }
}

void testMetodaProstokatow() {
    std::cout << "\n--- Testy dla metodaProstokątów() ---" << std::endl;

    // Test 1 - całkowanie funkcji stałej
    Node* factors1 = nullptr;
    addNode(factors1, 2.0f); // funkcja f(x) = 2
    vector<double> result1 = metodaProstokątów(factors1, 0.0, 1.0, 0, 4);
    testRunner.runTest("metodaProstokątów - funkcja stała",
                      result1.size() == 1 && abs(result1[0] - 2.0) < 0.001); // całka z 2 od 0 do 1 = 2

    // Test 2 - sprawdzenie zwracanego typu
    Node* factors2 = nullptr;
    addNode(factors2, 0.0f);
    addNode(factors2, 1.0f); // f(x) = x
    vector<double> result2 = metodaProstokątów(factors2, 0.0, 2.0, 1, 2);
    testRunner.runTest("metodaProstokątów - typ zwracany",
                      result2.size() == 1);

    // Cleanup
    while (factors1 != nullptr) { Node* temp = factors1; factors1 = factors1->next; delete temp; }
    while (factors2 != nullptr) { Node* temp = factors2; factors2 = factors2->next; delete temp; }
}

void testMetodaSimpsona() {
    std::cout << "\n--- Testy dla metodaSimpsona() ---" << std::endl;

    // Test 1 - funkcja stała
    Node* factors1 = nullptr;
    addNode(factors1, 3.0f); // f(x) = 3
    vector<double> result1 = metodaSimpsona(factors1, 0.0, 1.0, 0, 2);
    testRunner.runTest("metodaSimpsona - funkcja stała",
                      result1.size() == 1 && abs(result1[0] - 3.0) < 0.1);

    // Test 2 - funkcja kwadratowa
    Node* factors2 = nullptr;
    addNode(factors2, 0.0f); // a0 = 0
    addNode(factors2, 0.0f); // a1 = 0
    addNode(factors2, 1.0f); // a2 = 1, f(x) = x^2
    vector<double> result2 = metodaSimpsona(factors2, 0.0, 1.0, 2, 1);
    testRunner.runTest("metodaSimpsona - funkcja kwadratowa",
                      result2.size() == 1 && abs(result2[0] - 1.0/3.0) < 0.001);

    // Cleanup
    while (factors1 != nullptr) { Node* temp = factors1; factors1 = factors1->next; delete temp; }
    while (factors2 != nullptr) { Node* temp = factors2; factors2 = factors2->next; delete temp; }
}

// Funkcja testowa dla kwadratury Gaussa
double testFunction(double x) {
    return x * x; // f(x) = x^2
}

void testKwadraturaGaussa2() {
    std::cout << "\n--- Testy dla kwadraturaGaussa2() ---" << std::endl;

    // Test 1 - całkowanie x^2 od -1 do 1 (wynik powinien być 2/3)
    double result1 = kwadraturaGaussa2(1, -1.0, 1.0, testFunction);
    testRunner.runTest("kwadraturaGaussa2 - x^2 od -1 do 1",
                      abs(result1 - 2.0/3.0) < 0.01);

    // Test 2 - sprawdzenie z większą liczbą podprzedziałów
    double result2 = kwadraturaGaussa2(2, 0.0, 1.0, testFunction);
    testRunner.runTest("kwadraturaGaussa2 - x^2 od 0 do 1 z k=2",
                      abs(result2 - 1.0/3.0) < 0.01);
}

// Funkcje pomocnicze dla testów
double test_function_x2(double x) {
    return x * x;
}

double test_function_sin(double x) {
    return sin(x);
}

double test_function_const(double x) {
    return 1.0;
}

void testKwadraturaGaussa3() {
    std::cout << "\n--- Testy dla kwadraturaGaussa3() ---" << std::endl;

    // Test 1
    double result1 = kwadraturaGaussa3(1, 0.0, 1.0, test_function_x2);
    double expected1 = 1.0/3.0; // całka z x^2 od 0 do 1
    testRunner.runTest("kwadraturaGaussa3 - test podstawowy x^2",
                      abs(result1 - expected1) < 0.01);

    // Test 2
    double result2 = kwadraturaGaussa3(4, 0.0, 2.0, test_function_const);
    double expected2 = 2.0; // całka z 1 od 0 do 2
    testRunner.runTest("kwadraturaGaussa3 - wielokrotne przedziały",
                      abs(result2 - expected2) < 0.01);
}

void testKwadraturaGaussa4() {
    std::cout << "\n--- Testy dla kwadraturaGaussa4() ---" << std::endl;

    // Test 1
    double result1 = kwadraturaGaussa4(1, 0.0, 1.0, test_function_x2);
    double expected1 = 1.0/3.0; // całka z x^2 od 0 do 1
    testRunner.runTest("kwadraturaGaussa4 - test podstawowy x^2",
                      abs(result1 - expected1) < 0.001);

    // Test 2
    double result2 = kwadraturaGaussa4(2, 0.0, M_PI, test_function_sin);
    double expected2 = 2.0; // całka z sin(x) od 0 do π
    testRunner.runTest("kwadraturaGaussa4 - funkcja sinus",
                      abs(result2 - expected2) < 0.01);
}

void testJednomian() {
    std::cout << "\n--- Testy dla jednomian() ---" << std::endl;

    // Test 1
    double result1 = jednomian(0, 5.0);
    double expected1 = 1.0;
    testRunner.runTest("jednomian - potęga zero",
                      abs(result1 - expected1) < 0.0001);

    // Test 2
    double result2 = jednomian(3, 2.0);
    double expected2 = 8.0; // 2^3
    testRunner.runTest("jednomian - potęga dodatnia",
                      abs(result2 - expected2) < 0.0001);
}

void testSimpsonFun() {
    std::cout << "\n--- Testy dla SimpsonFun() ---" << std::endl;

    // Test 1
    double result1 = SimpsonFun(0.0, 1.0, 2, test_function_const);
    double expected1 = 1.0/3.0; // całka z x^2 * 1 od 0 do 1
    testRunner.runTest("SimpsonFun - test podstawowy",
                      abs(result1 - expected1) < 0.01);

    // Test 2
    double result2 = SimpsonFun(0.0, 2.0, 0, test_function_x2);
    double expected2 = 8.0/3.0; // całka z 1 * x^2 od 0 do 2
    testRunner.runTest("SimpsonFun - potęga zero",
                      abs(result2 - expected2) < 0.1);
}

void testSimpsonJednomianowy() {
    std::cout << "\n--- Testy dla SimpsonJednomianowy() ---" << std::endl;

    // Test 1
    double result1 = SimpsonJednomianowy(0.0, 1.0, 1);
    double expected1 = 0.5; // całka z x od 0 do 1
    testRunner.runTest("SimpsonJednomianowy - funkcja liniowa",
                      abs(result1 - expected1) < 0.01);

    // Test 2
    double result2 = SimpsonJednomianowy(0.0, 2.0, 3);
    double expected2 = 4.0; // całka z x^3 od 0 do 2 = 16/4
    testRunner.runTest("SimpsonJednomianowy - funkcja sześcienna",
                      abs(result2 - expected2) < 0.1);
}

void testCreateSystemOfEquations() {
    std::cout << "\n--- Testy dla createSystemOfEquations() ---" << std::endl;

    // Test 1 - podstawowy system 2x2
    vector<vector<double>> A1;
    vector<double> B1;
    A1.resize(2);
    B1.resize(2);
    createSystemOfEquations(A1, B1, 2, 0.0, 1.0, test_function_const);
    testRunner.runTest("createSystemOfEquations - system 2x2 podstawowy",
                      A1.size() == 2 && A1[0].size() == 2 && B1.size() == 2);

    // Test 2 - sprawdzenie czy macierz A ma odpowiednie wymiary
    vector<vector<double>> A2;
    vector<double> B2;
    A2.resize(3);
    B2.resize(3);
    createSystemOfEquations(A2, B2, 3, -1.0, 1.0, test_function_x2);
    bool correct_dimensions = true;
    for(int i = 0; i < 3; i++) {
        if(A2[i].size() != 3) correct_dimensions = false;
    }
    testRunner.runTest("createSystemOfEquations - wymiary macierzy 3x3",
                      correct_dimensions && B2.size() == 3);
}

void testAproksymacja() {
    std::cout << "\n--- Testy dla aproksymacja() ---" << std::endl;

    // Test 1 - prosty system z rozwiązaniem
    vector<vector<double>> A1 = {{2.0, 1.0}, {1.0, 3.0}};
    vector<double> B1 = {3.0, 4.0};
    vector<double> result1 = aproksymacja(2, A1, B1);
    testRunner.runTest("aproksymacja - system 2x2 z rozwiązaniem",
                      result1.size() == 2 && !isnan(result1[0]) && !isnan(result1[1]));

    // Test 2 - system jednostkowy (macierz jednostkowa)
    vector<vector<double>> A2 = {{1.0, 0.0}, {0.0, 1.0}};
    vector<double> B2 = {5.0, 7.0};
    vector<double> result2 = aproksymacja(2, A2, B2);
    bool unit_test_passed = (abs(result2[0] - 5.0) < 0.01) && (abs(result2[1] - 7.0) < 0.01);
    testRunner.runTest("aproksymacja - macierz jednostkowa",
                      unit_test_passed);
}

void testAproksymacjaBledne() {
    std::cout << "\n--- Testy dla aproksymacja() - przypadki błędne ---" << std::endl;

    // Test 1 - macierz osobliwa (zerowe wiersze)
    vector<vector<double>> A1 = {{1.0, 2.0}, {0.0, 0.0}};
    vector<double> B1 = {1.0, 0.0};
    vector<double> result1 = aproksymacja(2, A1, B1);
    testRunner.runTest("aproksymacja - macierz osobliwa",
                      result1.size() == 2); // funkcja powinna zwrócić wektor, nawet jeśli system sprzeczny

    // Test 2 - macierz z bardzo małymi wartościami (prawie osobliwa)
    vector<vector<double>> A2 = {{1e-10, 0.0}, {0.0, 1e-10}};
    vector<double> B2 = {1.0, 1.0};
    vector<double> result2 = aproksymacja(2, A2, B2);
    bool small_values_handled = result2.size() == 2;
    // Sprawdzamy czy funkcja nie crashuje z bardzo małymi wartościami
    testRunner.runTest("aproksymacja - bardzo małe wartości",
                      small_values_handled);
}

void testAproksymacjaRozmiary() {
    std::cout << "\n--- Testy dla aproksymacja() - różne rozmiary ---" << std::endl;

    // Test 1 - system 1x1
    vector<vector<double>> A1 = {{5.0}};
    vector<double> B1 = {10.0};
    vector<double> result1 = aproksymacja(1, A1, B1);
    testRunner.runTest("aproksymacja - system 1x1",
                      result1.size() == 1 && abs(result1[0] - 2.0) < 0.01);

    // Test 2 - system 3x3
    vector<vector<double>> A2 = {{1.0, 0.0, 0.0}, {0.0, 2.0, 0.0}, {0.0, 0.0, 3.0}};
    vector<double> B2 = {1.0, 4.0, 9.0};
    vector<double> result2 = aproksymacja(3, A2, B2);
    bool diagonal_test = (abs(result2[0] - 1.0) < 0.01) &&
                        (abs(result2[1] - 2.0) < 0.01) &&
                        (abs(result2[2] - 3.0) < 0.01);
    testRunner.runTest("aproksymacja - macierz diagonalna 3x3",
                      diagonal_test);
}

// Funkcje pomocnicze dla testów równań różniczkowych
double test_diff_function(double y, double a, double b) {
    return -a * (y - b); // równanie chłodzenia: dy/dt = -a(y-b)
}

double test_simple_function(double y, double a, double b) {
    return a; // dy/dt = a (funkcja liniowa)
}

long double test_accurate_cooling(double t) {
    // Dokładne rozwiązanie dla dy/dt = -a(y-b) z warunkiem początkowym
    double a = 0.1, b = 20.0, T0 = 100.0;
    return b + (T0 - b) * exp(-a * t);
}

long double test_accurate_linear(double t) {
    // Dokładne rozwiązanie dla dy/dt = a z warunkiem początkowym y(0) = T0
    double a = 2.0, T0 = 10.0;
    return T0 + a * t;
}

void testEulerDiffSolver() {
    std::cout << "\n--- Testy dla EulerDiffSolver() ---" << std::endl;

    // Test 1 - podstawowe rozwiązanie równania chłodzenia
    auto result1 = EulerDiffSolver(10.0, 0.0, 100, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("EulerDiffSolver - równanie chłodzenia",
                      result1.size() == 2 && result1[0].size() == 101 && result1[1].size() == 101);

    // Test 2 - sprawdzenie monotoniczności dla chłodzenia
    auto result2 = EulerDiffSolver(5.0, 0.0, 50, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    bool monotonic = true;
    for(int i = 1; i <= 50; i++) {
        if(result2[1][i] > result2[1][i-1]) { // temperatura powinna maleć
            monotonic = false;
            break;
        }
    }
    testRunner.runTest("EulerDiffSolver - monotoniczność chłodzenia",
                      monotonic && result2[1][50] > 20.0); // końcowa temp > temp otoczenia
}

void testMetodaHeuna() {
    std::cout << "\n--- Testy dla metodaHeuna() ---" << std::endl;

    // Test 1 - podstawowy test z bezpieczną liczbą kroków
    auto result1 = metodaHeuna(50, 0.0, 5.0, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("metodaHeuna - podstawowy test",
                      result1.size() == 2 && result1[0].size() == 51 && result1[1].size() == 51);

    // Test 2 - mały przedział czasowy
    auto result2 = metodaHeuna(10, 0.0, 1.0, 50.0, 0.05, 25.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("metodaHeuna - mały przedział czasowy",
                      result2.size() == 2 && result2[0].size() == 11 && result2[1].size() == 11);
}

void testMetodaPunktuSrodkowego() {
    std::cout << "\n--- Testy dla metodaPunktuSrodkowego() ---" << std::endl;

    // Test 1 - podstawowy test z równaniem chłodzenia
    auto result1 = metodaPunktuSrodkowego(50, 0.0, 5.0, 80.0, 0.2, 25.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("metodaPunktuSrodkowego - równanie chłodzenia",
                      result1.size() == 2 && result1[0].size() == 51 && result1[1].size() == 51);

    // Test 2 - sprawdzenie czy temperatura dąży do temperatury otoczenia
    auto result2 = metodaPunktuSrodkowego(200, 0.0, 20.0, 100.0, 0.2, 20.0, test_diff_function, test_accurate_cooling);
    double final_temp = result2[1][200];
    testRunner.runTest("metodaPunktuSrodkowego - zbieżność do temp. otoczenia",
                      abs(final_temp - 20.0) < 5.0); // powinna być bliska
}

void testEulerDiffSolverBledne() {
    std::cout << "\n--- Testy dla EulerDiffSolver() - przypadki błędne ---" << std::endl;

    // Test 1 - bardzo mała liczba kroków
    auto result1 = EulerDiffSolver(10.0, 0.0, 1, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("EulerDiffSolver - mała liczba kroków",
                      result1.size() == 2 && result1[0].size() == 2 && result1[1].size() == 2);

    // Test 2 - ujemny czas początkowy i końcowy
    auto result2 = EulerDiffSolver(-5.0, -10.0, 50, 50.0, 0.1, 10.0, test_diff_function, test_accurate_cooling);
    bool negative_time_handled = result2.size() == 2 && result2[0].size() == 51;
    testRunner.runTest("EulerDiffSolver - ujemne czasy",
                      negative_time_handled);
}

void testMetodaHeunaBledne() {
    std::cout << "\n--- Testy dla metodaHeuna() - przypadki błędne ---" << std::endl;

    // Test 1 - mała liczba kroków
    auto result1 = metodaHeuna(2, 0.0, 1.0, 10.0, 0.1, 5.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("metodaHeuna - mała liczba kroków",
                      result1.size() == 2 && result1[0].size() == 3 && result1[1].size() == 3);

    // Test 2 - sprawdzenie stabilności z większym krokiem
    auto result2 = metodaHeuna(5, 0.0, 10.0, 100.0, 0.01, 20.0, test_diff_function, test_accurate_cooling);
    bool stable_result = result2.size() == 2 &&
                        !isnan(result2[1][5]) &&
                        !isinf(result2[1][5]) &&
                        result2[1][5] > 0; // temperatura powinna być dodatnia
    testRunner.runTest("metodaHeuna - stabilność z większym krokiem",
                      stable_result);
}

void testMetodaPunktuSrodkowegoBledne() {
    std::cout << "\n--- Testy dla metodaPunktuSrodkowego() - przypadki błędne ---" << std::endl;

    // Test 1 - odwrócony przedział czasowy (czas końcowy < czas początkowy)
    auto result1 = metodaPunktuSrodkowego(10, 5.0, 0.0, 50.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    bool reversed_interval = result1.size() == 2 && result1[0].size() == 11;
    testRunner.runTest("metodaPunktuSrodkowego - odwrócony przedział",
                      reversed_interval);

    // Test 2 - bardzo duże wartości parametrów
    auto result2 = metodaPunktuSrodkowego(5, 0.0, 1.0, 1e6, 1e3, 1e6, test_diff_function, test_accurate_cooling);
    bool large_values_handled = result2.size() == 2 &&
                               !isnan(result2[1][5]) &&
                               !isinf(result2[1][5]);
    testRunner.runTest("metodaPunktuSrodkowego - duże wartości",
                      large_values_handled);
}

// Funkcje pomocnicze dla testów
double test_quadratic_function(double x) {
    return x * x - 4; // ma pierwiastki w x = -2 i x = 2
}

double test_linear_function(double x) {
    return 2 * x - 6; // ma pierwiastek w x = 3
}

double test_cubic_function(double x) {
    return x * x * x - x; // ma pierwiastki w x = -1, 0, 1
}

double test_no_root_function(double x) {
    return x * x + 1; // brak pierwiastków rzeczywistych
}

void testMetodaRungegoKutty() {
    std::cout << "\n--- Testy dla metodaRungegoKutty() ---" << std::endl;

    // Test 1 - podstawowy test z równaniem chłodzenia
    auto result1 = metodaRungegoKutty(50, 0.0, 5.0, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    testRunner.runTest("metodaRungegoKutty - równanie chłodzenia",
                      result1.size() == 2 && result1[0].size() == 51 && result1[1].size() == 51);

    // Test 2 - sprawdzenie dokładności (RK4 powinna być bardzo dokładna)
    auto result2 = metodaRungegoKutty(50, 0.0, 5.0, 100.0, 0.1, 20.0, test_diff_function, test_accurate_cooling);
    double final_temp = result2[1][50];
    double expected_temp = test_accurate_cooling(5.0);
    testRunner.runTest("metodaRungegoKutty - wysoka dokładność",
                      abs(final_temp - expected_temp) < 1e-6); // RK4 powinna być bardzo dokładna
}

void testMetodaBisekcji() {
    std::cout << "\n--- Testy dla MetodaBisekcji() ---" << std::endl;

    // Test 1 - znajdowanie pierwiastka funkcji kwadratowej
    vector<double> result1 = MetodaBisekcji(-3.0, 3.0, test_quadratic_function);
    std::cout<<result1[0]<<std::endl;
    testRunner.runTest("MetodaBisekcji - funkcja kwadratowa",
                      !result1.empty() && abs(test_quadratic_function(result1[0])) < ACCURACY);

    // Test 2 - znajdowanie pierwiastka funkcji liniowej
    auto result2 = MetodaBisekcji(0.0, 5.0, test_linear_function);
    testRunner.runTest("MetodaBisekcji - funkcja liniowa",
                      result2.size() > 0 && abs(result2[0] - 3.0) < 0.01);
}

// Pomocnicze funkcje do testów
double testFunction2(double x) { return log(1-x)+1/(x*x + 3); } // Pierwiastek: x ≈ 0.27
double testDerivative(double x) {
    if (x >= 1) return NAN;
    double term1 = -1.0 / (1 - x);
    double denominator = x*x + 3;
    double term2 = (-2 * x) / (denominator * denominator);
    return term1 + term2;
}
double testNumericalDerivative(double (*func)(double), double x, double h) {
    // Sprawdź czy funkcja jest zdefiniowana w punkcie x
    if (!isfinite(func(x))) return NAN;

    // Pochodna centralna: f'(x) ≈ [f(x+h) - f(x-h)] / (2h)
    double f_plus = func(x + h);
    double f_minus = func(x - h);

    if (!isfinite(f_plus) || !isfinite(f_minus)) {
        // Jeśli centralna nie działa, użyj jednostronnej
        return (func(x + h) - func(x)) / h;
    }

    return (f_plus - f_minus) / (2 * h);
}

double test_pole_function(double x) {
    return 1 / x; // zmienia znak w x = 0, ale nie ma tam pierwiastka
}

double test_cycle_function(double x) {
    return x * x * x - 2 * x + 2; // metoda Newtona z x = 0 wpada w cykl 0, 1, 0, 1...
}

double test_cycle_derivative(double x) {
    return 3 * x * x - 2;
}

void testNewtonISieczne() {
    std::cout << "\n--- Testy dla metod Newtona i siecznych ---" << std::endl;
    vector<double> start = {0.5};

    vector<double> result1 = NewtonAnalitycal(start, testFunction2, testDerivative);
    testRunner.runTest("NewtonAnalitycal - miejsce zerowe",
                      result1.size() == 1 && abs(testFunction2(result1[0])) < ACCURACY);

    vector<double> result2 = NewtonNumerical(start, testFunction2, testNumericalDerivative);
    testRunner.runTest("NewtonNumerical - miejsce zerowe",
                      result2.size() == 1 && abs(testFunction2(result2[0])) < ACCURACY);

    vector<double> result3 = metodaSiecznych(start, testFunction2);
    testRunner.runTest("metodaSiecznych - miejsce zerowe",
                      result3.size() == 1 && abs(testFunction2(result3[0])) < ACCURACY);

    vector<double> result4 = NewtonAnalitycal({0.0}, test_cycle_function, test_cycle_derivative);
    testRunner.runTest("NewtonAnalitycal - brak zbieżności kończy obliczenia",
                      result4.empty());
}

void testMetodaBisekcjiBledne() {
    std::cout << "\n--- Testy dla MetodaBisekcji() - przypadki szczególne ---" << std::endl;

    // Pierwiastki -1, 0 i 1, w tym dwa dokładnie na końcach przedziału
    vector<double> result1 = MetodaBisekcji(-1.0, 1.0, test_cubic_function);
    testRunner.runTest("MetodaBisekcji - trzy pierwiastki",
                      result1.size() == 3 && abs(result1[0] + 1) < 0.001 && abs(result1[1]) < 0.001 && abs(result1[2] - 1) < 0.001);

    vector<double> result2 = MetodaBisekcji(-2.0, 2.0, test_no_root_function);
    testRunner.runTest("MetodaBisekcji - brak pierwiastków", result2.empty());

    vector<double> result3 = MetodaBisekcji(-1.0, 1.5, test_pole_function);
    testRunner.runTest("MetodaBisekcji - asymptota to nie pierwiastek", result3.empty());
}

bool sameVector(vector<double> a, vector<double> b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < a.size(); i++) {
        if (!(abs(a[i] - b[i]) < 0.0001)) return false;
    }
    return true;
}

void testUkladyRownanTrudne() {
    std::cout << "\n--- Testy dla układów równań - trudniejsze przypadki ---" << std::endl;

    // Test 1 - zero na przekątnej, trzeba zamienić wiersze
    vector<vector<double>> a1 = {{0, 1}, {1, 1}};
    vector<double> b1 = {3, 5};
    testRunner.runTest("solveLUDecomp - zero na przekątnej", sameVector(solveLUDecomp(2, a1, b1), {2, 3}));
    testRunner.runTest("gaussElimination - zero na przekątnej", sameVector(gaussElimination(2, a1, b1), {2, 3}));

    // Test 2 - współczynniki w wierszu sumują się do zera
    vector<vector<double>> a2 = {{1, -1}, {1, 1}};
    vector<double> b2 = {2, 4};
    testRunner.runTest("solveLUDecomp - wiersz o sumie zero", sameVector(solveLUDecomp(2, a2, b2), {3, 1}));
    testRunner.runTest("gaussElimination - wiersz o sumie zero", sameVector(gaussElimination(2, a2, b2), {3, 1}));

    // Test 3 - zero na przekątnej pojawia się dopiero w trakcie eliminacji
    vector<vector<double>> a3 = {{1, 1, 1}, {1, 1, 2}, {1, 2, 1}};
    vector<double> b3 = {6, 9, 8};
    testRunner.runTest("solveLUDecomp - zero w trakcie eliminacji", sameVector(solveLUDecomp(3, a3, b3), {1, 2, 3}));
    testRunner.runTest("gaussElimination - zero w trakcie eliminacji", sameVector(gaussElimination(3, a3, b3), {1, 2, 3}));

    // Test 4 - bardzo małe współczynniki
    vector<vector<double>> a4 = {{1e-5, 2e-5}, {2e-5, 1e-5}};
    vector<double> b4 = {3e-5, 3e-5};
    testRunner.runTest("gaussElimination - małe współczynniki", sameVector(gaussElimination(2, a4, b4), {1, 1}));

    // Test 5 - macierz osobliwa
    vector<vector<double>> a5 = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    vector<double> b5 = {1, 2, 3};
    testRunner.runTest("solveLUDecomp - macierz osobliwa", sameVector(solveLUDecomp(3, a5, b5), {0, 0, 0}));
    testRunner.runTest("gaussElimination - macierz osobliwa", sameVector(gaussElimination(3, a5, b5), {0, 0, 0}));
}

void testCalkowanieGranice() {
    std::cout << "\n--- Testy dla całkowania - różne granice ---" << std::endl;

    Node* factors = nullptr;
    addNode(factors, 0.0f);
    addNode(factors, 1.0f); // f(x) = x
    testRunner.runTest("metodaTrapezów - x od 0 do 1", abs(metodaTrapezów(factors, 0, 1, 1, 2)[0] - 0.5) < 0.001);
    testRunner.runTest("metodaProstokątów - x od 0 do 2", abs(metodaProstokątów(factors, 0, 2, 1, 10000)[0] - 2.0) < 0.001);
    testRunner.runTest("kwadraturaGaussa2 - odwrócone granice",
                      abs(kwadraturaGaussa2(4, 1, 0, test_function_x2) + 1.0/3.0) < 0.001);
    while (factors != nullptr) { Node* temp = factors; factors = factors->next; delete temp; }
}

void testAproksymacjaFunkcji() {
    std::cout << "\n--- Test całej aproksymacji ---" << std::endl;

    // aproksymacja x^2 wielomianem stopnia 2 powinna oddać dokładnie x^2
    vector<vector<double>> A(3);
    vector<double> B(3);
    createSystemOfEquations(A, B, 3, -1.0, 2.0, test_function_x2);
    testRunner.runTest("aproksymacja - x^2 wielomianem stopnia 2", sameVector(aproksymacja(3, A, B), {0, 0, 1}));
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul"); // polskie znaki w konsoli Windowsa
#endif

    std::cout << "=== URUCHAMIANIE TESTÓW BIBLIOTEKI ===" << std::endl;

    testAddNode();
    testLength();
    testValueOfInterpol();
    testFillListsFromFile();
    testFillTabsWithMainNodes();
    testCountInterpolValues();
    testFillListsFromFile2();
    testFillVecsWithMainNodes();
    testCalcInterValue();
    testInterpolacjaNewtona();
    testFindMaxInCol();
    testSwapRows();
    testMultiplyRow();
    testGaussElimination();
    testSolveLUDecomp();
    testHorPolyValue();
    testObliczBlad();
    testMetodaTrapezow();
    testMetodaProstokatow();
    testMetodaSimpsona();
    testKwadraturaGaussa2();
    testKwadraturaGaussa3();
    testKwadraturaGaussa4();
    testJednomian();
    testSimpsonFun();
    testSimpsonJednomianowy();
    testCreateSystemOfEquations();
    testAproksymacja();
    testAproksymacjaBledne();
    testAproksymacjaRozmiary();
    testEulerDiffSolver();
    testMetodaHeuna();
    testMetodaPunktuSrodkowego();
    testEulerDiffSolverBledne();
    testMetodaHeunaBledne();
    testMetodaPunktuSrodkowegoBledne();
    testMetodaRungegoKutty();
    testMetodaBisekcji();
    testMetodaBisekcjiBledne();
    testNewtonISieczne();
    testUkladyRownanTrudne();
    testCalkowanieGranice();
    testAproksymacjaFunkcji();

    //podsumowanie
    testRunner.printSummary();

    return testRunner.allPassed() ? 0 : 1;
}
