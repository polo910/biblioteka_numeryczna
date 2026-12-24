#include "library.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>

// zabezpieczenie przed nieskończoną pętlą w metodach iteracyjnych
#define MAX_ITER 1000

using namespace std;

void hello() {
    std::cout << "Witaj w bibliotece numerycznej!" << std::endl;
}

// =============== Interpolacja Lagrange'a ===============
void addNode(Node*& list, float value) {
    if (list == nullptr ){
        list = new Node();
        list->value = value;
        list->next = nullptr;
        return;
    }
    Node* temp = list;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    Node* w = new Node();
    w->value = value;
    temp->next = w;
}

void displayListsInCollumns(Node* list1, Node* list2) {
    cout<<"X"<<"\t\t"<<"Y\n";
    int count = 1;
    Node* temp = list1;
    Node* temp2 = list2;
    while (temp != nullptr && temp2 != nullptr) {
        cout <<fixed<<setprecision(3)<<count<<". "<<temp->value << "\t" << temp2->value << endl;
        temp = temp->next;
        temp2 = temp2->next;
        count++;
    }
}

int length(Node* list) {
    Node* temp = list;
    int count = 0;

    while (temp != nullptr) {
        temp = temp->next;
        count++;
    }

    return count;
}

float valueOfInterpol(Node* x, int interval, float usrPoint, float* tabOfX, float* tabOfY) {
    //liczba węzłów głównych (co interval-ty element listy)
    int n = (length(x)-1)/interval+1;

    float* smallLs = new float[n];

    for (int i = 0; i < n; i++) {
        smallLs[i] = 1;
        for (int j = 0; j < n; j++) {
            if (i!=j) smallLs[i] *= (usrPoint - tabOfX[j])/(tabOfX[i]-tabOfX[j]);
        }
    }

    float bigL = 0;

    for (int i = 0; i < n; i++) {
        bigL += tabOfY[i]*smallLs[i];
    }

    delete[] smallLs;

    return bigL;
}

void fillListsFromFile(fstream& inputFile, Node*& x, Node*& y) {
    string temp;
    inputFile >> temp;
    inputFile >> temp;
    //inputFile >> temp;
    //inputFile >> temp;

    while (inputFile && temp!="f(xi):") {
        float value = stof(temp);
        addNode(x, value);
        inputFile>>temp;
    }
    inputFile>>temp;
    while (inputFile) {
        float value = stof(temp);
        addNode(y, value);
        inputFile>>temp;
    };
}

void fillTabsWithMainNodes(Node* x, Node*y, int interval, float* tabOfX, float* tabOfY) {
    Node* temp1 = x;
    Node* temp2 = y;

    int count = 0;

    while (temp1 != nullptr) {
        if (count%interval == 0) {
            tabOfX[count/interval] = temp1->value;
        }
        count++;
        temp1 = temp1->next;
    }

    count = 0;

    while (temp2 != nullptr) {
        if (count%interval == 0) {
            int index = count/interval;
            tabOfY[index] = temp2->value;
        }
        count++;
        temp2 = temp2->next;
    }
}
void userInputInterpolation(Node* x, int interval, float* tabOfX, float* tabOfY) {
    float usrPoint;
    cout<<"Type in x: ";
    cin>>usrPoint;

    float bigL = valueOfInterpol(x, interval, usrPoint, tabOfX, tabOfY);

    cout<<"Wartosc wielomianu interpolacyjnego w punkcie: "<<usrPoint<<" wynosi: "<<bigL<<endl;
}

vector<vector<float>> countInterpolValues(Node* x, Node* y, float* tabOfX, float* tabOfY, int interval) {
    vector<float> betweenX;
    vector<float> betweenY;

    Node* temp3 = x;
    Node* temp4 = y;

    for (int i = 0; i < length(x); i++) {
        if (temp3->value != tabOfX[i/interval]) {
            betweenX.push_back(temp3->value);
            betweenY.push_back(temp4->value);
        }
        temp3 = temp3->next;
        temp4 = temp4->next;
    }

    vector<float> interValues;

    for (int i = 0; i < betweenX.size(); i++) {
        interValues.push_back(valueOfInterpol(x, interval, betweenX[i], tabOfX, tabOfY));
    }
    vector<vector<float>> interpolationValues;
    interpolationValues.push_back(interValues);
    interpolationValues.push_back(betweenX);
    interpolationValues.push_back(betweenY);
    return interpolationValues;
}



