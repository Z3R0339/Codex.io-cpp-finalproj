#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct HistoryEntry {
    double a;
    double b;
    char op;
    double result;
};

void add(double& result, double a, double b) {
    result = a + b;
}

void subtract(double& result, double a, double b) {
    result = a - b;
}

void multiply(double& result, double a, double b) {
    result = a * b;
}

void divide(double& result, double a, double b) {
    if (b != 0) {
        result = a / b;
    } else {
        cout << "Error: Division by zero!\n";
        result = 0;
    }
}

void addToHistory(vector<HistoryEntry>& history, double a, double b, char op, double result) {
    HistoryEntry entry = {a, b, op, result};
    history.push_back(entry);
}

void displayHistory(const vector<HistoryEntry>& history) {
    if (history.empty()) {
        cout << "\nNo history yet.\n";
        return;
    }

    cout << "\n=== Calculation History ===\n";
    for (int i = 0; i < history.size(); i++) {
        const HistoryEntry& e = history[i];
        cout << i + 1 << ". " << e.a << " " << e.op << " " << e.b << " = " << e.result << "\n";
    }
    cout << "===========================\n";
}

void clearHistory(vector<HistoryEntry>& history) {
    history.clear();
    cout << "History cleared.\n";
}

void displayMenu() {
    cout << "\n=== Calculator ===\n";
    cout << "1. Add\n";
    cout << "2. Subtract\n";
    cout << "3. Multiply\n";
    cout << "4. Divide\n";
    cout << "5. View History\n";
    cout << "6. Clear History\n";
    cout << "7. Quit\n";
    cout << "==================\n";
    cout << "Choose an option: ";
}

int main() {
    int choice = 0;
    double a = 0, b = 0, result = 0;
    vector<HistoryEntry> history;

    while (choice != 7) {
        displayMenu();
        cin >> choice;

        if (choice == 7) {
            cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: case 2: case 3: case 4: {
                cout << "Enter first number: ";
                cin >> a;
                cout << "Enter second number: ";
                cin >> b;

                char op;
                switch (choice) {
                    case 1: add(result, a, b);      op = '+'; break;
                    case 2: subtract(result, a, b); op = '-'; break;
                    case 3: multiply(result, a, b); op = '*'; break;
                    case 4: divide(result, a, b);   op = '/'; break;
                }

                // Only log if divide didn't error
                if (choice != 4 || b != 0) {
                    addToHistory(history, a, b, op, result);
                }

                cout << "Result: " << result << "\n";
                break;
            }
            case 5: displayHistory(history); break;
            case 6: clearHistory(history);   break;
            default: cout << "Invalid option. Try again.\n"; break;
        }
    }

    return 0;
}