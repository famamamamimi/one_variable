#include <iostream>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <windows.h>
#include "PolStr/lib/PolStr.h"
using namespace std;

double dichotomy(const char* pstr, double a, double b, const double eps) {
    while (((b - a) / 2) >= eps) {
        const double c = (a + b) / 2;
        const double fa = EvalPolStr(pstr, a, 0);
        const double fc = EvalPolStr(pstr, c, 0);
        if (fa * fc <= 0) b = c;
        else a = c;
    }
    return (a + b) / 2;
}

double chord(const char* pstr, double a, double b, const double eps) {
    double c = a, c_prev;
    do {
        c_prev = c;
        const double fa = EvalPolStr(pstr, a, 0);
        const double fb = EvalPolStr(pstr, b, 0);
        if (fa-fb == 0) {
            std::cout << "difference is zero" << std::endl;
            return c_prev;
        }
        c = a - (fa / (fb - fa)) * (b - a);
        double fc = EvalPolStr(pstr, c, 0);
        if (fa * fc <= 0) b = c;
        else a = c;
    } while (abs(c - c_prev) >= eps);
    return c;
}

double goldenRatio(const char* pstr, double a, double b, const double eps) {
    const double y = (std::sqrt(5) + 1) / 2;
    while (((b - a) / 2) >= eps) {
        const double d = a + (b - a) / y;
        const double c = a + (b - a) / (y * y);
        const double fa = EvalPolStr(pstr, a, 0);
        const double fd = EvalPolStr(pstr, d, 0);
        if (fa*fd <= 0) b = d;
        else a = c;
    }
    return (a + b) / 2;
}

double newton(const char* pstr, const double a, const double b, const double eps) {
    double x, phi;
    const double fa = EvalPolStr(pstr, a, 0);
    const double fb = EvalPolStr(pstr, b, 0);
    if (fa * EvalPolStr(pstr, a, 2) > 0) phi = a;
    else phi = b;
    do {
        x = phi;
        const double der = EvalPolStr(pstr, x, 1);
        if (der == 0) {
            std::cout << "derivative is zero" << std::endl;
            return x;
        }
        phi = x - (EvalPolStr(pstr,x,0))/der;
    } while (abs(phi - x) >= eps);
    return phi;
}

double iterations(const char* pstr, const double a, const double b, const double eps) {
    double max_der = 0, x;
    const size_t n = 1000;

    for (int i = 0; i <= n; i++) {
        x = a + i * (b - a) / n;
        double der = abs(EvalPolStr(pstr, x, 1));
        if (der > max_der) max_der = der;
    }

    if (max_der == 0 ) {
        std::cout << "maximum derivative is zero" << std::endl;
        return (a+b)/2;
    }

    bool condition = true;
    for (int i = 0; i <= n; i++) {
        x = a + i * (b - a) / n;
        double fder = EvalPolStr(pstr, x, 1);
        double phi_der = 1.0 - fder / max_der;
        if (fabs(phi_der) >= 1) {
            condition = false;
            break;
        }
    }

    if (!condition) {
        std::cout << "Warning: |phi'(x)| < 1" << std::endl;
        return a;
    }

    double phi = (a + b) / 2;

    do {
        x = phi;
        phi = x - EvalPolStr(pstr, x, 0) / max_der;
    } while (abs(phi - x) >= eps);
    return phi;
}

double combined(const char* pstr, double a, double b, const double eps) {
    while ((b - a) / 2 >= eps) {
        const double fa = EvalPolStr(pstr, a, 0);
        const double fb = EvalPolStr(pstr, b, 0);
        const double c = a - (fa * (b - a)) / (fb - fa);
        if (fa * EvalPolStr(pstr, a, 2) > 0) {
            a = a - fa / EvalPolStr(pstr, a, 1);
            b = c;
        } else if (fb * EvalPolStr(pstr, b, 2) > 0) {
            a = c;
            b = b - fb / EvalPolStr(pstr, b, 1);
        } else {
            const double mid = (a + b ) / 2;
            const double fmid = EvalPolStr(pstr, mid, 0);
            if (fa * fmid < 0) b = mid;
            else a = mid;
        }
    }
    return (a + b) / 2;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    ifstream file("file.txt");
    if (!file.is_open()) {
        std::cout << "No file";
        return 1;
    }
    int n;
    file >> n;
    file.ignore();

    char function[256];
    file >> function;
    char* pstr = CreatePolStr(function, 0);

    double a, b;
    file >> a >> b;

    double eps;
    file >> eps;

    file.close();

    double x;
    switch (n) {
        case 1:
            x = dichotomy(pstr, a, b, eps);
            break;
        case 2:
            x = chord(pstr, a, b, eps);
            break;
        case 3:
            x = goldenRatio(pstr, a, b, eps);
            break;
        case 4:
            x = newton(pstr, a, b, eps);
            break;
        case 5:
            x = iterations(pstr, a, b, eps);
            break;
        case 6:
            x = combined(pstr, a, b, eps);
            break;
        default:
            cout << "Error: invalid method number (1-6)" << endl;
            return 1;
    }

    double func = EvalPolStr(pstr, x, 0);

    ofstream outputFile("output.txt");
    if (!outputFile.is_open()) {
        std::cout << "Cannot create output file";
        return 1;
    }

    outputFile << fixed << setprecision(8);
    outputFile << x << std::endl;
    outputFile << func << std::endl;
    outputFile << eps << std::endl;

}