// =============== Interpolacja Newton'a ===============

void fillListsFromFile2(fstream& inputFile, Node*& x, Node*& y) {
    string temp;
    while (inputFile && temp!="xi:") inputFile >> temp;
    inputFile >> temp;

    while (inputFile && temp!="f(xi):") {
        addNode(x, stod(temp));
        inputFile >> temp;
    }
    inputFile>>temp;
    while (inputFile) {
        addNode(y, stod(temp));
        inputFile >> temp;
    }
}

void fillVecsWithMainNodes(Node* x, Node* y, int interval, vector<double>& mainX, vector<double>& mainY) {
    Node* temp1 = x;
    Node* temp2 = y;

    int count = 0;

    while (temp1 != nullptr) {
        if (count%interval == 0) {
            mainX.push_back(temp1->value);
        }
        count++;
        temp1 = temp1->next;
    }

    count = 0;

    while (temp2 != nullptr) {
        if (count%interval == 0) {
            mainY.push_back(temp2->value);
        }
        count++;
        temp2 = temp2->next;
    }
}

double calcInterValue(vector<double> NewtonFactors, double x, vector<double> mainX) {
    double result = 0;
    for (int i = 0; i < NewtonFactors.size(); i++) {
        int temp = i-1;
        double product = 1;

        while (temp >= 0) {
            product *= x - mainX[temp];
            temp--;
        }

        result += NewtonFactors[i]*product;
    }
    return result;
}

vector<double> interpolacjaNewtona(vector<double> mainX, vector<double> mainY, Node* x) {
    vector<vector<double>> NewtonTab(mainX.size());

    for (int i = 0; i < mainX.size(); i++) NewtonTab[i].push_back(mainX[i]);//wypełnienie pierwszej kolumny wartościami x
    for (int i = 0; i < mainY.size(); i++) NewtonTab[i].push_back(mainY[i]);//wypełnienie drugiej kolumny wartościami y

    //wypełnienie reszty macierzy Newtona wartościami
    for (int i = 1; i < mainX.size(); i++) {
        for (int j = 2; j <= i+1; j++) {
            NewtonTab[i].push_back((NewtonTab[i][j-1] - NewtonTab[i-1][j-1])/(NewtonTab[i][0]-NewtonTab[i-j+1][0]));
        }
    }

    vector<double> NewtonFactors;
    for (int i = 0; i < NewtonTab.size(); i++) {
        NewtonFactors.push_back(NewtonTab[i].back());
    }

    Node* tempX = x;
    vector<double> interValues;
    while (tempX != nullptr) {
        interValues.push_back(calcInterValue(NewtonFactors, tempX->value, mainX));
        tempX = tempX->next;
    }

    return interValues;
}

// =============== Rozwiązywanie układów równań - metoda eliminacji gaussa ===============
void display(vector<vector<double>> a) {
    for (int i = 0; i < a.size(); i++) {
        for (int j = 0; j < a[i].size(); j++) {
            cout<<a[i][j]<<"\t";
        }
        cout<<endl;
    }
    cout<<endl;
}

int findMaxInCol(vector<vector<double>> a, int i, int j,int n) {
    //szukamy największej wartości bezwzględnej
    double max = fabs(a[i][j]);
    int maxIndex = i;
    for (int k = i; k < n; k++) {
        if (fabs(a[k][j]) > max) {
            max = fabs(a[k][j]);
            maxIndex = k;
        }
    }

    return maxIndex;
}

void swapRows(vector<vector<double>> &a, int i, int row) {
    for (int j = 0; j < a[i].size(); j++) {
        double temp = a[i][j];
        a[i][j] = a[row][j];
        a[row][j] = temp;
    }
}

void multiplyRow (vector<vector<double>> &a, int i, int x, double multiplier) {
    //i - row, x - col
    for (int j = x; j < a[i].size(); j++) {
        a[i][j] += a[x][j] * multiplier;
    }
}

//najmniejsza wartość, którą traktujemy jeszcze jako różną od zera (zależna od wielkości liczb w macierzy)
double zeroLimit(vector<vector<double>> a, int n) {
    double max = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fabs(a[i][j]) > max) max = fabs(a[i][j]);
        }
    }
    return max * 1e-14;
}

