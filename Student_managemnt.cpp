#include <iostream>
#include <mysql.h>
#include <string>

using namespace std;

class Student {
private:
    int id;
    string name;
    int age;
    string course;

public:
    Student() {}
    Student(string n, int a, string c) {
        name = n;
        age = a;
        course = c;
    }

    void addStudent(MYSQL* conn) {
        string query = "INSERT INTO students (name, age, course) VALUES ('" + name + "'," + to_string(age) + ",'" + course + "')";
        if (mysql_query(conn, query.c_str())) {
            cout << "Insert Error: " << mysql_error(conn) << endl;
        } else {
            cout << "Student added successfully!" << endl;
        }
    }

    void viewStudents(MYSQL* conn) {
        if (mysql_query(conn, "SELECT * FROM students")) {
            cout << "Query Error: " << mysql_error(conn) << endl;
            return;
        }
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        cout << "\n--- Student List ---\n";
        while ((row = mysql_fetch_row(res))) {
            cout << "ID: " << row[0] << " | Name: " << row[1] << " | Age: " << row[2] << " | Course: " << row[3] << endl;
        }
        mysql_free_result(res);
    }

    void updateStudent(MYSQL* conn, int sid) {
        string query = "UPDATE students SET name='" + name + "', age=" + to_string(age) + ", course='" + course + "' WHERE id=" + to_string(sid);
        if (mysql_query(conn, query.c_str())) {
            cout << "Update Error: " << mysql_error(conn) << endl;
        } else {
            cout << "Student updated successfully!" << endl;
        }
    }

    void deleteStudent(MYSQL* conn, int sid) {
        string query = "DELETE FROM students WHERE id=" + to_string(sid);
        if (mysql_query(conn, query.c_str())) {
            cout << "Delete Error: " << mysql_error(conn) << endl;
        } else {
            cout << "Student deleted successfully!" << endl;
        }
    }
};

int main() {
    MYSQL* conn;
    conn = mysql_init(0);
    conn = mysql_real_connect(conn, "localhost", "root", "Ycpait24", "student_db", 3306, NULL, 0);

    if (!conn) {
        cout << "Connection failed: " << mysql_error(conn) << endl;
        return 1;
    }

    int choice;
    do {
        cout << "\n--- Student Management ---\n";
        cout << "1. Add Student\n2. View Students\n3. Update Student\n4. Delete Student\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string n, c;
            int a;
            cin.ignore();
            cout << "Enter name: "; getline(cin, n);
            cout << "Enter age: "; cin >> a;
            cin.ignore();
            cout << "Enter course: "; getline(cin, c);
            Student s(n, a, c);
            s.addStudent(conn);
        } 
        else if (choice == 2) {
            Student s;
            s.viewStudents(conn);
        }
        else if (choice == 3) {
            int id, a; string n, c;
            cout << "Enter student ID to update: "; cin >> id;
            cin.ignore();
            cout << "Enter new name: "; getline(cin, n);
            cout << "Enter new age: "; cin >> a;
            cin.ignore();
            cout << "Enter new course: "; getline(cin, c);
            Student s(n, a, c);
            s.updateStudent(conn, id);
        }
        else if (choice == 4) {
            int id;
            cout << "Enter student ID to delete: "; cin >> id;
            Student s;
            s.deleteStudent(conn, id);
        }
    } while (choice != 5);

    mysql_close(conn);
    return 0;
}
