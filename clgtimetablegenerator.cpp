#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Check whether a time slot is safe for an exam
bool isSafe(int exam, int slot,
            const vector<vector<int>>& graph,
            const vector<int>& color) {
    for (int i = 0; i < graph[exam].size(); i++) {
        if (graph[exam][i] == 1 && color[i] == slot) {
            return false;
        }
    }
    return true;
}

// Greedy Algorithm
vector<int> greedyColoring(
    const vector<vector<int>>& graph, int n) {

    vector<int> color(n, 0);

    for (int exam = 0; exam < n; exam++) {
        int slot = 1;

        while (!isSafe(exam, slot, graph, color)) {
            slot++;
        }

        color[exam] = slot;
    }

    return color;
}

// Backtracking Algorithm
bool backtrackingColoring(
    const vector<vector<int>>& graph,
    vector<int>& color,
    int exam, int n, int maxSlots) {

    if (exam == n) {
        return true;
    }

    for (int slot = 1; slot <= maxSlots; slot++) {
        if (isSafe(exam, slot, graph, color)) {
            color[exam] = slot;

            if (backtrackingColoring(
                    graph, color, exam + 1,
                    n, maxSlots)) {
                return true;
            }

            // Undo the assignment
            color[exam] = 0;
        }
    }

    return false;
}

// Display the timetable
void displayTimetable(
    const vector<string>& exams,
    const vector<int>& color) {

    cout << "\n----- EXAM TIMETABLE -----\n";
    cout << "Exam\t\tTime Slot\n";
    cout << "-------------------------\n";

    for (int i = 0; i < exams.size(); i++) {
        cout << exams[i] << "\t\tSlot "
             << color[i] << "\n";
    }
}

// Main Function
int main() {
    int n, e;

    cout << "COLLEGE EXAM TIMETABLE GENERATOR\n";

    cout << "Enter number of exams: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of exams.\n";
        return 0;
    }

    vector<string> exams(n);

    cout << "\nEnter exam names (no spaces):\n";
    for (int i = 0; i < n; i++) {
        cout << "Exam " << i + 1 << ": ";
        cin >> exams[i];
    }

    cout << "\nEnter number of conflict pairs: ";
    cin >> e;

    if (e < 0 || e > n * (n - 1) / 2) {
        cout << "Invalid number of conflict pairs.\n";
        return 0;
    }

    vector<vector<int>> graph(
        n, vector<int>(n, 0));

    cout << "\nEnter conflicting exam numbers "
         << "(1 to " << n << "):\n";

    for (int i = 0; i < e; i++) {
        int u, v;
        cout << "Conflict pair " << i + 1 << ": ";
        cin >> u >> v;

        if (u < 1 || u > n ||
            v < 1 || v > n || u == v) {
            cout << "Invalid exam numbers.\n";
            return 0;
        }

        graph[u - 1][v - 1] = 1;
        graph[v - 1][u - 1] = 1;
    }

    int choice;

    cout << "\nChoose Algorithm:\n";
    cout << "1. Greedy Algorithm\n";
    cout << "2. Backtracking Algorithm\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        vector<int> color = greedyColoring(graph, n);
        displayTimetable(exams, color);

    } else if (choice == 2) {
        int maxSlots;

        cout << "Enter maximum number of time slots: ";
        cin >> maxSlots;

        if (maxSlots <= 0) {
            cout << "Invalid number of slots.\n";
            return 0;
        }

        vector<int> color(n, 0);

        if (backtrackingColoring(
                graph, color, 0, n, maxSlots)) {
            displayTimetable(exams, color);
        } else {
            cout << "\nNo valid timetable possible "
                 << "with " << maxSlots
                 << " time slots.\n";
        }

    } else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