vector<double> gaussElimination(int n, vector<vector<double>> a, vector<double> b) {
    //jeśli podano samą macierz n x n, to dopisujemy kolumnę wyrazów wolnych
    for (int i = 0; i < n; i++) {
        if (a[i].size() == n) a[i].push_back(b[i]);
    }

    vector<vector<double>> aOriginal = a;
    vector<double> result(n);
    double limit = zeroLimit(a, n);

    //gauss
    for (int i = 0; i < n; i++) {
        //wybór elementu głównego w kolumnie i
        int row = findMaxInCol(a,i,i,n);
        swapRows(a,i,row);

        if (fabs(a[i][i]) <= limit) {
            cout<<"Macierz osobliwa - układ nie ma jednoznacznego rozwiązania!"<<endl;
            return result;
        }

        for (int j = i+1; j < n; j++) {
            double multiplier = -1*(a[j][i]/a[i][i]);
            multiplyRow(a,j,i,multiplier);
            a[j][i] = 0;
            display(a);
        }
    }

    //podstawianie wstecz
    for (int i = n-1; i >= 0; i--) {
        double sum = a[i][n];
        for (int j = i+1; j < n; j++) sum -= a[i][j]*result[j];
        result[i] = sum/a[i][i];
    }

    for (int i = 0; i < n; i++) {
        cout<<result[i]<<"\t";
    }
    cout<<endl<<endl;

    //check values
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) {
            sum += aOriginal[i][j]*result[j];
            cout<<aOriginal[i][j]<<"\t";
        }
        double resultOfCheck = sum-aOriginal[i][n];
        if (fabs(resultOfCheck) < ACCURACY) resultOfCheck = 0;
        cout<<"\t"<<sum<<" - "<<aOriginal[i][n]<<" = "<<resultOfCheck<<endl;
    }

    return result;
}

// =============== Rozwiązywanie układów równań - metoda dekompozycji L i U ===============
vector<double> solveLUDecomp(int n, vector<vector<double>> a, vector<double> b) {
    vector<vector<double>> L(n, vector<double>(n));
    vector<vector<double>> U = a;
    vector<double> z(n);
    vector<double> x(n);
    double limit = zeroLimit(a, n);

    //rozkład na L i U
    for (int i = 0; i < n; i++) {
        //wybór elementu głównego, wiersze zamieniamy wszędzie tak samo (w b też!)
        int row = findMaxInCol(U,i,i,n);
        if (row != i) {
            swapRows(U,i,row);
            swapRows(L,i,row);
            swapRows(a,i,row);
            double temp = b[i];
            b[i] = b[row];
            b[row] = temp;
        }

        if (fabs(U[i][i]) <= limit) {
            cout<<"Macierz osobliwa - układ nie ma jednoznacznego rozwiązania!"<<endl;
            return x;
        }

        L[i][i] = 1;
        for (int j = i+1; j < n; j++) {
            L[j][i] = U[j][i]/U[i][i];
            multiplyRow(U,j,i,-1*L[j][i]);
            U[j][i] = 0;
        }
    }

    cout<<"L:"<<endl;
    display(L);
    cout<<"U:"<<endl;
    display(U);

    //rozwiązanie L*z = b (od góry)
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < i; j++) sum += L[i][j]*z[j];
        z[i] = b[i]-sum;
    }

    cout<<"Z:"<<endl;
    for (int i = 0; i < n; i++) {
        cout<<z[i]<<endl;
    }

    //rozwiązanie U*x = z (od dołu)
    for (int i = n-1; i >= 0; i--) {
        double sum = 0;
        for (int j = i+1; j < n; j++) sum += U[i][j]*x[j];
        x[i] = (z[i]-sum)/U[i][i];
    }

    cout<<"\nX:"<<endl;
    for (int i = 0; i < n; i++) {
        cout<<x[i]<<endl;
    }

    cout<<"\nSprawdzenie (wartość oczekiwana to 0):\n";
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) sum += a[i][j]*x[j];
        double diff = sum - b[i];
        if (fabs(diff) < ACCURACY) diff = 0;
        cout<<i+1<<": "<<sum<<" - "<<b[i]<<" = "<<diff<<endl;
    }

    return x;
}

