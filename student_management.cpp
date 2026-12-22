
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string department;
};

void addStudent() {
    Student s;
    cout << "\nEnter Student ID: ";
    cin >> s.id;

    ifstream check("students.txt");
    Student temp;
    while (check >> temp.id >> temp.name >> temp.age >> temp.department) {
        if (temp.id == s.id) {
            cout << "Student ID already exists!\n";
            check.close();
            return;
        }
    }
    check.close();

    cout << "Enter Name (no spaces): ";
    cin >> s.name;
    cout << "Enter Age: ";
    cin >> s.age;
    cout << "Enter Department: ";
    cin >> s.department;

    ofstream file("students.txt", ios::app);
    file << s.id << " " << s.name << " "
         << s.age << " " << s.department << endl;
    file.close();

    cout << "\nStudent added successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    Student s;
    bool found = false;

    cout << "\n--- STUDENT RECORDS ---\n";

    while (file >> s.id >> s.name >> s.age >> s.department) {
        found = true;
        cout << "\nID: " << s.id;
        cout << "\nName: " << s.name;
        cout << "\nAge: " << s.age;
        cout << "\nDepartment: " << s.department << "\n";
    }

    if (!found)
        cout << "No student records found.\n";

    file.close();
}

void searchStudent() {
    int id;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to search: ";
    cin >> id;

    ifstream file("students.txt");

    while (file >> s.id >> s.name >> s.age >> s.department) {
        if (s.id == id) {
            cout << "\nStudent Found!\n";
            cout << "Name: " << s.name << "\n";
            cout << "Age: " << s.age << "\n";
            cout << "Department: " << s.department << "\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found!\n";

    file.close();
}

void updateStudent() {
    int id;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to update: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.id >> s.name >> s.age >> s.department) {
        if (s.id == id) {
            cout << "Enter New Name: ";
            cin >> s.name;
            cout << "Enter New Age: ";
            cin >> s.age;
            cout << "Enter New Department: ";
            cin >> s.department;
            found = true;
        }

        temp << s.id << " " << s.name << " "
             << s.age << " " << s.department << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student updated successfully!\n";
    else
        cout << "Student not found!\n";
}

void deleteStudent() {
    int id;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to delete: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.id >> s.name >> s.age >> s.department) {
        if (s.id == id) {
            found = true;
            continue;
        }

        temp << s.id << " " << s.name << " "
             << s.age << " " << s.department << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Student deleted successfully!\n";
    else
        cout << "Student not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
