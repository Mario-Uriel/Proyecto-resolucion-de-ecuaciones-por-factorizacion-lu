#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

// Prototipo-2 educativo:
// - El usuario ingresa el sistema lineal completo.
// - El usuario decide los nombres de variables (x,y,z o a,b,c, etc.).
// - Se muestra paso a paso la factorizacion LU con redondeo parcial.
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

std::string repeatChar(char ch, int count) {
    if (count <= 0) {
        return "";
    }
    return std::string(static_cast<std::size_t>(count), ch);
}

void printTitle(const std::string& title) {
    const int width = 88;
    std::cout << '\n' << repeatChar('=', width) << '\n';
    std::cout << " " << title << '\n';
    std::cout << repeatChar('=', width) << "\n\n";
}

void printSection(const std::string& title) {
    const int width = 88;
    std::cout << '\n' << repeatChar('-', width) << '\n';
    std::cout << " " << title << '\n';
    std::cout << repeatChar('-', width) << '\n';
}

int readPositiveInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if ((std::cin >> value) && value > 0) {
            return value;
        }

        std::cout << "Entrada invalida. Debe ser un entero positivo. Intente de nuevo.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            continue;
        }

        const std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            return line;
        }

        std::cout << "Entrada vacia. Escriba una ecuacion completa.\n";
    }
}

std::string removeSpaces(const std::string& input) {
    std::string compact;
    compact.reserve(input.size());
    for (char ch : input) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            compact.push_back(ch);
        }
    }
    return compact;
}

bool isVariableStart(char ch) {
    return std::isalpha(static_cast<unsigned char>(ch)) || ch == '_';
}

bool isVariableChar(char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) || ch == '_';
}

bool parseLinearExpression(const std::string& expression,
                           std::map<std::string, double>& coefficients,
                           double& constant,
                           std::vector<std::string>& localOrder,
                           std::string& error) {
    std::size_t i = 0;
    const std::size_t n = expression.size();

    while (i < n) {
        int sign = 1;
        if (expression[i] == '+' || expression[i] == '-') {
            sign = (expression[i] == '-') ? -1 : 1;
            ++i;
            if (i >= n) {
                error = "La expresion termina con un signo sin termino.";
                return false;
            }
        }

        const std::size_t numberStart = i;
        bool seenDot = false;
        while (i < n) {
            const char ch = expression[i];
            if (std::isdigit(static_cast<unsigned char>(ch))) {
                ++i;
                continue;
            }
            if (ch == '.') {
                if (seenDot) {
                    error = "Numero invalido: demasiados puntos decimales.";
                    return false;
                }
                seenDot = true;
                ++i;
                continue;
            }
            break;
        }

        const bool hasNumber = i > numberStart;
        double numericValue = 1.0;
        if (hasNumber) {
            const std::string numberToken = expression.substr(numberStart, i - numberStart);
            if (numberToken == ".") {
                error = "Numero invalido: falta digito junto al punto decimal.";
                return false;
            }
            try {
                numericValue = std::stod(numberToken);
            } catch (...) {
                error = "No se pudo interpretar un numero en la ecuacion.";
                return false;
            }
        }

        bool hasVariable = false;
        std::string variableName;
        if (i < n && isVariableStart(expression[i])) {
            const std::size_t variableStart = i;
            ++i;
            while (i < n && isVariableChar(expression[i])) {
                ++i;
            }
            variableName = expression.substr(variableStart, i - variableStart);
            hasVariable = true;
        }

        if (!hasNumber && !hasVariable) {
            error = "Termino invalido cerca de: '" + expression.substr(i) + "'.";
            return false;
        }

        const double signedValue = static_cast<double>(sign) * numericValue;
        if (hasVariable) {
            coefficients[variableName] += signedValue;
            if (std::find(localOrder.begin(), localOrder.end(), variableName) == localOrder.end()) {
                localOrder.push_back(variableName);
            }
        } else {
            constant += signedValue;
        }

        if (i < n && expression[i] != '+' && expression[i] != '-') {
            error = "Falta '+' o '-' entre terminos cerca de: '" + expression.substr(i) + "'.";
            return false;
        }
    }

    return true;
}

