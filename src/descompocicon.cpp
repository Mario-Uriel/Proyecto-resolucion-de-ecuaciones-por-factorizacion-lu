#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Este programa realiza SOLO la descomposicion LU sin redondeo,
// siguiendo exactamente el pseudocodigo compartido por el proyecto.
// Archivo pedido: descompocicon.cpp
// Uso por consola:
// 1) Ingresa n.
// 2) Ingresas la matriz A de n x n por filas.
// 3) El programa imprime L y U.

using Matrix = std::vector<std::vector<double>>;

struct DecompositionResult {
    Matrix L;
    Matrix U;
    bool ok;
    std::string error;
};

DecompositionResult decomposeLU(const Matrix& input) {
    const double eps = 1e-12;
    const int n = static_cast<int>(input.size());

    DecompositionResult result;
    result.L = Matrix(n, std::vector<double>(n, 0.0));
    result.U = Matrix(n, std::vector<double>(n, 0.0));
    result.ok = false;

    // Se trabaja en una copia local para hacer la descomposicion "in place".
    Matrix a = input;

    // Pseudocodigo (adaptado a indices base 0):
    // for k = 0 .. n-2
    //   for i = k+1 .. n-1
    //     factor = a[i][k] / a[k][k]
    //     a[i][k] = factor
    //     for j = k+1 .. n-1
    //       a[i][j] = a[i][j] - factor * a[k][j]
    //     end for
    //   end for
    // end for
    for (int k = 0; k < n - 1; ++k) {
        if (std::abs(a[k][k]) < eps) {
            result.error = "Redondeo cero detectado; este algoritmo sin redondeo no puede continuar.";
            return result;
        }

        for (int i = k + 1; i < n; ++i) {
            const double factor = a[i][k] / a[k][k];
            a[i][k] = factor;

            for (int j = k + 1; j < n; ++j) {
                a[i][j] = a[i][j] - factor * a[k][j];
            }
        }
    }

    // Reconstruccion de L y U desde la matriz compacta "a":
    // - Debajo de diagonal: multiplicadores de L.
    // - Diagonal de L: unos.
    // - Encima y diagonal: U.
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i > j) {
                result.L[i][j] = a[i][j];
            } else if (i == j) {
                result.L[i][j] = 1.0;
                result.U[i][j] = a[i][j];
            } else {
                result.U[i][j] = a[i][j];
            }
        }
    }

    result.ok = true;
    return result;
}

void printMatrix(const Matrix& matrix, const std::string& name) {
    std::cout << name << ":\n";
    for (const auto& row : matrix) {
        for (double value : row) {
            std::cout << std::setw(12) << value << ' ';
        }
        std::cout << '\n';
    }
}

int main() {
    std::cout << "Descomposicion LU sin redondeo (segun pseudocodigo)\n";
    std::cout << "Ingrese la dimension n de la matriz: ";

    int n;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: dimension invalida.\n";
        return 1;
    }

    Matrix A(n, std::vector<double>(n, 0.0));

    std::cout << "Ingrese los elementos de A (" << n << "x" << n << ") por filas:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(std::cin >> A[i][j])) {
                std::cerr << "Error: entrada invalida en A.\n";
                return 1;
            }
        }
    }

    const DecompositionResult result = decomposeLU(A);
    if (!result.ok) {
        std::cerr << "Error: " << result.error << '\n';
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6);
    printMatrix(result.L, "Matriz L");
    printMatrix(result.U, "Matriz U");

    return 0;
}
