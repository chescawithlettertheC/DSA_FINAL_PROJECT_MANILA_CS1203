/*
This program is called Student Name Randomizer with Participation Monitoring Tracker,
it is a console-based C++ program made for randomly and fairly selecting for class participation.
It features a round-based randomization, duplicate name prevention, and participation leaderboard
to monitor how many times each student has been called. Also, this program used core data structures
such as vector for student list, map for counting how many times the student has been called, and set to
manage student data efficiently and for knowing if the student has already been called or not.

The following are the objectives of this program:
1. to allow the additon and removal of student names from the list
2. to prevent duplicate student and repeated calling the same names using case insensitive name validation
3. to track and display each student's participation count through a ranked leaderboard
*/


#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <iomanip>

using namespace std;

// OUTER VARIABLES (CAN BE ACCESS EVERYWHERE)
vector<string> studentList;
map<string, int> participationMap;
set<string> selectedSet;

string toLower(const string& text) {
    string result = text;
    for (int i = 0; i < result.size(); i++) {
        result[i] = static_cast<char>(tolower(result[i]));
    }
    return result;
}

// CHECKING OF DUPLICATE NAMES (NAMES MUST NOT BE REPEATED) (USE TOLOWER TO AVOID REPEATED NAMES EVEN IF THE NAMES IS IN UPPER OR LOWER CASE)
bool studentExists(string name) {
    for (int i = 0; i < studentList.size(); i++) {
        if (toLower(studentList[i]) == toLower(name)) {
            return true;
        }
    }
    return false;
}

// DIPLAYING THE STUDENT LIST
void displayStudentList() {
    cout << "\n--- Student List ---" << endl;
    if (studentList.size() == 0) {
        cout << "No students yet." << endl;
        return;
    }
    for (int i = 0; i < studentList.size(); i++) {
        cout << i + 1 << ". " << studentList[i] << " (called: " << participationMap[studentList[i]] << " time/s)" << endl;
    }

}

// FUNCTION FOR ADDING STUDENT NAME/S
void addStudent() {
    cout << "\n--- Add Student ---" << endl;
    cout << "Enter student name: ";
    cin.ignore();
    string name;
    getline(cin, name);

    if (name == "") {
        cout << "Name cannot be empty." << endl;
        return;
    }

    if (studentExists(name)) {
        cout << "\"" << name << "\" is already in the list." << endl;
        return;
    }

    studentList.push_back(name);
    participationMap[name] = 0;
    cout << "\"" << name << "\" has been added!" << endl;
}

// FUNCTION FOR REMOVING STUDENT NAME/S
void removeStudent() {
    displayStudentList();
    if (studentList.size() == 0) return;

    cout << "\nEnter number of student to remove (0 to cancel): ";
    int choice;
    cin >> choice;

    if (choice == 0) {
        cout << "Cancelled." << endl;
        return;
    }

    if (choice < 1 || choice > studentList.size()) {
        cout << "Invalid choice." << endl;
        return;
    }

    string name = studentList[choice - 1];
    studentList.erase(studentList.begin() + (choice - 1));
    participationMap.erase(name);
    selectedSet.erase(name);

    cout << "\"" << name << "\" has been removed." << endl;
}

// FUNCTION FOR RANDOM SELECTION OF STUDENT
void selectRandomStudent() {
    if (studentList.size() == 0) {
        cout << "No students in the list. Please add students first." << endl;
        return;
    }

    // GET STUDENTS WHO HAVEN'T BEEN CALLED YET THIS ROUND
    vector<string> remaining;
    for (int i = 0; i < studentList.size(); i++) {
        string s = studentList[i];
        if (selectedSet.find(s) == selectedSet.end()) {
            remaining.push_back(s);
        }
    }

    // IF ALL STUDENTS WERE ALREADY CALLED, RESET AND START NEW ROUND
    if (remaining.size() == 0) {
        selectedSet.clear();
        remaining = studentList;
        cout << "All students have been called! Starting a new round." << endl;
    }

    int randomIndex = rand() % remaining.size();
    string chosen = remaining[randomIndex];

    selectedSet.insert(chosen);
    participationMap[chosen]++;

    cout << "\n============================================" << endl;
    cout << "       >> SELECTED STUDENT <<" << endl;
    cout << "============================================" << endl;
    cout << "  " << chosen << endl;
    cout << "  Times Called: " << participationMap[chosen] << endl;
    cout << "============================================" << endl;
}

// FUNCTION FOR VIEW PARTICIPATION SUMMARY(LEADERBOARD)
void viewSummary() {
    if (participationMap.size() == 0) {
        cout << "No data yet. Add students and randomize first." << endl;
        return;
    }

    // COPY MAP TO VECTOR SO WE CAN SORT IT
    vector<pair<string, int>> sortedList;
    for (auto it = participationMap.begin(); it != participationMap.end(); it++) {
        sortedList.push_back(make_pair(it->first, it->second));
    }

    // sort by times called (highest first)
    for (int i = 0; i < sortedList.size(); i++) {
        for (int j = i + 1; j < sortedList.size(); j++) {
            if (sortedList[j].second > sortedList[i].second) {
                swap(sortedList[i], sortedList[j]);
            }
        }
    }

    int total = 0;
    for (int i = 0; i < sortedList.size(); i++) {
        total += sortedList[i].second;
    }

    cout << "\n--- Participation Summary ---" << endl;
    cout << left << setw(6) << "Rank" << setw(30) << "Student Name" << setw(15) << "Times Called" << endl;
    cout << "--------------------------------------------" << endl;

    for (int i = 0; i < sortedList.size(); i++) {
        cout << left << setw(6) << i + 1 << setw(30) << sortedList[i].first << setw(15) << sortedList[i].second << endl;
    }

    cout << "--------------------------------------------" << endl;
    cout << "Total Participation Calls: " << total << endl;
}

// show the main menu
void showMenu() {
    cout << "\n============================================" << endl;
    cout << "  Student Name Randomizer" << endl;
    cout << "  with Participation Monitoring Tracker" << endl;
    cout << "============================================" << endl;
    cout << "[1] Add Student" << endl;
    cout << "[2] Remove Student" << endl;
    cout << "[3] Randomize Student" << endl;
    cout << "[4] View Participation Summary" << endl;
    cout << "[5] View Student List" << endl;
    cout << "[0] Exit" << endl;
    cout << "============================================" << endl;
    cout << "Enter choice: ";
}

int main() {
    srand(time(0));

    int choice = -1;

    while (choice != 0) {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            addStudent();
        } else if (choice == 2) {
            removeStudent();
        } else if (choice == 3) {
            selectRandomStudent();
        } else if (choice == 4) {
            viewSummary();
        } else if (choice == 5) {
            displayStudentList();
        } else if (choice == 0) {
            cout << "Goodbye!" << endl;
        } else {
            cout << "Invalid choice. Please try again." << endl;
        }

        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    return 0;
}