// =============== Całkowanie numeryczne - metodą trapezów, prostokątów i Simpsona ===============
double horPolyValue (double x, Node* factors, int n) {
    if (n == 0 || factors == nullptr) return 0;

    Node* temp = factors;
    n--;
    double b = horPolyValue(x,temp->next,n);
    double value = temp->value + x*b;

    return value;
}

double obliczBlad(double refValue, double x) {
    return abs(refValue-x);
}

vector<double> metodaTrapezów(Node* factors, double a, double b, int N, int k) {
    vector<double> trapRes;

    double sum = 0;
    double h = (b-a)/k;

    for (int i = 0; i < k; i++) {
        double x = a + i*h;
        double podstawy = horPolyValue(x,factors,N+1) + horPolyValue(x+h,factors,N+1);
        sum += h*podstawy;
    }
    sum /= 2;

    trapRes.push_back(sum);

    cout<<"trap = "<<sum<<endl;
    return trapRes;
}

vector<double> metodaProstokątów(Node* factors, double a, double b, int N, int k) {
    vector<double> prostRes;
    //metoda prostokątów (wysokość brana z lewego końca)
    double sumP = 0;
    double h = (b-a)/k;

    for (int i = 0; i < k; i++) {
        sumP += h * horPolyValue(a + i*h,factors,N+1);
    }
    prostRes.push_back(sumP);

    cout<<"prost = "<<sumP<<endl;
    return prostRes;
}

vector<double> metodaSimpsona(Node* factors, double a, double b, int N, int k) {
    vector<double> simpRes;
    //metoda Simpsona
    double n = k;


    double h = (b-a)/(2*n);

    double sumS = horPolyValue(a,factors,N+1);

    double smallSum = 0;

    for (int i = 1; i <= n; i++) {
        smallSum += horPolyValue(a+(2*i-1)*h,factors,N+1);
    }
    smallSum *= 4.0;

    double smallSum2 = 0;

    for (int i = 1; i <= n-1; i++) {
        smallSum2 += horPolyValue(a+(2*i)*h,factors,N+1);
    }
    smallSum2 *= 2.0;

    sumS = sumS + smallSum + smallSum2 + horPolyValue(a + 2*n*h,factors,N+1);

    sumS = sumS*h/3;

    simpRes.push_back(sumS);
    cout<<"simps = "<<sumS<<endl;
    return simpRes;
}

// =============== Całkowanie metodą kwadratury Gaussa dla 2,3 i 4 węzłów ===============

double kwadraturaGaussa2(int k, double a1, double b1, double (*fun)(double)){
    double X2[2] = {-1.0/sqrt(3), 1.0/sqrt(3)};
    double W2[2] = {1.0, 1.0};
    double BigSum1 = 0;
    for (int j = 1; j <= k; j++) {
        double sum1 = 0;
        double bPartial = a1 + j*(b1-a1)/k;
        double aPartial = a1 + (j-1)*(b1-a1)/k;
        for (int i = 0; i < 2; i++) {
            sum1 += W2[i] * fun((bPartial-aPartial)*X2[i]/2 + (aPartial+bPartial)/2);
        }
        sum1 *= (bPartial-aPartial)/2;
        BigSum1 += sum1;
    }
    return BigSum1;
}

double kwadraturaGaussa3(int k, double a1, double b1, double (*fun)(double)) {
    double X3[3] = {-sqrt(3.0/5.0), 0.0, sqrt(3.0/5.0)};
    double W3[3] = {5.0/9.0, 8.0/9.0, 5.0/9.0};
    double BigSum2 = 0;
    for (int j = 1; j <= k; j++) {
        double sum2 = 0;
        double bPartial = a1 + j*(b1-a1)/k;
        double aPartial = a1 + (j-1)*(b1-a1)/k;
        for (int i = 0; i < 3; i++) {
            sum2 += W3[i] * fun((bPartial-aPartial)*X3[i]/2 + (aPartial+bPartial)/2);
        }
        sum2 *= (bPartial-aPartial)/2;
        BigSum2 += sum2;
    }
    return BigSum2;
}

