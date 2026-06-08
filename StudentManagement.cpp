#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Student
{
public:
    int id;
    string name;
    int age;
    string course;
    float marks;
};

void addStudent()
{
    Student s;

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore();
    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file("students.txt", ios::app);

    file << s.id << "|"
         << s.name << "|"
         << s.age << "|"
         << s.course << "|"
         << s.marks << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    ifstream file("students.txt");

    string line;

    cout << "\n===== Student Records =====\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void searchStudent()
{
    int searchId;

    cout << "\nEnter Student ID to Search: ";
    cin >> searchId;

    ifstream file("students.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        size_t pos = line.find("|");
        int id = stoi(line.substr(0, pos));

        if (id == searchId)
        {
            cout << "\nRecord Found:\n";
            cout << line << endl;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

void deleteStudent()
{
    int deleteId;

    cout << "\nEnter Student ID to Delete: ";
    cin >> deleteId;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        size_t pos = line.find("|");
        int id = stoi(line.substr(0, pos));

        if (id != deleteId)
        {
            temp << line << endl;
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

void updateStudent()
{
    int updateId;

    cout << "\nEnter Student ID to Update: ";
    cin >> updateId;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        size_t pos = line.find("|");
        int id = stoi(line.substr(0, pos));

        if (id == updateId)
        {
            Student s;

            s.id = updateId;

            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;

            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            temp << s.id << "|"
                 << s.name << "|"
                 << s.age << "|"
                 << s.course << "|"
                 << s.marks << endl;

            found = true;
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
