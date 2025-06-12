#include "library.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
#include <fstream>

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
    int n = length(x)/interval+1;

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

    while (temp!="f(xi):") {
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
    while (temp!="xi:") inputFile >> temp;
    inputFile >> temp;

    while (temp!="f(xi):") {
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
    double max = a[i][j];
    int maxIndex = i;
    for (int k = i; k < n; k++) {
        if (a[k][j] > max) {
            max = a[k][j];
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
        if (a[i][j] < 0.0001 && a[i][j] > 0 || a[i][j] > -0.0001 && a[i][j] < 0) a[i][j] = 0;
    }
}

vector<double> gaussElimination(int n, vector<vector<double>> a, vector<double> b) {
    vector<vector<double>> aOriginal(n,vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) aOriginal[i][j] = a[i][j];
    }
    //gauss
    for (int i = 0; i < n+1; i++) {
        for (int j = 0; j < n; j++) {
            if (i==j && a[j][i] == 0) {
                int row = findMaxInCol(a,j,i,n);
                swapRows(a,j,row);
            }
        }
    }

    bool flag = true;

    for (int i = 0; i < n+1; i++) {
        double controlSum = 0;
        for (int j = 0; j < n; j++) {
            if (j>i) {
                double multiplier = -1*(a[j][i]/a[i][i]);
                multiplyRow(a,j,i,multiplier);
                display(a);
            }
            if (i<n) controlSum += a[i][j];
        }
        if (i<n && controlSum == 0) {
            cout<<"Układ nieoznaczony, nieskończenie wiele rozwiązań!"<<endl;
            i = n+1;
            flag = false;
        }
    }
    vector<double> result(n);
    if (flag) {


        for (int i = n-1; i >= 0; i--) {
            double sum = 0;
            for (int j = n; j >= i; j--) {
                if (j == i) result[i] = sum/a[i][j];
                if (j == n) sum += a[i][j];
                else sum -= a[i][j]*result[j];
            }
        }

        for (int i = 0; i < result.size(); i++) {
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
            double resultOfCheck = sum-b[i];
            if (fabs(sum-b[i]) < ACCURACY) resultOfCheck = 0;
            cout<<"\t"<<sum<<" - "<<b[i]<<" = "<<resultOfCheck<<endl;
        }
    }

    return result;
}


vector<double> solveLUDecomp(int n, vector<vector<double>> a, vector<double> b) {
    for (int i = 0; i < n+1; i++) {
        for (int j = 0; j < n; j++) {
            if (i==j && a[j][i] == 0) {
                int row = findMaxInCol(a,j,i,n);
                swapRows(a,j,row);
            }
        }
    }



        //algorytm
        vector<vector<double>> L(n, vector<double>(n));
        vector<vector<double>> U(n, vector<double>(n));
        vector<double> x(n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    L[i][j] = 1;
                }
                if (i < j) {
                    L[i][j] = 0;
                }
                if (j < i) {
                    U[i][j] = 0;
                }
            }
        }


        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i==0) U[i][j] = a[i][j];
                if (i>0 && j<i) {
                    double sum = 0;
                    for (int k = 0; k < n; k++) {
                        if (k!=j) sum += L[i][k] * U[k][j];
                    }
                    L[i][j] = (a[i][j] - sum)/U[j][j];
                }
                if (i>0 && j>=i) {
                    double sum = 0;
                    for (int k = 0; k < n; k++) {
                        if (k != i) sum += L[i][k] * U[k][j];
                    }
                    U[i][j] = a[i][j] - sum;
                }
            }
        }

    cout<<"L:"<<endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout<<L[i][j]<<"\t";
        }
        cout<<endl;
    }

    bool flag = true;

    cout<<"\nU:"<<endl;
    for (int i = 0; i < n; i++) {
        double controlSum = 0;
        for (int j = 0; j < n; j++) {
            cout<<U[i][j]<<"\t";
            controlSum += U[i][j];
        }
        if (controlSum == 0) flag = false;
        cout<<endl;
    }

    if (!flag) cout<<"Układ sprzeczny"<<endl;
    else {
        //rozwiazanie
        vector<double> z(n);
        z[0] = b[0];

        for (int i = 1; i < L.size(); i++) {
            for (int j = 0; j < L[i].size(); j++) {
                double sum = 0;
                for (int k = 0; k < n; k++) {
                    if (k!=i) sum += L[i][k] * z[k];
                }
                z[i] = (b[i]-sum)/L[i][i];
            }
        }

        cout<<"\nZ:"<<endl;
        for (int i = 0; i < n; i++) {
            cout<<z[i]<<endl;
        }

        cout<<"\nX"<<endl;


        x[0] = z[0];

        for (int i = n-1; i >= 0; i--) {
            for (int j = n-1; j >= 0; j--){
                double sum = 0;
                for (int k = 0; k < n; k++) {
                    if (k!=i) sum += U[i][k] * x[k];
                }
                x[i] = (z[i]-sum)/U[i][i];
            }
        }

        for (int i = 0; i < n; i++) {
            cout<<x[i]<<endl;
        }

        cout<<endl;
        cout<<"Sprawdzenie (wartość oczekiwana to 0):\n";

        for (int i = 0; i < n; i++) {
            double result1 = 0;
            for (int j = 0; j < n; j++) {
                result1 += x[j]*a[i][j];
            }
            double diff = result1 - b[i];
            if (abs(diff) < ACCURACY) diff = 0;
            cout<<i+1<<": "<<result1<<" - "<<b[i]<<" = "<<diff<<endl;
        }
    }

    return x;
}
// =============== Całkowanie numeryczne - metodą trapezów, prostokątów i Simpsona ===============
double horPolyValue (double x, Node* factors, int n) {
    if (n == 0) return 0;

    Node* temp = factors;
    n--;
    double b = horPolyValue(x,temp->next,n);
    double value = temp->value + x*b;

    return value;
}

