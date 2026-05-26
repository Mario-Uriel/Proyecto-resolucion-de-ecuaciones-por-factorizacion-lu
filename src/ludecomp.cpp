#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Este programa implementa el flujo completo del pseudocodigo:
// Ludecomp(a, b, n, tol, x, er)
//   - Decompose con redondeo parcial escalado usando arreglos o y s.
//   - Substitute usando la matriz LU compacta y el orden o.
//
// Uso:
// 1) Ingresar n.
// 2) Ingresar A (n x n) por filas.
// 3) Ingresar b (n valores).
// 4) Ingresar tol (tolerancia, por ejemplo 1e-12).

using Matrix = std::vector<std::vector<double>>;

struct DecomposeResult {
    bool ok;
    int er;
    double failingRatio;
    std::string error;
};

void pivot(const Matrix& a, std::vector<int>& o, const std::vector<double>& s, int n, int k) {
    int p = k;
    double big = std::abs(a[o[k]][k] / s[o[k]]);

    for (int ii = k + 1; ii < n; ++ii) {
        const double dummy = std::abs(a[o[ii]][k] / s[o[ii]]);
        if (dummy > big) {
            big = dummy;
            p = ii;
        }
    }

    const int dummy = o[p];
    o[p] = o[k];
    o[k] = dummy;
}

DecomposeResult decompose(Matrix& a, int n, double tol, std::vector<int>& o, std::vector<double>& s) {
    DecomposeResult result;
    result.ok = false;
    result.er = 0;
    result.failingRatio = 0.0;

    for (int i = 0; i < n; ++i) {
        o[i] = i;
        s[i] = std::abs(a[i][0]);

        for (int j = 1; j < n; ++j) {
            if (std::abs(a[i][j]) > s[i]) {
                s[i] = std::abs(a[i][j]);
            }
        }

        if (s[i] == 0.0) {
            result.er = -1;
            result.error = "Fila con todos ceros detectada; matriz singular.";
            return result;
        }
    }

    for (int k = 0; k < n - 1; ++k) {
        pivot(a, o, s, n, k);

        const double ratio = a[o[k]][k] / s[o[k]];
        if (std::abs(ratio) < tol) {
            result.er = -1;
            result.failingRatio = ratio;
            result.error = "Redondeo menor que tolerancia durante Decompose.";
            return result;
        }

        for (int i = k + 1; i < n; ++i) {
            const double factor = a[o[i]][k] / a[o[k]][k];
            a[o[i]][k] = factor;

            for (int j = k + 1; j < n; ++j) {
                a[o[i]][j] = a[o[i]][j] - factor * a[o[k]][j];
            }
        }
    }

    const double finalRatio = a[o[n - 1]][n - 1] / s[o[n - 1]];
    if (std::abs(finalRatio) < tol) {
        result.er = -1;
        result.failingRatio = finalRatio;
        result.error = "Pivote final menor que tolerancia.";
        return result;
    }

    result.ok = true;
    return result;
}

std::vector<double> substitute(const Matrix& a, const std::vector<int>& o, int n, const std::vector<double>& bInput) {
    std::vector<double> y(n, 0.0);
    std::vector<double> x(n, 0.0);

    // Sustitucion hacia adelante sobre ecuaciones ordenadas por o.
    y[0] = bInput[o[0]];
    for (int i = 1; i < n; ++i) {
        double sum = bInput[o[i]];
        for (int j = 0; j < i; ++j) {
            sum = sum - a[o[i]][j] * y[j];
        }
        y[i] = sum;
    }

    // Sustitucion hacia atras para obtener x.
    x[n - 1] = y[n - 1] / a[o[n - 1]][n - 1];
    for (int i = n - 2; i >= 0; --i) {
        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum = sum + a[o[i]][j] * x[j];
        }
        x[i] = (y[i] - sum) / a[o[i]][i];
    }

    return x;
}

int main() {
    std::cout << "Ludecomp(a,b,n,tol,x,er) con redondeo parcial escalado\n";
    std::cout << "Ingrese la dimension n: ";

    int n;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: dimension invalida.\n";
        return 1;
    }

    Matrix a(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);

    std::cout << "Ingrese la matriz A (" << n << "x" << n << ") por filas:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(std::cin >> a[i][j])) {
                std::cerr << "Error: entrada invalida en A.\n";
                return 1;
            }
        }
    }

    std::cout << "Ingrese el vector b (" << n << " valores):\n";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> b[i])) {
            std::cerr << "Error: entrada invalida en b.\n";
            return 1;
        }
    }

    std::cout << "Ingrese la tolerancia tol (ejemplo: 1e-12): ";
    double tol;
    if (!(std::cin >> tol) || tol <= 0.0) {
        std::cerr << "Error: tolerancia invalida.\n";
        return 1;
    }

    int er = 0;
    std::vector<int> o(n, 0);
    std::vector<double> s(n, 0.0);

    const DecomposeResult decomp = decompose(a, n, tol, o, s);
    if (!decomp.ok) {
        er = -1;
        std::cout << "er = " << er << '\n';
        if (decomp.failingRatio != 0.0) {
            std::cout << "Ratio redondeo/s = " << decomp.failingRatio << '\n';
        }
        std::cout << "Error: " << decomp.error << '\n';
        return 1;
    }

    const std::vector<double> x = substitute(a, o, n, b);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "er = " << er << '\n';
    std::cout << "Vector solucion x:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "x" << (i + 1) << " = " << x[i] << '\n';
    }

    return 0;
}
