#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

class CircuitCalculator {
public:
    // Ohm's law: V = I * R
    static double voltage(double current, double resistance) {
        validateNonNegative(current, "Current");
        validateNonNegative(resistance, "Resistance");
        return current * resistance;
    }

    static double current(double voltageValue, double resistance) {
        validateNonNegative(voltageValue, "Voltage");
        validatePositive(resistance, "Resistance");
        return voltageValue / resistance;
    }

    static double resistance(double voltageValue, double currentValue) {
        validateNonNegative(voltageValue, "Voltage");
        validatePositive(currentValue, "Current");
        return voltageValue / currentValue;
    }

    static double powerFromVI(double voltageValue, double currentValue) {
        validateNonNegative(voltageValue, "Voltage");
        validateNonNegative(currentValue, "Current");
        return voltageValue * currentValue;
    }

    static double seriesResistance(const vector<double>& resistors) {
        if (resistors.empty()) throw invalid_argument("Enter at least one resistor.");
        double total = 0;
        for (double r : resistors) {
            validatePositive(r, "Resistance");
            total += r;
        }
        return total;
    }

    static double parallelResistance(const vector<double>& resistors) {
        if (resistors.empty()) throw invalid_argument("Enter at least one resistor.");
        double reciprocalTotal = 0;
        for (double r : resistors) {
            validatePositive(r, "Resistance");
            reciprocalTotal += 1.0 / r;
        }
        return 1.0 / reciprocalTotal;
    }

    // KVL for one loop: algebraic sum of voltage rises and drops is zero.
    static double kvlResidual(const vector<double>& signedVoltages) {
        double sum = 0;
        for (double value : signedVoltages) {
            if (!isfinite(value)) throw invalid_argument("Voltage values must be finite.");
            sum += value;
        }
        return sum;
    }

private:
    static void validateNonNegative(double value, const string& name) {
        if (!isfinite(value) || value < 0)
            throw invalid_argument(name + " must be a non-negative number.");
    }

    static void validatePositive(double value, const string& name) {
        if (!isfinite(value) || value <= 0)
            throw invalid_argument(name + " must be greater than zero.");
    }
};

double readNumber(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value)) return value;

        cout << "Invalid input. Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<double> readValues(const string& label) {
    int count;
    do {
        cout << "How many " << label << "? ";
        if (cin >> count && count > 0) break;
        cout << "Enter a positive whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } while (true);

    vector<double> values;
    values.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        values.push_back(readNumber(label + " " + to_string(i + 1) + ": "));
    }
    return values;
}

void showMenu() {
    cout << "\n======= ELECTRICAL CIRCUIT CALCULATOR =======\n"
         << "1. Calculate voltage (V = I x R)\n"
         << "2. Calculate current (I = V / R)\n"
         << "3. Calculate resistance (R = V / I)\n"
         << "4. Calculate power (P = V x I)\n"
         << "5. Equivalent resistance - series\n"
         << "6. Equivalent resistance - parallel\n"
         << "7. Check Kirchhoff's Voltage Law (KVL)\n"
         << "0. Exit\n"
         << "Choose an option: ";
}

int main() {
    cout << fixed << setprecision(3);
    int choice = -1;

    do {
        showMenu();
        if (!(cin >> choice)) {
            cout << "Please enter a menu number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    double i = readNumber("Current (A): ");
                    double r = readNumber("Resistance (ohms): ");
                    cout << "Voltage = " << CircuitCalculator::voltage(i, r) << " V\n";
                    break;
                }
                case 2: {
                    double v = readNumber("Voltage (V): ");
                    double r = readNumber("Resistance (ohms): ");
                    cout << "Current = " << CircuitCalculator::current(v, r) << " A\n";
                    break;
                }
                case 3: {
                    double v = readNumber("Voltage (V): ");
                    double i = readNumber("Current (A): ");
                    cout << "Resistance = " << CircuitCalculator::resistance(v, i) << " ohms\n";
                    break;
                }
                case 4: {
                    double v = readNumber("Voltage (V): ");
                    double i = readNumber("Current (A): ");
                    cout << "Power = " << CircuitCalculator::powerFromVI(v, i) << " W\n";
                    break;
                }
                case 5: {
                    auto resistors = readValues("resistors");
                    cout << "Series equivalent resistance = "
                         << CircuitCalculator::seriesResistance(resistors) << " ohms\n";
                    break;
                }
                case 6: {
                    auto resistors = readValues("resistors");
                    cout << "Parallel equivalent resistance = "
                         << CircuitCalculator::parallelResistance(resistors) << " ohms\n";
                    break;
                }
                case 7: {
                    cout << "Enter signed voltages around one loop.\n"
                         << "Use positive values for rises and negative values for drops.\n";
                    auto voltages = readValues("voltage values");
                    double residual = CircuitCalculator::kvlResidual(voltages);
                    cout << "Algebraic sum = " << residual << " V\n";
                    if (abs(residual) < 0.001)
                        cout << "KVL check: satisfied (within 0.001 V tolerance).\n";
                    else
                        cout << "KVL check: not balanced; review the entered rises and drops.\n";
                    break;
                }
                case 0:
                    cout << "Thank you for using the calculator.\n";
                    break;
                default:
                    cout << "Invalid option. Choose from 0 to 7.\n";
            }
        } catch (const exception& ex) {
            cout << "Error: " << ex.what() << '\n';
        }
    } while (choice != 0);

    return 0;
}
