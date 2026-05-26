#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Este programa resuelve sistemas Ax = b por factorizacion LU con redondeo parcial.
// Uso rapido por consola:
// 1) Ingresar n (dimension del sistema).
// 2) Ingresar los n*n coeficientes de A por filas.
// 3) Ingresar los n valores de b.
// 4) El programa imprime la solucion aproximada x.

using Matrix = std::vector<std::vector<double>>;

struct LUResult {
    Matrix L;
    Matrix U;
    std::vector<int> permutation;
    bool ok;
    std::string error;
};

LUResult factorizeLU(const Matrix& input) {
    const double eps = 1e-12;
    const int n = static_cast<int>(input.size());

    LUResult result;
    result.L = Matrix(n, std::vector<double>(n, 0.0));
    result.U = input;
    result.permutation.resize(n);
    result.ok = false;

    for (int i = 0; i < n; ++i) {
        result.permutation[i] = i;
    }

    // Algoritmo principal: para cada columna k se busca redondeo,
    // se intercambian filas y se eliminan elementos bajo la diagonal.
    for (int k = 0; k < n; ++k) {
        int pivot = k;
        double best = std::abs(result.U[k][k]);

        for (int i = k + 1; i < n; ++i) {
            const double candidate = std::abs(result.U[i][k]);
            if (candidate > best) {
                best = candidate;
                pivot = i;
            }
        }

        // Si el redondeo es casi cero, la matriz no es factorizable de forma estable.
        if (best < eps) {
            result.error = "La matriz es singular o casi singular; no se puede factorizar LU.";
            return result;
        }

        if (pivot != k) {
            std::swap(result.U[pivot], result.U[k]);
            std::swap(result.permutation[pivot], result.permutation[k]);

            for (int j = 0; j < k; ++j) {
                std::swap(result.L[pivot][j], result.L[k][j]);
            }
        }

        // En LU de Doolittle, la diagonal de L vale 1.
        result.L[k][k] = 1.0;

        for (int i = k + 1; i < n; ++i) {
            const double factor = result.U[i][k] / result.U[k][k];
            result.L[i][k] = factor;

            for (int j = k; j < n; ++j) {
                result.U[i][j] -= factor * result.U[k][j];
            }
        }
    }

    result.ok = true;
    return result;
}

std::vector<double> forwardSubstitution(const Matrix& L, const std::vector<double>& b) {
    const int n = static_cast<int>(b.size());
    std::vector<double> y(n, 0.0);

    // Resuelve Ly = b (sustitucion hacia adelante).
    for (int i = 0; i < n; ++i) {
        double sum = b[i];
        for (int j = 0; j < i; ++j) {
            sum -= L[i][j] * y[j];
        }
        y[i] = sum / L[i][i];
    }

    return y;
}

std::vector<double> backwardSubstitution(const Matrix& U, const std::vector<double>& y) {
    const int n = static_cast<int>(y.size());
    std::vector<double> x(n, 0.0);

    // Resuelve Ux = y (sustitucion hacia atras).
    for (int i = n - 1; i >= 0; --i) {
        double sum = y[i];
        for (int j = i + 1; j < n; ++j) {
            sum -= U[i][j] * x[j];
        }
        x[i] = sum / U[i][i];
    }

    return x;
}

int main() {
    std::cout << "Resolucion de sistemas Ax = b por factorizacion LU\n";
    std::cout << "Ingrese la dimension n del sistema: ";

    int n;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: dimension invalida.\n";
        return 1;
    }

    Matrix A(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);

    std::cout << "Ingrese los coeficientes de la matriz A (" << n << "x" << n << ") por filas:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(std::cin >> A[i][j])) {
                std::cerr << "Error: entrada invalida en A.\n";
                return 1;
            }
        }
    }

    std::cout << "Ingrese los valores del vector b (" << n << " valores):\n";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> b[i])) {
            std::cerr << "Error: entrada invalida en b.\n";
            return 1;
        }
    }

    // Paso 1: factorizar A en L y U, considerando redondeo parcial.
    const LUResult lu = factorizeLU(A);
    if (!lu.ok) {
        std::cerr << "Error: " << lu.error << "\n";
        return 1;
    }

    // Paso 2: aplicar la misma permutacion de filas al vector b.
    std::vector<double> pb(n, 0.0);
    for (int i = 0; i < n; ++i) {
        pb[i] = b[lu.permutation[i]];
    }

    // Paso 3: resolver de forma secuencial Ly = Pb y luego Ux = y.
    const std::vector<double> y = forwardSubstitution(lu.L, pb);
    const std::vector<double> x = backwardSubstitution(lu.U, y);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Solucion aproximada (vector x):\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "x" << (i + 1) << " = " << x[i] << "\n";
    }

    return 0;
}
