#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    string fullName;
    int id;
    float grade;

    cout << "Enter Full Name: ";
    getline(cin, fullName);
    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Grade: ";
    cin >> grade;

    ofstream outFile("Student.txt");
    if (!outFile) {
        cerr << "Error creating Student.txt" << endl;
        return 1;
    }

    outFile << "Full Name: " << fullName << "\n";
    outFile << "ID: " << id << "\n";
    outFile << "Grade: " << grade << "\n";
    outFile.close();

    cout << "Saved to Student.txt successfully.\n";
    return 0;
}
