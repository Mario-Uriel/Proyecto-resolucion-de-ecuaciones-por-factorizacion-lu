#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

std::string valueDecimal(double value, int precision = 6) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(precision) << value;
    return out.str();
}

std::string repeatChar(char ch, int count) {
    if (count <= 0) {
        return "";
    }
    return std::string(static_cast<std::size_t>(count), ch);
}

void printTitle(const std::string& title) {
    const int width = 92;
    std::cout << '\n' << repeatChar('=', width) << '\n';
    std::cout << " " << title << '\n';
    std::cout << repeatChar('=', width) << "\n\n";
}

void printSection(const std::string& title) {
    const int width = 92;
    std::cout << '\n' << repeatChar('-', width) << '\n';
    std::cout << " " << title << '\n';
    std::cout << repeatChar('-', width) << '\n';
}

void printMatrixPretty(const Matrix& m, const std::string& title, int precision = 6) {
    std::cout << title << "\n";
    for (const auto& row : m) {
        std::cout << "  |";
        for (double cell : row) {
            std::cout << " " << std::setw(12) << valueDecimal(cell, precision);
        }
        std::cout << " |\n";
    }
}

void printVectorPretty(const std::vector<double>& v, const std::string& title, int precision = 6) {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] = " << valueDecimal(v[i], precision) << '\n';
    }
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

        const std::string absCoef = valueDecimal(std::abs(coefficient), 3);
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

    equation << " = " << valueDecimal(independent, 3);
    return equation.str();
}

int readPositiveInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if ((std::cin >> value) && value > 0) {
            return value;
        }

        std::cout << "Entrada invalida. Debe ser un entero positivo.\n";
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

