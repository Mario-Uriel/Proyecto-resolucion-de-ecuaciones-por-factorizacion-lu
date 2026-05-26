#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

// Prototipo-2 educativo:
// - El usuario ingresa el sistema lineal completo.
// - El usuario decide los nombres de variables (x,y,z o a,b,c, etc.).
// - Se muestra paso a paso la factorizacion LU con pivoteo parcial.
// - Se muestran verificaciones numericas al final.

using Matrix = std::vector<std::vector<double>>;

std::string toFraction(double value) {
    const double eps = 1e-9;
    if (std::abs(value) < eps) {
        return "0";
    }

    const bool negative = value < 0.0;
    const double absValue = std::abs(value);

    long long denominator = 1;
    const long long maxDenominator = 1000000;

    while (denominator < maxDenominator &&
           std::abs(std::round(absValue * denominator) - absValue * denominator) > eps) {
        denominator *= 10;
    }

    long long numerator = static_cast<long long>(std::llround(absValue * denominator));
    const long long divisor = std::gcd(numerator, denominator);
    numerator /= divisor;
    denominator /= divisor;

    if (negative) {
        numerator = -numerator;
    }

    if (denominator == 1) {
        return std::to_string(numerator);
    }

    return std::to_string(numerator) + "/" + std::to_string(denominator);
}

std::string valueDecimal(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(6) << value;
    return out.str();
}

std::string valueWithFraction(double value) {
    std::ostringstream out;
    out << toFraction(value) << " = " << valueDecimal(value);
    return out.str();
}

void printMatrixDecimal(const Matrix& m, const std::string& title) {
    std::cout << title << "\n";
    for (const auto& row : m) {
        for (double v : row) {
            std::cout << std::setw(14) << valueDecimal(v) << ' ';
        }
        std::cout << '\n';
    }
}

void printMatrixFraction(const Matrix& m, const std::string& title) {
    std::cout << title << "\n";
    for (const auto& row : m) {
        for (double v : row) {
            std::cout << std::setw(14) << toFraction(v) << ' ';
        }
        std::cout << '\n';
    }
}

void printVectorDecimal(const std::vector<double>& v, const std::string& title) {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] = " << valueDecimal(v[i]) << '\n';
    }
}

