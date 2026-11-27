#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main() {
    ofstream outFile("grades.txt");
    if (!outFile) {
        cerr << "Error creating grades.txt" << endl;
        return 1;
    }

    cout << "Enter 5 integer grades:\n";
    for (int i = 0; i < 5; ++i) {
        int g;
        cin >> g;
        outFile << g << "\n";
    }
    outFile.close();

    ifstream inFile("grades.txt");
    if (!inFile) {
        cerr << "Error opening grades.txt for reading" << endl;
        return 1;
    }

    cout << "Grades in file:\n";
    int grade;
    while (inFile >> grade) {
        cout << grade << "\n";
    }
    inFile.close();

    int targetGrade;
    cout << "Enter a grade to delete: ";
    cin >> targetGrade;

    ifstream srcFile("grades.txt");
    ofstream tempFile("temp_grades.txt");
    if (!srcFile || !tempFile) {
        cerr << "Error opening files for deletion." << endl;
        return 1;
    }

    bool removedOne = false;
    while (srcFile >> grade) {
        if (grade == targetGrade && !removedOne) {
            removedOne = true;
            continue;
        }
        tempFile << grade << "\n";
    }
    srcFile.close();
    tempFile.close();

    if (remove("grades.txt") != 0) {
        cerr << "Error: Failed to remove original grades.txt" << endl;
        return 1;
    }
    if (rename("temp_grades.txt", "grades.txt") != 0) {
        cerr << "Error: Failed to rename temporary file to grades.txt" << endl;
        return 1;
    }

    if (removedOne) {
        cout << "Success: Grade deleted and grades.txt updated.\n";
    } else {
        cout << "Notice: Grade not found; grades.txt replaced without changes.\n";
    }

    return 0;
}
