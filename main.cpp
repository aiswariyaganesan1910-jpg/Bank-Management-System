#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nCourse: " << course;
        cout << "\n--------------------------\n";
    }
};

// Check duplicate ID
bool isDuplicate(int id) {
    ifstream file("students.txt");
    Student s;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == id)
            return true;
    }
    return false;
}

// Add Student
void addStudent() {
    Student s;
    s.input();

    if (isDuplicate(s.id)) {
        cout << "ID already exists!" << endl;
        return;
    }

    ofstream file("students.txt", ios::app);
    file << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
    file.close();

    cout << "Student added successfully!" << endl;
}

// Display Students
void displayStudents() {
    ifstream file("students.txt");

    if (!file || file.peek() == EOF) {
        cout << "No records found!" << endl;
        return;
    }

    Student s;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        s.display();
    }

    file.close();
}

// Search Student
void searchStudent() {
    ifstream file("students.txt");

    if (!file) {
        cout << "File not found!" << endl;
        return;
    }

    int searchId;
    cout << "Enter ID to search: ";
    cin >> searchId;

    Student s;
    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == searchId) {
            s.display();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found!" << endl;

    file.close();
}

// Update Student (FIXED)
void updateStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int searchId;
    cout << "Enter ID to update: ";
    cin >> searchId;

    Student s;
    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == searchId) {
            Student old = s; // backup original

            cout << "Enter new details:" << endl;
            s.input();

            if (isDuplicate(s.id) && s.id != searchId) {
                cout << "New ID already exists! Update cancelled." << endl;

                // write old record back
                temp << old.id << "|" << old.name << "|" << old.age << "|" << old.course << endl;
                found = true;
                continue;
            }

            found = true;
        }

        temp << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record updated successfully!" << endl;
    else
        cout << "Student not found!" << endl;
}

// Delete Student
void deleteStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int searchId;
    cout << "Enter ID to delete: ";
    cin >> searchId;

    Student s;
    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == searchId) {
            found = true;
            continue;
        }

        temp << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record deleted successfully!" << endl;
    else
        cout << "Student not found!" << endl;
}

// Menu
int main() {
    int choice;

    do {
        cout << "\n==============================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM\n";
        cout << "==============================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input!" << endl;
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting..." << endl; break;
            default: cout << "Invalid choice!" << endl;
        }

    } while (choice != 6);

    return 0;
}