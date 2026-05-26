#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// Este programa implementa el pseudocodigo SUB Substitute(a, n, b, x).
// Uso:
// 1) Ingresar n.
// 2) Ingresar la matriz compacta a (n x n) que ya contiene LU:
//    - Debajo de la diagonal: multiplicadores de L.
//    - Diagonal y arriba: matriz U.
// 3) Ingresar el vector b.
// 4) El programa aplica sustitucion hacia adelante y hacia atras para obtener x.

using Matrix = std::vector<std::vector<double>>;

struct SubstituteResult {
    std::vector<double> x;
    bool ok;
    std::string error;
};

SubstituteResult substitute(const Matrix& a, const std::vector<double>& bInput) {
    const double eps = 1e-12;
    const int n = static_cast<int>(a.size());

    SubstituteResult result;
    result.x = std::vector<double>(n, 0.0);
    result.ok = false;

    // Se modifica una copia de b porque el pseudocodigo va guardando
    // el resultado de sustitucion hacia adelante en el mismo vector b.
    std::vector<double> b = bInput;

    // Sustitucion hacia adelante (exactamente como el pseudocodigo):
    // for i = 2..n
    //   sum = b[i]
    //   for j = 1..i-1
    //     sum = sum - a[i,j] * b[j]
    //   b[i] = sum
    for (int i = 1; i < n; ++i) {
        double sum = b[i];
        for (int j = 0; j < i; ++j) {
            sum -= a[i][j] * b[j];
        }
        b[i] = sum;
    }

    // Sustitucion hacia atras (exactamente como el pseudocodigo):
    // x[n] = b[n] / a[n,n]
    // for i = n-1..1
    //   sum = 0
    //   for j = i+1..n
    //     sum = sum + a[i,j] * x[j]
    //   x[i] = (b[i] - sum) / a[i,i]
    if (std::abs(a[n - 1][n - 1]) < eps) {
        result.error = "Division por cero en el redondeo final de U.";
        return result;
    }

    result.x[n - 1] = b[n - 1] / a[n - 1][n - 1];

    for (int i = n - 2; i >= 0; --i) {
        if (std::abs(a[i][i]) < eps) {
            result.error = "Division por cero en la diagonal de U.";
            return result;
        }

        double sum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            sum += a[i][j] * result.x[j];
        }
        result.x[i] = (b[i] - sum) / a[i][i];
    }

    result.ok = true;
    return result;
}

int main() {
    std::cout << "Substitute(a, n, b, x) - sustitucion adelante/atras\n";
    std::cout << "Ingrese la dimension n: ";

    int n;
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: dimension invalida.\n";
        return 1;
    }

    Matrix a(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);

    std::cout << "Ingrese la matriz compacta a (" << n << "x" << n << ") por filas:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!(std::cin >> a[i][j])) {
                std::cerr << "Error: entrada invalida en a.\n";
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

    const SubstituteResult result = substitute(a, b);
    if (!result.ok) {
        std::cerr << "Error: " << result.error << '\n';
        return 1;
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Vector solucion x:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "x" << (i + 1) << " = " << result.x[i] << '\n';
    }

    return 0;
}