bool readYesNo(const std::string& prompt) {
    while (true) {
        const std::string answer = readNonEmptyLine(prompt);
        const char first = static_cast<char>(std::tolower(static_cast<unsigned char>(answer[0])));
        if (first == 's' || first == 'y') {
            return true;
        }
        if (first == 'n') {
            return false;
        }
        std::cout << "Respuesta invalida. Escriba s para si o n para no.\n";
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
    double maxValue = 0.0;
    for (const auto& row : m) {
        for (double cell : row) {
            maxValue = std::max(maxValue, std::abs(cell));
        }
    }
    return maxValue;
}

bool executeOneOperation(int operationNumber) {
    printTitle("PROTOTIPO-4: METODO LU (INTERFAZ SIMPLE Y REPETICION DE OPERACIONES)");
    std::cout << "Operacion numero: " << operationNumber << '\n';
    std::cout << "Flujo: ingrese n, luego Ecuacion 1, Ecuacion 2, ... hasta Ecuacion n.\n";

    printSection("Configuracion inicial");
    const int n = readPositiveInt("Cantidad de variables/ecuaciones (n): ");
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Matrix A(n, std::vector<double>(n, 0.0));
    std::vector<double> b(n, 0.0);
    std::vector<std::string> vars;
    std::vector<std::map<std::string, double>> equationCoefficients(static_cast<std::size_t>(n));
    std::vector<double> equationIndependent(static_cast<std::size_t>(n), 0.0);

    printSection("Ingreso de ecuaciones (una por una)");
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

                const std::string line = readNonEmptyLine("Ingrese la ecuacion " + std::to_string(i + 1) + ": ");

                if (!parseEquation(line, parsedCoefficients, parsedIndependent, equationVars, parseError)) {
                    std::cout << "Entrada invalida: " << parseError << '\n';
                    std::cout << "Pruebe de nuevo (ejemplo: 2x+5y+7z=0).\n\n";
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
                    std::cout << "Se reiniciara la captura para conservar un sistema " << n << "x" << n << ".\n";
                    exceededVariables = true;
                } else {
                    std::vector<double> previewRow(vars.size(), 0.0);
                    for (std::size_t j = 0; j < vars.size(); ++j) {
                        const auto it = parsedCoefficients.find(vars[j]);
                        if (it != parsedCoefficients.end()) {
                            previewRow[j] = it->second;
                        }
                    }
                    std::cout << "Registrada: " << buildEquationString(previewRow, parsedIndependent, vars) << '\n';
                }
                break;
            }

            if (exceededVariables) {
                break;
            }
        }

        if (exceededVariables) {
            std::cout << "\nReingrese desde la ecuacion 1.\n";
            continue;
        }

        if (static_cast<int>(vars.size()) != n) {
            std::cout << "\nSe detectaron " << vars.size() << " variables distintas y n = " << n << ".\n";
            std::cout << "Para LU se requiere un sistema cuadrado. Reingrese las ecuaciones.\n";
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

    printSection("Paso 1: Sistema de ecuaciones");
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << buildEquationString(A[i], b[i], vars) << '\n';
    }

    printSection("Paso 2: Matriz A y vector b");
    printMatrixPretty(A, "Matriz A:");
    printVectorPretty(b, "Vector b:");

    Matrix U = A;
    Matrix L(n, std::vector<double>(n, 0.0));
    std::vector<int> p(n, 0);
    for (int i = 0; i < n; ++i) {
        L[i][i] = 1.0;
        p[i] = i;
    }

    printSection("Paso 3: Factorizacion LU con redondeo parcial");
    for (int k = 0; k < n - 1; ++k) {
        int pivot = k;
        double best = std::abs(U[k][k]);

        std::cout << "\nColumna " << (k + 1) << ":\n";
        for (int i = k; i < n; ++i) {
            const double candidate = std::abs(U[i][k]);
            std::cout << "  |U(" << (i + 1) << "," << (k + 1) << ")| = " << valueDecimal(candidate) << '\n';
            if (candidate > best) {
                best = candidate;
                pivot = i;
            }
        }

        if (best < 1e-12) {
            std::cerr << "Error: redondeo casi cero.\n";
            return false;
        }

        if (pivot != k) {
            std::cout << "  Intercambio de filas: " << (k + 1) << " <-> " << (pivot + 1) << '\n';
            std::swap(U[k], U[pivot]);
            std::swap(p[k], p[pivot]);
            for (int j = 0; j < k; ++j) {
                std::swap(L[k][j], L[pivot][j]);
            }
        } else {
            std::cout << "  Sin intercambio de filas\n";
        }

        for (int i = k + 1; i < n; ++i) {
            const double factor = U[i][k] / U[k][k];
            L[i][k] = factor;
            std::cout << "  L(" << (i + 1) << "," << (k + 1) << ") = " << valueDecimal(factor) << '\n';
            for (int j = k; j < n; ++j) {
                U[i][j] -= factor * U[k][j];
            }
        }

        printMatrixPretty(L, "  L parcial:", 4);
        printMatrixPretty(U, "  U parcial:", 4);
    }

    printSection("Paso 4: Matrices finales L y U");
    printMatrixPretty(L, "Matriz L:", 6);
    printMatrixPretty(U, "Matriz U:", 6);

    printSection("Paso 5: Reordenar constantes (Pb)");
    std::vector<double> pb(n, 0.0);
    for (int i = 0; i < n; ++i) {
        pb[i] = b[p[i]];
        std::cout << "  Pb(" << (i + 1) << ") = b(" << (p[i] + 1) << ") = " << valueDecimal(pb[i]) << '\n';
    }

    printSection("Paso 6: Sustitucion hacia adelante (Lv = Pb)");
    std::vector<double> y(n, 0.0);
    for (int i = 0; i < n; ++i) {
        double accum = 0.0;
        for (int j = 0; j < i; ++j) {
            accum += L[i][j] * y[j];
        }
        y[i] = pb[i] - accum;
        std::cout << "  v(" << (i + 1) << ") = Pb(" << (i + 1) << ") - suma = " << valueDecimal(y[i]) << '\n';
    }
    printVectorPretty(y, "Vector intermedio v:");

    printSection("Paso 7: Sustitucion hacia atras (Ux = v)");
    std::vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        if (std::abs(U[i][i]) < 1e-12) {
            std::cerr << "Error: redondeo cero en U(" << (i + 1) << "," << (i + 1) << ").\n";
            return false;
        }

        double accum = 0.0;
        for (int j = i + 1; j < n; ++j) {
            accum += U[i][j] * x[j];
        }
        x[i] = (y[i] - accum) / U[i][i];
        std::cout << "  " << vars[static_cast<std::size_t>(i)] << " = " << valueDecimal(x[i]) << '\n';
    }

    printSection("Paso 8: Resultado final");
    for (int i = 0; i < n; ++i) {
        std::cout << "  " << vars[static_cast<std::size_t>(i)] << " = " << valueDecimal(x[i]) << '\n';
    }
    printVectorPretty(x, "Vector solucion x:");

    printSection("Paso 9: Verificacion P*A vs L*U");
    Matrix pA(n, std::vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        pA[i] = A[p[i]];
    }
    const Matrix lU = multiply(L, U);
    const Matrix diffPA_LU = subtract(pA, lU);

    printMatrixPretty(pA, "Matriz P*A:", 6);
    printMatrixPretty(lU, "Matriz L*U:", 6);
    printMatrixPretty(diffPA_LU, "Diferencia (P*A - L*U):", 6);
    std::cout << "Error maximo |P*A - L*U| = " << valueDecimal(maxAbs(diffPA_LU)) << '\n';

    printSection("Paso 10: Verificacion Ax vs b");
    double maxResidual = 0.0;
    for (int i = 0; i < n; ++i) {
        double lhs = 0.0;
        for (int j = 0; j < n; ++j) {
            lhs += A[i][j] * x[j];
        }
        const double residual = lhs - b[i];
        maxResidual = std::max(maxResidual, std::abs(residual));
        std::cout << "  Ecuacion " << (i + 1)
                  << ": Ax = " << valueDecimal(lhs)
                  << " ; b = " << valueDecimal(b[i])
                  << " ; residual = " << valueDecimal(residual) << '\n';
    }
    std::cout << "Error maximo |Ax - b| = " << valueDecimal(maxResidual) << '\n';

    return true;
}

int main() {
    int operationNumber = 1;
    while (true) {
        const bool solved = executeOneOperation(operationNumber);
        if (solved) {
            std::cout << "\nOperacion completada correctamente.\n";
        } else {
            std::cout << "\nLa operacion no pudo completarse por un problema numerico.\n";
        }

        const bool repeat = readYesNo("Desea realizar otra operacion? (s/n): ");
        if (!repeat) {
            break;
        }

        ++operationNumber;
        printSection("Iniciando una nueva operacion");
    }

    printTitle("FIN DE PROTOTIPO-4");
    return 0;
}