bool parseEquation(const std::string& line,
                   std::map<std::string, double>& coefficients,
                   double& independent,
                   std::vector<std::string>& variableOrder,
                   std::string& error) {
    coefficients.clear();
    independent = 0.0;
    variableOrder.clear();

    const std::string compact = removeSpaces(line);
    if (compact.empty()) {
        error = "La ecuacion esta vacia.";
        return false;
    }

    const std::size_t eqPos = compact.find('=');
    if (eqPos == std::string::npos || compact.find('=', eqPos + 1) != std::string::npos) {
        error = "Debe existir exactamente un '=' en la ecuacion.";
        return false;
    }

    const std::string lhs = compact.substr(0, eqPos);
    const std::string rhs = compact.substr(eqPos + 1);
    if (lhs.empty() || rhs.empty()) {
        error = "La ecuacion debe tener expresion a ambos lados de '='.";
        return false;
    }

    std::map<std::string, double> leftCoefficients;
    std::map<std::string, double> rightCoefficients;
    double leftConstant = 0.0;
    double rightConstant = 0.0;
    std::vector<std::string> leftOrder;
    std::vector<std::string> rightOrder;

    if (!parseLinearExpression(lhs, leftCoefficients, leftConstant, leftOrder, error)) {
        return false;
    }
    if (!parseLinearExpression(rhs, rightCoefficients, rightConstant, rightOrder, error)) {
        return false;
    }

    std::vector<std::string> combinedOrder = leftOrder;
    for (const std::string& var : rightOrder) {
        if (std::find(combinedOrder.begin(), combinedOrder.end(), var) == combinedOrder.end()) {
            combinedOrder.push_back(var);
        }
    }

    const double eps = 1e-12;
    for (const std::string& var : combinedOrder) {
        const double left = leftCoefficients.count(var) ? leftCoefficients[var] : 0.0;
        const double right = rightCoefficients.count(var) ? rightCoefficients[var] : 0.0;
        const double finalCoefficient = left - right;
        if (std::abs(finalCoefficient) > eps) {
            coefficients[var] = finalCoefficient;
            variableOrder.push_back(var);
        }
    }

    independent = rightConstant - leftConstant;
    return true;
}