void printVectorFraction(const std::vector<double>& v, const std::string& title) {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] = " << toFraction(v[i]) << '\n';
    }
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    const int n = static_cast<int>(a.size());
    Matrix result(n, std::vector<double>(n, 0.0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    const int n = static_cast<int>(a.size());
    Matrix result(n, std::vector<double>(n, 0.0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            result[i][j] = a[i][j] - b[i][j];
        }
    }

    return result;
}

double maxAbs(const Matrix& m) {
    double value = 0.0;
    for (const auto& row : m) {
        for (double cell : row) {
            value = std::max(value, std::abs(cell));
        }
    }
    return value;
}

std::string buildEquationString(const std::vector<double>& row,
                                double independent,
                                const std::vector<std::string>& vars) {
    const double eps = 1e-12;
    std::ostringstream equation;
    bool firstTerm = true;

    for (std::size_t j = 0; j < row.size(); ++j) {
        const double coefficient = row[j];
        if (std::abs(coefficient) < eps) {
            continue;
        }

        const std::string absCoef = toFraction(std::abs(coefficient));
        if (firstTerm) {
            if (coefficient < 0.0) {
                equation << "-";
            }
            equation << absCoef << vars[j];
            firstTerm = false;
        } else {
            equation << (coefficient < 0.0 ? " - " : " + ");
            equation << absCoef << vars[j];
        }
    }

    if (firstTerm) {
        equation << "0";
    }

    equation << " = " << toFraction(independent);
    return equation.str();
}

int main() {
    std::cout << "Prototipo-2: demostracion detallada del metodo LU\n\n";

    int n;
    std::cout << "Ingrese la cantidad de variables/ecuaciones n: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: n invalido.\n";
        return 1;
    }

    std::vector<std::string> vars(static_cast<std::size_t>(n));
    std::cout << "\nIngrese el nombre de cada variable.\n";
    std::cout << "Ejemplo: x y z  (o tambien a b c)\n";
    for (int j = 0; j < n; ++j) {
        std::cout << "Variable " << (j + 1) << ": ";
        if (!(std::cin >> vars[static_cast<std::size_t>(j)])) {
            std::cerr << "Error: nombre de variable invalido.\n";
            return 1;
        }
    }

    Matrix A(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);

    std::cout << "\nAhora ingrese cada ecuacion por coeficientes.\n";
    std::cout << "Para cada ecuacion, escriba los coeficientes de";
    for (int j = 0; j < n; ++j) {
        std::cout << " " << vars[static_cast<std::size_t>(j)];
    }
    std::cout << " y luego el termino independiente.\n\n";

    for (int i = 0; i < n; ++i) {
        std::cout << "Ecuacion " << (i + 1) << ":\n";
        for (int j = 0; j < n; ++j) {
            std::cout << "  Coeficiente de " << vars[static_cast<std::size_t>(j)] << ": ";
            if (!(std::cin >> A[i][j])) {
                std::cerr << "Error: coeficiente invalido.\n";
                return 1;
            }
        }
        std::cout << "  Termino independiente: ";
        if (!(std::cin >> b[i])) {
            std::cerr << "Error: termino independiente invalido.\n";
            return 1;
        }
    }

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "\nPaso 1: Sistema de ecuaciones\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << buildEquationString(A[i], b[i], vars) << '\n';
    }

    std::cout << "\nPaso 2: Como se construye A y b desde las ecuaciones\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  Ecuacion " << (i + 1) << ":\n";
        for (int j = 0; j < n; ++j) {
            std::cout << "    a(" << (i + 1) << "," << (j + 1) << ") = " << valueWithFraction(A[i][j])
                      << " (coeficiente de " << vars[static_cast<std::size_t>(j)] << ")\n";
        }
        std::cout << "    b(" << (i + 1) << ") = " << valueWithFraction(b[i])
                  << " (constante independiente)\n";
    }
    std::cout << "\n  Resumen de entrada (presentacion separada):\n";
    printMatrixFraction(A, "  Matriz A - Fracciones:");
    printMatrixDecimal(A, "  Matriz A - Decimales:");
    printVectorFraction(b, "  Vector b - Fracciones:");
    printVectorDecimal(b, "  Vector b - Decimales:");

    Matrix U = A;
    Matrix L(n, std::vector<double>(n, 0.0));
    std::vector<int> p(n, 0);
    for (int i = 0; i < n; ++i) {
        p[i] = i;
        L[i][i] = 1.0;
    }

    std::cout << "\nPaso 3: Calculo de L y U (eliminacion gaussiana con pivoteo parcial)\n";
    for (int k = 0; k < n - 1; ++k) {
        int pivot = k;
        double best = std::abs(U[k][k]);

        std::cout << "\n  Columna " << (k + 1) << ": seleccion de pivote\n";
        for (int i = k; i < n; ++i) {
            const double candidate = std::abs(U[i][k]);
            std::cout << "    |U(" << (i + 1) << "," << (k + 1) << ")| = " << valueWithFraction(candidate)
                      << '\n';
            if (candidate > best) {
                best = candidate;
                pivot = i;
            }
        }

        if (best < 1e-12) {
            std::cerr << "Error: pivote casi cero; no se puede continuar.\n";
            return 1;
        }

        if (pivot != k) {
            std::cout << "    Intercambio: fila " << (k + 1) << " <-> fila " << (pivot + 1) << '\n';
            std::swap(U[k], U[pivot]);
            std::swap(p[k], p[pivot]);
            for (int j = 0; j < k; ++j) {
                std::swap(L[k][j], L[pivot][j]);
            }
        } else {
            std::cout << "    No hay intercambio de filas\n";
        }

        for (int i = k + 1; i < n; ++i) {
            const double factor = U[i][k] / U[k][k];
            L[i][k] = factor;
            std::cout << "    factor L(" << (i + 1) << "," << (k + 1) << ") = U(" << (i + 1) << ","
                      << (k + 1) << ") / U(" << (k + 1) << "," << (k + 1) << ") = "
                      << valueWithFraction(factor) << '\n';

            for (int j = k; j < n; ++j) {
                const double before = U[i][j];
                const double term = factor * U[k][j];
                U[i][j] = before - term;
                std::cout << "      U(" << (i + 1) << "," << (j + 1) << ") <- "
                          << valueWithFraction(before) << " - (" << valueWithFraction(factor)
                          << " * " << valueWithFraction(U[k][j])
                          << ") = " << valueWithFraction(U[i][j]) << '\n';
            }
        }

        printMatrixFraction(L, "  L parcial - Fracciones:");
        printMatrixDecimal(L, "  L parcial - Decimales:");
        printMatrixFraction(U, "  U parcial - Fracciones:");
        printMatrixDecimal(U, "  U parcial - Decimales:");
    }

    std::cout << "\nPaso 4: Matrices finales L y U\n";
    printMatrixFraction(L, "Matriz L final - Fracciones:");
    printMatrixDecimal(L, "Matriz L final - Decimales:");
    printMatrixFraction(U, "Matriz U final - Fracciones:");
    printMatrixDecimal(U, "Matriz U final - Decimales:");

    std::cout << "\nPaso 5: Reordenar terminos constantes (Pb)\n";
    std::vector<double> pb(n, 0.0);
    for (int i = 0; i < n; ++i) {
        pb[i] = b[p[i]];
        std::cout << "  Pb(" << (i + 1) << ") = b(" << (p[i] + 1) << ") = " << valueWithFraction(pb[i]) << '\n';
    }

    std::cout << "\nPaso 6: Sustitucion hacia adelante (Lv = Pb)\n";
    std::vector<double> y(n, 0.0);
    for (int i = 0; i < n; ++i) {
        double sum = pb[i];
        std::cout << "  v(" << (i + 1) << "): iniciar con Pb(" << (i + 1) << ") = " << valueWithFraction(sum)
                  << '\n';
        for (int j = 0; j < i; ++j) {
            const double term = L[i][j] * y[j];
            sum -= term;
            std::cout << "    restar L(" << (i + 1) << "," << (j + 1) << ")*v(" << (j + 1) << ")"
                      << " = " << valueWithFraction(L[i][j]) << "*" << valueWithFraction(y[j])
                      << " = " << valueWithFraction(term)
                      << " -> " << valueWithFraction(sum) << '\n';
        }
        y[i] = sum;
        std::cout << "    v(" << (i + 1) << ") = " << valueWithFraction(y[i]) << '\n';
    }

    std::cout << "\nPaso 7: Sustitucion hacia atras (Ux = v)\n";
    std::vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        if (std::abs(U[i][i]) < 1e-12) {
            std::cerr << "Error: pivote cero en U(" << (i + 1) << "," << (i + 1) << ").\n";
            return 1;
        }

        double sum = y[i];
        std::cout << "  " << vars[static_cast<std::size_t>(i)]
                  << ": iniciar con v(" << (i + 1) << ") = " << valueWithFraction(sum) << '\n';
        for (int j = i + 1; j < n; ++j) {
            const double term = U[i][j] * x[j];
            sum -= term;
            std::cout << "    restar U(" << (i + 1) << "," << (j + 1) << ")*"
                      << vars[static_cast<std::size_t>(j)]
                      << " = " << valueWithFraction(U[i][j]) << "*" << valueWithFraction(x[j])
                      << " = " << valueWithFraction(term)
                      << " -> " << valueWithFraction(sum) << '\n';
        }
        x[i] = sum / U[i][i];
        std::cout << "    " << vars[static_cast<std::size_t>(i)] << " = "
                  << valueWithFraction(sum) << " / " << valueWithFraction(U[i][i])
                  << " = " << valueWithFraction(x[i]) << '\n';
    }

    std::cout << "\nPaso 8: Resultado final\n";
    std::cout << "Vector solucion (fraccion = decimal):\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << vars[static_cast<std::size_t>(i)] << " = " << valueWithFraction(x[i]) << '\n';
    }
    printVectorFraction(x, "Vector solucion - Fracciones:");
    printVectorDecimal(x, "Vector solucion - Decimales:");

    std::cout << "\nPaso 9: Verificacion de factorizacion (P*A vs L*U)\n";
    Matrix pA(n, std::vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        pA[i] = A[p[i]];
    }
    const Matrix lU = multiply(L, U);
    const Matrix diffPA_LU = subtract(pA, lU);

    printMatrixFraction(pA, "Matriz P*A - Fracciones:");
    printMatrixDecimal(pA, "Matriz P*A - Decimales:");
    printMatrixFraction(lU, "Matriz L*U - Fracciones:");
    printMatrixDecimal(lU, "Matriz L*U - Decimales:");
    printMatrixFraction(diffPA_LU, "Diferencia (P*A - L*U) - Fracciones:");
    printMatrixDecimal(diffPA_LU, "Diferencia (P*A - L*U) - Decimales:");
    std::cout << "Error maximo |P*A - L*U| = " << valueWithFraction(maxAbs(diffPA_LU)) << '\n';

    std::cout << "\nPaso 10: Verificacion de constantes (Ax vs b)\n";
    double maxResidual = 0.0;
    for (int i = 0; i < n; ++i) {
        double lhs = 0.0;
        for (int j = 0; j < n; ++j) {
            lhs += A[i][j] * x[j];
        }
        const double residual = lhs - b[i];
        maxResidual = std::max(maxResidual, std::abs(residual));
        std::cout << "  Ecuacion " << (i + 1) << ": Ax = " << valueWithFraction(lhs)
                  << " ; b(" << (i + 1) << ") = " << valueWithFraction(b[i])
                  << " ; residual = " << valueWithFraction(residual) << '\n';
    }
    std::cout << "Error maximo |Ax - b| = " << valueWithFraction(maxResidual) << '\n';

    return 0;
}