double kwadraturaGaussa4(int k, double a1, double b1, double (*fun)(double)) {
    double X4[4] = {-0.8611363115940526, -0.3399810435848563, 0.3399810435848563, 0.8611363115940526};
    double W4[4] = {0.3478548451374538, 0.6521451548625461, 0.6521451548625461, 0.3478548451374538};
    double BigSum3 = 0;
    for (int j = 1; j <= k; j++) {
        double sum3 = 0;
        double bPartial = a1 + j*(b1-a1)/k;
        double aPartial = a1 + (j-1)*(b1-a1)/k;
        for (int i = 0; i < 4; i++) {
            sum3 += W4[i] * fun((bPartial-aPartial)*X4[i]/2 + (aPartial+bPartial)/2);
        }
        sum3 *= (bPartial-aPartial)/2;
        BigSum3 += sum3;
    }
    return BigSum3;
}

// =============== Aproksymacja ===============
double jednomian(int  power, double x) {
    return pow(x,power);
}

double SimpsonFun(double a, double b, int power, double (*fun)(double)) {
    vector<double> simpRes;
    double n = 1000;

    double h = (b-a)/(2*n);

    double sumS = pow(a,power)*fun(a);

    double smallSum = 0;

    for (int i = 1; i <= n; i++) {
        double x = a+(2*i-1)*h;
        smallSum += pow(x,power)*fun(x);
    }
    smallSum *= 4.0;

    double smallSum2 = 0;

    for (int i = 1; i <= n-1; i++) {
        double x = a+(2*i)*h;
        smallSum2 += pow(x,power)*fun(x);
    }
    smallSum2 *= 2.0;
    double x = a + 2*n*h;
    sumS = sumS + smallSum + smallSum2 + pow(x,power)*fun(x);

    sumS = sumS*h/3;

    simpRes.push_back(sumS);
    return sumS;
}

double SimpsonJednomianowy(double a, double b, int power) {
    vector<double> simpRes;
    double n = 1000;

    double h = (b-a)/(2*n);

    double sumS = jednomian(power,a);

    double smallSum = 0;

    for (int i = 1; i <= n; i++) {
        smallSum += jednomian(power,a+(2*i-1)*h);
    }
    smallSum *= 4.0;

    double smallSum2 = 0;

    for (int i = 1; i <= n-1; i++) {
        smallSum2 += jednomian(power,a+(2*i)*h);
    }
    smallSum2 *= 2.0;

    sumS = sumS + smallSum + smallSum2 + jednomian(power,a + 2*n*h);

    sumS = sumS*h/3;

    simpRes.push_back(sumS);
    return sumS;
}

void createSystemOfEquations(vector<vector<double>> &A, vector<double> &B, int n, double a, double b, double (*fun)(double)) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i].push_back(SimpsonJednomianowy(a,b,j+i));
        }
        B[i] = SimpsonFun(a,b,i, fun);
    }
}

vector<double> aproksymacja(int n, vector<vector<double>> A, vector<double> B) {
    //współczynniki wielomianu to rozwiązanie układu równań A*x = B
    return solveLUDecomp(n, A, B);
}

// =============== Rozwiązywanie równań różniczkowych - Metoda Eulera ===============
std::vector<std::vector<double>> EulerDiffSolver(double cooling_time, double starting_time, int n, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double)) {
    double h = (cooling_time - starting_time)/n;

    std::vector<double> x(n+1);//x - time t [s]
    std::vector<double> y(n+1);//y - temperature T [K]

    double long errors = 0;

    //preinitialization of 0 indexes
    x[0] = starting_time;
    y[0] = T0;
    for (int i = 1; i <= n; i++) {
        x[i] = starting_time + i*h;
        y[i] = y[i-1] + h * fun(y[i-1],a ,b);
        errors += pow(y[i]-accurateFun(x[i]), 2);
    }

    std::cout<<"Time: "<<x[n] <<" s, Temp = "<<y[n]<<"K, avg square error = "<<errors/n<<std::endl;

    std::vector<std::vector<double>> result;
    result.push_back(x);
    result.push_back(y);
    return result;
}

