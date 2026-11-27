#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Person {
    string name;
    int age;
};

int main() {
    int count;
    cout << "How many persons do you want to add? ";
    cin >> count;

    ofstream dataFile("persons.txt");
    if (!dataFile) {
        cerr << "Error creating persons.txt" << endl;
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        string name;
        int age;
        cout << "Person " << (i + 1) << " name: ";
        cin >> ws;
        getline(cin, name);
        cout << "Person " << (i + 1) << " age: ";
        cin >> age;
        dataFile << name << "\t" << age << "\n";
    }
    dataFile.close();

    ifstream readFile("persons.txt");
    if (!readFile) {
        cerr << "Error opening persons.txt" << endl;
        return 1;
    }

    vector<Person> persons;
    Person temp;
    while (readFile >> temp.name >> temp.age) {
        persons.push_back(temp);
    }
    readFile.close();

    if (persons.empty()) {
        cout << "No person records found." << endl;
        return 0;
    }

    Person youngest = persons[0];
    Person oldest = persons[0];
    for (size_t i = 1; i < persons.size(); ++i) {
        if (persons[i].age < youngest.age) {
            youngest = persons[i];
        }
        if (persons[i].age > oldest.age) {
            oldest = persons[i];
        }
    }

    ofstream resFile("results.txt");
    if (!resFile) {
        cerr << "Error creating results.txt" << endl;
        return 1;
    }

    resFile << "Younger person: " << youngest.name << " (" << youngest.age << ")\n";
    resFile << "Older person: " << oldest.name << " (" << oldest.age << ")\n";
    resFile.close();

    cout << "Younger: " << youngest.name << " (" << youngest.age << ")\n";
    cout << "Older: " << oldest.name << " (" << oldest.age << ")\n";
    cout << "Results saved to results.txt\n";
    return 0;
}