double obliczBlad(double refValue, double x) {
    return abs(refValue-x);
}

vector<double>  metodaTrapezów(Node* factors, double a, double b, int N, int k) {

    vector<double> trapRes;

    double sum = 0;
    double interval = 4.0/k;


    for (double i = a; i <= b-interval; i+=interval) {
        double iloczyn = 0;
        double h = interval;
        double podstawy = horPolyValue(i,factors,N+1) + horPolyValue(i+interval,factors,N+1);
        iloczyn = h*podstawy;
        sum += iloczyn;
    }
    sum /= 2;

    trapRes.push_back(sum);

    cout<<", trap = "<<sum<<", błąd = "<<obliczBlad(sum)<<" | ";
    return trapRes;

}

vector<double> metodaProstokątów(Node* factors, double a, double b, int N, int k) {
    vector<double> prostRes;
    //metoda prostokątów
    double sumP = 0;

    double intervalP = 4.0/k;

    for (double i = a; i <= b-intervalP; i+=intervalP) {
        double iloczyn = 0;
        iloczyn = intervalP * horPolyValue(i,factors,N+1);
        sumP += iloczyn;
    }
    prostRes.push_back(sumP);

    cout<<", prost = "<<sumP<<", błąd = "<<obliczBlad(sumP)<<" | ";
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
    cout<<" Simps = "<<sumS<<", błąd = "<<obliczBlad(sumS)<<endl;
    return simpRes;
}

// =============== Całkowanie metodą kwadratury Gaussa dla 2,3 i 4 węzłów ===============