// =============== Rozwiązywanie równań różniczkowych liniowych metodami Heuna, Punktu Środkowego i Rungego-Kutty ===============
std::vector<std::vector<double>> metodaHeuna(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double)) {
    double h = (cooling_time - starting_time)/n;
    double errors = 0;
    std::vector<double> x(n+1);
    std::vector<double> y(n+1);
    x[0] = starting_time;
    y[0] = T0;
    //metoda Heuna
    for (int t = 1; t <= n; t++) {
        x[t] = starting_time + h*t;
        double temp = y[t-1] + h * fun(y[t-1], a, b);
        y[t] = y[t-1] + h/2 * (fun(y[t-1], a, b) + fun(temp, a, b));
        errors += pow(y[t]-accurateFun(x[t]), 2);
    }

    std::cout<<"Time: "<<x[n] <<" s, Temp = "<<y[n]<<"K, avg square error = "<<errors/n<<std::endl;
    std::vector<std::vector<double>> results;
    results.push_back(x);
    results.push_back(y);
    return results;
}

std::vector<std::vector<double>> metodaPunktuSrodkowego(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double)) {
    double h = (cooling_time - starting_time)/n;
    double errors = 0;
    std::vector<double> x(n+1);
    std::vector<double> y(n+1);
    x[0] = starting_time;
    y[0] = T0;
    //metoda punktu środkowego
    for (int t = 1; t <= n; t++) {
        x[t] = starting_time + h*t;
        y[t] = y[t-1] + h * fun(y[t-1]+h/2*fun(y[t-1], a, b), a, b);
        errors += pow(y[t]-accurateFun(x[t]), 2);
    }

    std::cout<<"Time: "<<x[n] <<" s, Temp = "<<y[n]<<"K, avg square error = "<<errors/n<<std::endl;
    std::vector<std::vector<double>> results;
    results.push_back(x);
    results.push_back(y);
    return results;
}

std::vector<std::vector<double>> metodaRungegoKutty(int n, double starting_time, double cooling_time, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double)) {
    double h = (cooling_time - starting_time)/n;
    double errors = 0;
    std::vector<double> x(n+1);
    std::vector<double> y(n+1);
    x[0] = starting_time;
    y[0] = T0;
    //metoda Rungego-Kutty czwartego rzędu
    for (int t = 1; t <= n; t++) {
        x[t] = starting_time + h*t;

        double k1 = h * fun(y[t-1],a,b);
        double k2 = h * fun(y[t-1]+k1/2,a,b);
        double k3 = h * fun(y[t-1]+k2/2,a,b);
        double k4 = h * fun(y[t-1]+k3,a,b);

        double delta = 1.0/6.0 * (k1 +2*k2 + 2*k3 + k4);

        y[t] = y[t-1] + delta;

        errors += pow(y[t]-accurateFun(x[t]), 2);
    }

    std::cout<<"Time: "<<x[n] <<" s, Temp = "<<y[n]<<"K, avg square error = "<<errors/n<<std::endl;
    std::vector<std::vector<double>> results;
    results.push_back(x);
    results.push_back(y);
    return results;
}

// =============== Rozwiązywanie równań nieliniowych metodami Bisekcji, Newtona (analitycznie i numerycznie) oraz Siecznych ===============
std::vector<double> MetodaBisekcji(double aBis, double bBis, double(*fun)(double)) {
    std::vector<double> result;
    double step = 0.001;
    double left = aBis;

    if (fun(left) == 0) result.push_back(left);

    //idziemy po przedziale małymi krokami i szukamy zmiany znaku
    while (left < bBis) {
        double right = left + step;
        if (right > bBis) right = bBis;

        if (fun(right) == 0) {
            result.push_back(right);
        }
        else if (fun(left) * fun(right) < 0) {
            double l = left;
            double r = right;
            double s = (l + r)/2;
            for (int i = 0; i < MAX_ITER && fabs(fun(s)) > ACCURACY; i++) {
                if (fun(s) * fun(l) < 0) r = s;
                else l = s;
                s = (l + r)/2;
                std::cout<<s<<std::endl;
            }
            std::cout<<std::endl;

            //przy pierwiastku wartość funkcji maleje, przy asymptocie (np. 1/x) rośnie
            if (fabs(fun(s)) < fabs(fun(left)) || fabs(fun(s)) < fabs(fun(right))) result.push_back(s);
        }
        left = right;
    }
    return result;
}

