#include <iostream>
#include <fstream>
using namespace std;

// ---------- ABSTRACTION ----------
class Person {
protected:
    string name;
    int age;

public:
    virtual void input() = 0;
    virtual void display() = 0;
};

// ---------- INHERITANCE ----------
class Student : public Person {
private:
    int rollNo;
    string department;
    float gpa;

public:
    // Constructor
    Student() {
        rollNo = 0;
        gpa = 0.0;
    }

    // Encapsulation (Setter)
    void input() {
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cout << "Enter Department: ";
        cin >> department;
        cout << "Enter GPA: ";
        cin >> gpa;
    }

    // Polymorphism
    void display() {
        cout << "\n-------------------------\n";
        cout << "Name       : " << name << endl;
        cout << "Age        : " << age << endl;
        cout << "Roll No    : " << rollNo << endl;
        cout << "Department : " << department << endl;
        cout << "GPA        : " << gpa << endl;
    }

    int getRollNo() {
        return rollNo;
    }

    // File Save
    void saveToFile(ofstream &file) {
        file << name << " " << age << " "
             << rollNo << " " << department << " "
             << gpa << endl;
    }

    // File Load
    void loadFromFile(ifstream &file) {
        file >> name >> age >> rollNo >> department >> gpa;
    }

    // Destructor
    ~Student() {
        // cleanup if needed
    }
};

// ---------- SYSTEM CLASS ----------
class StudentSystem {
private:
    Student students[100];
    int total;

public:
    StudentSystem() {
        total = 0;
        loadData();
    }

    void addStudent() {
        students[total].input();
        total++;
        cout << "\nStudent Added Successfully!\n";
    }

    void displayAll() {
        if (total == 0) {
            cout << "\nNo records found.\n";
            return;
        }
        for (int i = 0; i < total; i++)
            students[i].display();
    }

    void searchStudent() {
        int roll;
        cout << "\nEnter Roll No: ";
        cin >> roll;

        for (int i = 0; i < total; i++) {
            if (students[i].getRollNo() == roll) {
                students[i].display();
                return;
            }
        }
        cout << "\nStudent Not Found!\n";
    }

    void saveData() {
        ofstream file("students.txt");
        file << total << endl;
        for (int i = 0; i < total; i++)
            students[i].saveToFile(file);
        file.close();
    }

    void loadData() {
        ifstream file("students.txt");
        if (!file) return;

        file >> total;
        for (int i = 0; i < total; i++)
            students[i].loadFromFile(file);
        file.close();
    }

    void menu() {
        int choice;
        do {
            cout << "\n================================\n";
            cout << "     STUDENT MANAGEMENT SYSTEM   \n";
            cout << "================================\n";
            cout << "1. Add Student\n";
            cout << "2. Display All Students\n";
            cout << "3. Search Student\n";
            cout << "0. Exit\n";
            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addStudent(); break;
                case 2: displayAll(); break;
                case 3: searchStudent(); break;
                case 0: saveData(); cout << "\nExiting...\n"; break;
                default: cout << "\nInvalid Choice!\n";
            }
        } while (choice != 0);
    }
};

// ---------- MAIN ----------
int main() {
    StudentSystem system;
    system.menu();
    return 0;
}