double kwadraturaGaussa2(int k, double a1, double b1, double (*fun)(double)){
    double X2[2] = {-1.0/sqrt(3), 1.0/sqrt(3)};
    double W2[2] = {1.0, 1.0};
    double BigSum1 = 0;
    for (int j = 1; j <= k; j++) {
        double sum1 = 0;
        double bPartial = a1 + j*abs(a1-b1)/k;
        double aPartial = a1 + (j-1)*abs(a1-b1)/k;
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
        double bPartial = a1 + j*abs(a1-b1)/k;
        double aPartial = a1 + (j-1)*abs(a1-b1)/k;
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
        double bPartial = a1 + j*abs(a1-b1)/k;
        double aPartial = a1 + (j-1)*abs(a1-b1)/k;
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
       //algorytm
        vector<vector<double>> L(n, vector<double>(n));
        vector<vector<double>> U(n, vector<double>(n));
        vector<double> x(n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    L[i][j] = 1;
                }
                if (i < j) {
                    L[i][j] = 0;
                }
                if (j < i) {
                    U[i][j] = 0;
                }
            }
        }


        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i==0) U[i][j] = A[i][j];
                if (i>0 && j<i) {
                    double sum = 0;
                    for (int k = 0; k < n; k++) {
                        if (k!=j) sum += L[i][k] * U[k][j];
                    }
                    L[i][j] = (A[i][j] - sum)/U[j][j];
                }
                if (i>0 && j>=i) {
                    double sum = 0;
                    for (int k = 0; k < n; k++) {
                        if (k != i) sum += L[i][k] * U[k][j];
                    }
                    U[i][j] = A[i][j] - sum;
                }
            }
        }

    cout<<"L:"<<endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout<<L[i][j]<<"\t";
        }
        cout<<endl;
    }

    bool flag = true;

    cout<<"\nU:"<<endl;
    for (int i = 0; i < n; i++) {
        double controlSum = 0;
        for (int j = 0; j < n; j++) {
            cout<<U[i][j]<<"\t";
            controlSum += U[i][j];
        }
        if (controlSum == 0) flag = false;
        cout<<endl;
    }

    if (!flag) cout<<"Układ sprzeczny"<<endl;
    else {
        //rozwiazanie
        vector<double> z(n);
        z[0] = B[0];

        for (int i = 1; i < L.size(); i++) {
            for (int j = 0; j < L[i].size(); j++) {
                double sum = 0;
                for (int k = 0; k < n; k++) {
                    if (k!=i) sum += L[i][k] * z[k];
                }
                z[i] = (B[i]-sum)/L[i][i];
            }
        }

        cout<<"\nZ:"<<endl;
        for (int i = 0; i < n; i++) {
            cout<<z[i]<<endl;
        }

        cout<<"\nX"<<endl;


        x[0] = z[0];

        for (int i = n-1; i >= 0; i--) {
            for (int j = n-1; j >= 0; j--){
                double sum = 0;
                for (int k = 0; k < n; k++) {
                    if (k!=i) sum += U[i][k] * x[k];
                }
                x[i] = (z[i]-sum)/U[i][i];
            }
        }

        for (int i = 0; i < n; i++) {
            cout<<x[i]<<endl;
        }

        cout<<endl;
        cout<<"Sprawdzenie (wartość oczekiwana to 0):\n";

        for (int i = 0; i < n; i++) {
            double result1 = 0;
            for (int j = 0; j < n; j++) {
                result1 += x[j]*A[i][j];
            }
            double diff = result1 - B[i];
            if (abs(diff) < ACCURACY) diff = 0;
            cout<<i+1<<": "<<result1<<" - "<<B[i]<<" = "<<diff<<endl;
        }
    }
    return x;
}

// =============== Rozwiązywanie równań różniczkowych - Metoda Eulera ===============
std::vector<std::vector<double>> EulerDiffSolver(double cooling_time, double starting_time, int n, double T0, double a, double b, double (*fun)(double, double, double), double long (*accurateFun)(double)) {
    double h = (cooling_time - starting_time)/n;

    std::vector<double> x(n);//x - time t [s]
    std::vector<double> y(n);//y - temperature T [K]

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
    std::vector<double> x(n);
    std::vector<double> y(n);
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
    std::vector<double> x(n);
    std::vector<double> y(n);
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
    std::vector<double> x(n);
    std::vector<double> y(n);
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

// =============== Rozwiązywanie równań różniczkowych nieliniowych metodami Bisekcji, Newtona (analitycznie i numerycznie) oraz Siecznych ===============
std::vector<double> MetodaBisekcji(double aBis, double bBis, double(*fun)(double)) {
    std::vector<double> result;
    double yB=aBis+0.01;
    double rightEnd = yB;
    while (yB <= bBis) {

        if (fun(aBis) == 0) {
            result.push_back(aBis);
            aBis = yB;
            yB = yB + 0.001;
        }
        rightEnd = yB;
        if (fun(aBis) * fun(yB) < 0) {
            double s = (aBis + yB)/2;
            while (abs(fun(s)) > ACCURACY) {
                s = (aBis + yB)/2;
                std::cout<<s<<std::endl;
                if (fun(s) * fun(aBis) < 0) yB = s;
                else if (fun(s) * fun(yB) < 0) aBis = s;
            }
            std::cout<<std::endl;
            result.push_back(s);
            aBis = rightEnd;
        }else {
            yB = rightEnd + 0.001;
        }

            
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
        while (abs(x-xNewt[j]) >= ACCURACY) {
            xNewt.push_back(x);
            j++;
            x = xNewt[j] - fun(xNewt[j])/derivative(xNewt[j]);
        }
        resultNewt.push_back(x);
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
        while (abs(x-xNumNewt[j]) >= ACCURACY) {
            xNumNewt.push_back(x);
            j++;
            x = xNumNewt[j] - fun(xNumNewt[j])/numerical_derivative(fun, xNumNewt[j],1e-8);
        }
        resultNumNewt.push_back(x);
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
        while (abs(x-xSiecz[j]) >= ACCURACY) {
            xSiecz.push_back(x);
            j++;
            x = xSiecz[j] - fun(xSiecz[j])*(xSiecz[j] - xSiecz[j-1])/(fun(xSiecz[j]) - fun(xSiecz[j-1]));
        }
        resultSiecz.push_back(x);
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