std::vector<double> NewtonAnalitycal(std::vector<double> potSol, double (*fun)(double), double (*derivative)(double)) {
    //sprawdzenie analityczne
    std::cout<<"=========Metoda Newtona (pochodne analityczne)========="<<std::endl;
    std::vector<double> resultNewt, xNewt;
    for (int i = 0; i <potSol.size(); i++) {
        xNewt.push_back(potSol[i]);
        double x = 0.0;
        x = xNewt[0] - fun(xNewt[0])/derivative(xNewt[0]);

        int j=0;
        while (abs(x-xNewt[j]) >= ACCURACY && j < MAX_ITER) {
            xNewt.push_back(x);
            j++;
            x = xNewt[j] - fun(xNewt[j])/derivative(xNewt[j]);
        }
        if (j < MAX_ITER && isfinite(x)) resultNewt.push_back(x);
        else std::cout<<"Brak zbieżności dla punktu startowego "<<potSol[i]<<std::endl;
        for (int i = 0; i < xNewt.size(); i++) {
            std::cout << xNewt[i] << std::endl;
        }
        xNewt.clear();
    }

    std::cout<<"Dokładne miejsca zerowe: "<< resultNewt.size() << std::endl;
    for (int i = 0; i <resultNewt.size(); i++) {
        std::cout << resultNewt[i] << std::endl;
    }
    return resultNewt;
}

std::vector<double> NewtonNumerical(std::vector<double> potSol, double (*fun)(double), double (*numerical_derivative)(double (*func)(double), double, double)) {
    std::cout<<"=========Metoda Newtona (pochodne numeryczne)========="<<std::endl;
    std::vector<double> resultNumNewt, xNumNewt;
    for (int i = 0; i <potSol.size(); i++) {
        xNumNewt.push_back(potSol[i]);
        double x = 0.0;

        x = xNumNewt[0] - fun(xNumNewt[0])/numerical_derivative(fun,xNumNewt[0],1e-8);

        int j=0;
        while (abs(x-xNumNewt[j]) >= ACCURACY && j < MAX_ITER) {
            xNumNewt.push_back(x);
            j++;
            x = xNumNewt[j] - fun(xNumNewt[j])/numerical_derivative(fun, xNumNewt[j],1e-8);
        }
        if (j < MAX_ITER && isfinite(x)) resultNumNewt.push_back(x);
        else std::cout<<"Brak zbieżności dla punktu startowego "<<potSol[i]<<std::endl;
        for (int i = 0; i < xNumNewt.size(); i++) {
            std::cout << xNumNewt[i] << std::endl;
        }
        xNumNewt.clear();
    }

    std::cout<<"Dokładne miejsca zerowe: "<< resultNumNewt.size() << std::endl;
    for (int i = 0; i <resultNumNewt.size(); i++) {
        std::cout << resultNumNewt[i] << std::endl;
    }
    return resultNumNewt;
}

std::vector<double> metodaSiecznych(std::vector<double> potSol, double(*fun)(double)) {
    //metoda siecznych
    std::cout<<"=========Metoda Siecznych========="<<std::endl;
    std::vector<double> resultSiecz, xSiecz;
    for (int i = 0; i <potSol.size(); i++) {
        xSiecz.push_back(potSol[i]-ACCURACY);
        xSiecz.push_back(potSol[i]);
        double x = 0.0;
        x = xSiecz[1] - fun(xSiecz[1])*(xSiecz[1] - xSiecz[0])/(fun(xSiecz[1]) - fun(xSiecz[0]));

        int j=1;
        while (abs(x-xSiecz[j]) >= ACCURACY && j < MAX_ITER) {
            xSiecz.push_back(x);
            j++;
            x = xSiecz[j] - fun(xSiecz[j])*(xSiecz[j] - xSiecz[j-1])/(fun(xSiecz[j]) - fun(xSiecz[j-1]));
        }
        if (j < MAX_ITER && isfinite(x)) resultSiecz.push_back(x);
        else std::cout<<"Brak zbieżności dla punktu startowego "<<potSol[i]<<std::endl;
        for (int i = 0; i < xSiecz.size(); i++) {
            std::cout << xSiecz[i] << std::endl;
        }
        xSiecz.clear();
    }

    std::cout<<"Dokładne miejsca zerowe: "<< resultSiecz.size() << std::endl;
    for (int i = 0; i <resultSiecz.size(); i++) {
        std::cout << resultSiecz[i] << std::endl;
    }
    return resultSiecz;
}
