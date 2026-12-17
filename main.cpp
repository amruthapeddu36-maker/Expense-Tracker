
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <map>
#include <cctype>

using namespace std;

// Structure to store expense information
struct Expense {
    string name;
    string category;
    double amount;
};

// Collection to store all expenses
vector<Expense> expenses;

// Function to display the menu
void displayMenu() {
    cout << "\n====================================\n";
    cout << "       EXPENSE TRACKER SYSTEM\n";
    cout << "====================================\n";
    cout << "1. Add Expense\n";
    cout << "2. View All Expenses\n";
    cout << "3. Category-wise Total\n";
    cout << "4. View Overall Total\n";
    cout << "5. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

// Function to safely read an integer
int getIntegerInput() {
    int choice;

    while (!(cin >> choice)) {
        cout << "Invalid input! Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// Function to safely read an expense amount
double getAmount() {
    double amount;

    while (true) {
        cout << "Enter expense amount: ";

        if (cin >> amount && amount > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return amount;
        }

        cout << "Invalid amount! Enter a positive number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Function to add an expense
void addExpense() {
    Expense newExpense;

    cout << "\n--- ADD NEW EXPENSE ---\n";

    // Get expense name
    while (true) {
        cout << "Enter expense name: ";
        getline(cin, newExpense.name);

        if (!newExpense.name.empty()) {
            break;
        }

        cout << "Expense name cannot be empty!\n";
    }

    // Get category
    while (true) {
        cout << "Enter category (Food/Travel/Shopping/Bills/Other): ";
        getline(cin, newExpense.category);

        if (!newExpense.category.empty()) {
            break;
        }

        cout << "Category cannot be empty!\n";
    }

    // Get amount
    newExpense.amount = getAmount();

    // Save expense
    expenses.push_back(newExpense);

    cout << "\nExpense added successfully!\n";
}

// Function to display all expenses
void viewExpenses() {
    cout << "\n--- ALL EXPENSES ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << left
         << setw(5) << "No."
         << setw(22) << "Expense"
         << setw(18) << "Category"
         << setw(12) << "Amount" << "\n";

    cout << "-------------------------------------------------------\n";

    for (size_t i = 0; i < expenses.size(); i++) {
        cout << left
             << setw(5) << i + 1
             << setw(22) << expenses[i].name
             << setw(18) << expenses[i].category
             << fixed << setprecision(2)
             << expenses[i].amount << "\n";
    }
}

// Function to calculate category-wise totals
void categoryTotal() {
    cout << "\n--- CATEGORY-WISE TOTAL ---\n";

    if (expenses.empty()) {
        cout << "No expenses recorded yet.\n";
        return;
    }

    map<string, double> categoryTotals;

    for (const Expense& expense : expenses) {
        categoryTotals[expense.category] += expense.amount;
    }

    for (const auto& category : categoryTotals) {
        cout << left << setw(20) << category.first
             << "Rs. " << fixed << setprecision(2)
             << category.second << "\n";
    }
}

// Function to calculate overall total
void overallTotal() {
    cout << "\n--- OVERALL EXPENSE TOTAL ---\n";

    double total = 0;

    for (const Expense& expense : expenses) {
        total += expense.amount;
    }

    cout << "Total number of expenses: " << expenses.size() << "\n";

    cout << "Total amount spent: Rs. "
         << fixed << setprecision(2) << total << "\n";
}

// Main function
int main() {
    int choice;

    cout << "Welcome to the Expense Tracker!\n";

    do {
        displayMenu();
        choice = getIntegerInput();

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                categoryTotal();
                break;

            case 4:
                overallTotal();
                break;

            case 5:
                cout << "\nThank you for using Expense Tracker!\n";
                cout << "Goodbye!\n";
                break;

            default:
                cout << "\nInvalid choice! Please select 1 to 5.\n";
        }

    } while (choice != 5);

    return 0;
}
