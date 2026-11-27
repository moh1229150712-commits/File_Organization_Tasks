#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct StudentRecord {
    char name[20];
    int id;
    float grade;
    char delim;
};

int main() {
    ofstream outFile("students.txt", ios::app);
    if (!outFile) {
        cerr << "Error opening students.txt" << endl;
        return 1;
    }

    char choice = 'y';
    while (choice == 'y' || choice == 'Y') {
        StudentRecord rec;
        rec.delim = '$';

        cout << "Enter student name: ";
        cin >> ws;
        cin.getline(rec.name, 20);

        cout << "Enter student ID: ";
        cin >> rec.id;

        cout << "Enter student grade: ";
        cin >> rec.grade;

        outFile << rec.name << ", " << rec.id << ", " << rec.grade << " " << rec.delim << "\n";

        cout << "Add another record? (y/n): ";
        cin >> choice;
    }

    outFile.close();
    cout << "Records saved to students.txt\n";
    return 0;
}
