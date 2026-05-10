#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

class Student {
public:
    int roll;
    char name[50];
    float marks;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    char grade() {
        if (marks >= 80) return 'A';
        else if (marks >= 60) return 'B';
        else if (marks >= 40) return 'C';
        else return 'F';
    }

    void display() {
        cout << "\nRoll: " << roll;
        cout << "\nName: " << name;
        cout << "\nMarks: " << marks;
        cout << "\nGrade: " << grade() << endl;
    }
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);
    s.input();
    file << s.roll << " " << s.name << " " << s.marks << endl;
    file.close();
    cout << "Student Added!\n";
}

void displayStudents() {
    Student s;
    ifstream file("students.txt");

    while (file >> s.roll >> s.name >> s.marks) {
        s.display();
    }
    file.close();
}

void searchStudent() {
    int r, found = 0;
    Student s;
    ifstream file("students.txt");

    cout << "Enter Roll: ";
    cin >> r;

    while (file >> s.roll >> s.name >> s.marks) {
        if (s.roll == r) {
            s.display();
            found = 1;
        }
    }

    if (!found) cout << "Not Found!\n";
    file.close();
}

void deleteStudent() {
    int r;
    Student s;
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    cout << "Enter Roll to Delete: ";
    cin >> r;

    while (file >> s.roll >> s.name >> s.marks) {
        if (s.roll != r) {
            temp << s.roll << " " << s.name << " " << s.marks << endl;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    cout << "Deleted Successfully!\n";
}

void updateStudent() {
    int r;
    Student s;
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    cout << "Enter Roll to Update: ";
    cin >> r;

    while (file >> s.roll >> s.name >> s.marks) {
        if (s.roll == r) {
            cout << "Enter New Data:\n";
            s.input();
        }
        temp << s.roll << " " << s.name << " " << s.marks << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    cout << "Updated Successfully!\n";
}

int main() {
    int choice;

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add\n2. Display\n3. Search\n4. Delete\n5. Update\n6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: cout << "Exit...\n"; break;
            default: cout << "Invalid!\n";
        }

    } while (choice != 6);

    return 0;
}
