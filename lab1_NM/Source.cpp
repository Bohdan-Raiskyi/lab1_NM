#include <iostream>
#include <vector>
#include <cmath>
#include <Windows.h>
#include <iomanip>

using namespace std;


double f1(double x) {
    return x * x * x - 10 * x * x + 11 * x + 70;
}

double g1(double x) {
    return 3 * x * x - 20*x + 11;
}

double f2(double x) {
    return x * x * x - 7 * x * x - x + 7;
}

double g2(double x) {
    return 3 * x * x - 14 * x - 1;
}

double h2(double x) {
    return 6 * x - 14;
}

vector<pair<double, double>> search(double a, double b, double (*func)(double)) {

    vector<pair<double, double>> roots;

    while (a < b - 0.5) {

        if (func(b - 0.5) * func(b) < 0) {
            roots.push_back(make_pair(b - 0.5, b));
            b = b - 0.25;
        }
        b = b - 0.25;
    };

    if (roots.empty())
        cout << "Розв'язків немає" << endl;

    return roots;
};


double relax_iter_add(double x, double r, double (*f)(double)) {
    return x + r * f(x);
};

double relax_iter_sub(double x, double r, double (*f)(double)) {
    return x - r * f(x);
};

double newtons_mod_iter(double x, double g_x0, double (*f)(double)) {
    return x - f(x) / g_x0;
}

vector<vector<double>>relax(vector<pair<double, double>> vec, double (*f)(double), double (*g)(double), double eps) {

    vector<vector<double>> res_x;

    for (int i = 0; i < vec.size(); i++) {

        double g_a = abs(g(vec[i].first));
        if (g_a == 0) g_a = vec[i].first + 1e-10;

        double g_b = abs(g(vec[i].second));
        if (g_b == 0) g_b = vec[i].second - 1e-10;

        // Оскільки за графіками було встановлено,  що критичних точок на цих проміжках немає,
        // то m та M  визначаються як мінімум/максимум похідних з крайніх точок проміжку
        double m = min(g_a, g_b);
        double M = max(g_a, g_b);
        double r = 2 / (M + m);
        double q = (M - m) / (M + m);

        int iter = floor(log(abs(vec[i].second - vec[i].first) / eps) / log(1 / q)) + 1;
        cout << "Апріорна кількість ітерацій для кореня " << i+1 << ": " << iter << endl;
        //cout << (vec[i].second - vec[i].first) << endl;
        //cout << log(1 / q) << "    " << q << endl;
        vector<double> x;
        x.push_back(vec[i].second);

        bool sign;
        if (min(g(vec[i].first), g(vec[i].second)) < 0) sign = 1; // +
        else sign = 0; // -

        if (sign == 1) {
            for (int j = 0; j < iter; j++) {
                x.push_back(relax_iter_add(x[j], r, f));
            }
        }
        else {
            for (int j = 0; j < iter; j++) {
                x.push_back(relax_iter_sub(x[j], r, f));
            }
        }

        res_x.push_back(x);
    }

    return res_x;
}

vector<vector<double>>newtons_mod(vector<pair<double, double>> vec, double (*f)(double), double (*g)(double), double (*h)(double), double eps) {

    vector<vector<double>> res_x;

    for (int i = 0; i < vec.size(); i++) {

        double x0 = vec[i].second;
        if (!(f(x0) * h(x0)>0)) {
            x0 = vec[i].first;
            if (!(f(x0) * h(x0)>0)) {
                cout << "Проміжок [" << vec[i].first << ", " << vec[i].second
                    << "] не виконуються умова збіжності: f(x0) * h(x0)>0" << endl;
                continue;
            }
        }

        double g_x0 = g(x0);

        double g_a = abs(g(vec[i].first));
        if (g_a == 0) g_a = vec[i].first + 1e-10;

        double g_b = abs(g(vec[i].second));
        if (g_b == 0) g_b = vec[i].second - 1e-10;

        double h_a = abs(h(vec[i].first));
        double h_b = abs(h(vec[i].second));

        // Оскільки за графіками було встановлено,  що критичних точок на цих проміжках немає,
        // то m та M  визначаються як мінімум/максимум похідних з крайніх точок проміжку
        double m1 = min(g_a, g_b);
        double M2 = max(h_a, h_b);

        double q = (M2 * abs(vec[i].second - vec[i].first)) / (2 * m1);
        if (!(q < 1)) {
            cout << "Проміжок [" << vec[i].first << ", " << vec[i].second
                << "] не виконуються умова збіжності: q<1" << endl;
                continue;
        }

        int iter = floor(log2((log((vec[i].second - vec[i].first) / eps) / log(1 / q))+1)) + 1;

        vector<double> x;
        x.push_back(x0);

        for (int j= 0; j < iter; j++) {
            x.push_back(newtons_mod_iter(x[j], g_x0, f));
        }

        res_x.push_back(x);
    }

    return res_x;
}

int main() {

    SetConsoleOutputCP(1251);

    cout << fixed << setprecision(10);

    const int max_iter = 1000;
    int iter = 0;
    double a = -100, b = 100, eps = 1e-3; // інтервал заданий
    int e;

    do {
        /*cout << "Введіть проміжок (a,b): ";
        while (!(cin >> a >> b)) {
            cout << "Некоректний ввід! Введіть два числа: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        if (a >= b) {
            cout << "Помилка: a має бути менше за b!\n";
            continue;
        }*/

        cout << "Змінити eps? (1 - так, 2 - ні): ";
        while (!(cin >> e) || (e != 1 && e != 2)) {
            cout << "Некоректний вибір! Введіть 1 або 2: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        if (e == 1) {
            cout << "Введіть eps (0 < eps < 1): ";
            while (!(cin >> eps) || eps <= 0 || eps >= 1) {
                cout << "Некоректне eps! Введіть число між 0 та 1: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }

        break;

    } while (true);

    vector<pair<double, double>> roots1 = search(a, b, f1);
    /*for (int i = 0; i < roots1.size(); i++) {
        cout << "pair" << i + 1 << ":" << roots1[i].first << " " << roots1[i].second << endl;
    }*/

    cout << "== Метод релаксації == " << endl;
    vector<vector<double>> res1 = relax(roots1, f1, g1, eps);
    for (int i = 0; i < res1.size(); i++) {
        cout << "Наближення до кореня " << i + 1 << ":" << endl;
        for (size_t j = 0; j < res1[i].size(); j++) {
            cout << "  x[" << j << "] = " << res1[i][j] << "  f(" << res1[i][j] << ") = " << f1(res1[i][j]) << endl;
        }
    }

    vector<pair<double, double>> roots2 = search(a, b, f2);
    /*for (int i = 0; i < roots2.size(); i++) {
        cout << "pair" << i + 1 << ":" << roots2[i].first << " " << roots2[i].second << endl;
    }*/

    vector<vector<double>> res2 = newtons_mod(roots2, f2, g2, h2, eps);
    cout << endl;
    cout << "== Модифікований метод Ньютона == " << endl;
    for (int i = 0; i < res2.size(); i++) {
        cout << "Наближення до кореня " << i + 1 << ":" << endl;
        for (size_t j = 0; j < res2[i].size(); j++) {
            cout << "  x[" << j << "] = " << res2[i][j] << "  f(" << res2[i][j] << ") = " << f2(res2[i][j]) << endl;
        }
    }

    return 0;
}