int main() {
    printTitle("PROTOTIPO-2: DEMOSTRACION DETALLADA DEL METODO LU");
    std::cout << "Este modo guiado permite ingresar el sistema paso a paso y revisar\n";
    std::cout << "cada ecuacion antes de continuar con la factorizacion.\n";

    printSection("Configuracion inicial");
    const int n = readPositiveInt("Cantidad de variables/ecuaciones (n): ");
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Matrix A(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);
    std::vector<std::string> vars;
    std::vector<std::map<std::string, double>> equationCoefficients(static_cast<std::size_t>(n));
    std::vector<double> equationIndependent(static_cast<std::size_t>(n), 0.0);

    printSection("Ingreso de ecuaciones (una por una)");
    std::cout << "Escriba cada ecuacion completa y presione Enter.\n";
    std::cout << "Ejemplos validos: 2x+5y+7z=0, 3x+2y-5z=30, x-y+z=4\n";
    std::cout << "No use '*'. Escriba 2x en lugar de 2*x.\n";

    while (true) {
        vars.clear();
        bool exceededVariables = false;

        for (int i = 0; i < n; ++i) {
            printSection("Ecuacion " + std::to_string(i + 1) + " de " + std::to_string(n));
            while (true) {
                std::map<std::string, double> parsedCoefficients;
                double parsedIndependent = 0.0;
                std::vector<std::string> equationVars;
                std::string parseError;

                const std::string prompt = "Ingrese la ecuacion " + std::to_string(i + 1) + ": ";
                const std::string line = readNonEmptyLine(prompt);

                if (!parseEquation(line, parsedCoefficients, parsedIndependent, equationVars, parseError)) {
                    std::cout << "Entrada invalida: " << parseError << '\n';
                    std::cout << "Intente de nuevo con formato como 2x+5y+7z=0.\n\n";
                    continue;
                }

                equationCoefficients[static_cast<std::size_t>(i)] = parsedCoefficients;
                equationIndependent[static_cast<std::size_t>(i)] = parsedIndependent;

                for (const std::string& var : equationVars) {
                    if (std::find(vars.begin(), vars.end(), var) == vars.end()) {
                        vars.push_back(var);
                    }
                }

                if (static_cast<int>(vars.size()) > n) {
                    std::cout << "Se detectaron mas de " << n << " variables distintas.\n";
                    std::cout << "Se reiniciara la captura para mantener un sistema cuadrado de "
                              << n << "x" << n << ".\n";
                    exceededVariables = true;
                } else {
                    std::vector<double> previewRow(vars.size(), 0.0);
                    for (std::size_t j = 0; j < vars.size(); ++j) {
                        const auto it = parsedCoefficients.find(vars[j]);
                        if (it != parsedCoefficients.end()) {
                            previewRow[j] = it->second;
                        }
                    }
                    std::cout << "Ecuacion registrada: "
                              << buildEquationString(previewRow, parsedIndependent, vars) << "\n";
                }
                break;
            }

            if (exceededVariables) {
                break;
            }
        }

        if (exceededVariables) {
            std::cout << "\nReingrese las ecuaciones desde la ecuacion 1.\n";
            continue;
        }

        if (static_cast<int>(vars.size()) != n) {
            std::cout << "\nSe detectaron " << vars.size() << " variables distintas y n = " << n << ".\n";
            std::cout << "Para LU se requiere un sistema cuadrado.\n";
            std::cout << "Reingrese las ecuaciones usando exactamente " << n << " variables.\n";
            continue;
        }

        break;
    }

    for (int i = 0; i < n; ++i) {
        b[i] = equationIndependent[static_cast<std::size_t>(i)];
        for (int j = 0; j < n; ++j) {
            const auto it = equationCoefficients[static_cast<std::size_t>(i)].find(vars[static_cast<std::size_t>(j)]);
            A[i][j] = (it != equationCoefficients[static_cast<std::size_t>(i)].end()) ? it->second : 0.0;
        }
    }

    std::cout << std::fixed << std::setprecision(6);

    printSection("Paso 1: Sistema de ecuaciones");
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << buildEquationString(A[i], b[i], vars) << '\n';
    }

    printSection("Paso 2: Como se construye A y b desde las ecuaciones");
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

    printSection("Paso 3: Calculo de L y U (eliminacion gaussiana con redondeo parcial)");
    for (int k = 0; k < n - 1; ++k) {
        int pivot = k;
        double best = std::abs(U[k][k]);

        std::cout << "\n  Columna " << (k + 1) << ": seleccion de redondeo\n";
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
            std::cerr << "Error: redondeo casi cero; no se puede continuar.\n";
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

    printSection("Paso 4: Matrices finales L y U");
    printMatrixFraction(L, "Matriz L final - Fracciones:");
    printMatrixDecimal(L, "Matriz L final - Decimales:");
    printMatrixFraction(U, "Matriz U final - Fracciones:");
    printMatrixDecimal(U, "Matriz U final - Decimales:");

    printSection("Paso 5: Reordenar terminos constantes (Pb)");
    std::vector<double> pb(n, 0.0);
    for (int i = 0; i < n; ++i) {
        pb[i] = b[p[i]];
        std::cout << "  Pb(" << (i + 1) << ") = b(" << (p[i] + 1) << ") = " << valueWithFraction(pb[i]) << '\n';
    }

    printSection("Paso 6: Sustitucion hacia adelante (Lv = Pb)");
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

    printSection("Paso 7: Sustitucion hacia atras (Ux = v)");
    std::vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        if (std::abs(U[i][i]) < 1e-12) {
            std::cerr << "Error: redondeo cero en U(" << (i + 1) << "," << (i + 1) << ").\n";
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

    printSection("Paso 8: Resultado final");
    std::cout << "Vector solucion (fraccion = decimal):\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << vars[static_cast<std::size_t>(i)] << " = " << valueWithFraction(x[i]) << '\n';
    }
    printVectorFraction(x, "Vector solucion - Fracciones:");
    printVectorDecimal(x, "Vector solucion - Decimales:");

    printSection("Paso 9: Verificacion de factorizacion (P*A vs L*U)");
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

    printSection("Paso 10: Verificacion de constantes (Ax vs b)");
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

    printTitle("FIN DE LA DEMOSTRACION");

    return 0;
}
