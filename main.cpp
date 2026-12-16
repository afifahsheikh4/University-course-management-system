#include "system.h"

string ask(string prompt) {
    string value;
    while (true) {
        cout << prompt << ": ";
        if (!getline(cin,value)) throw 0;
        if (value.find_first_not_of(" \t") != string::npos && value.find(',') == string::npos)
            return value;
        cout << "Enter a value without commas.\n";
    }
}
int number(string prompt, int low, int high) {
    int n;
    char extra;
    while (true) {
        istringstream input(ask(prompt));
        if (input >> n && !(input >> extra) && low <= n && n <= high) return n;
        cout << "Enter an integer from " << low << " to " << high << ".\n";
    }
}
void offered() {
    int matches = 0;
    catalog(root,number("Semester (1 or 2)",1,2),matches);
    if (!matches) cout << "No courses offered.\n";
}
void studentMenu(Student *s) {
    if (!s) return;
    save();
    Stack undo;
    while (true) {
        int op = number("\nStudent menu\n1 See courses offered  2 Enroll in a course  3 Drop a course\n"
                        "4 My current courses and records  5 My timetable  6 Undo last enroll or drop\n"
                        "7 Prerequisite chain  8 Browse courses one by one  0 Logout",0,8);
        if (!op) return;
        if (op == 1) offered();
        else if (op == 4) records(s);
        else if (op == 5) timetable(s);
        else if (op == 6) { undoLast(s,undo); save(); }
        else if (op == 8) browse(number("Semester (1 or 2)",1,2));
        else {
            Course *c = findCourse(ask("Course code"));
            if (!c) cout << "Course not found.\n";
            else if (op == 7) prerequisiteChain(c);
            else {
                bool was = s->current.contains(c->code);
                if (op == 2) enroll(s,c);
                else drop(s,c);
                if (was != s->current.contains(c->code)) undo.push((op == 2 ? "E " : "D ") + c->code);
                save();
            }
        }
    }
}
void student() {
    int op = number("\n1 Login  2 Create account  0 Back",0,2);
    if (op == 1) studentMenu(login());
    else if (op == 2) {
        string id = ask("Reg no (e.g. 2025066)"), name = ask("Full name");
        if (id.size() != 7 || id.compare(0,4,"2025") || id.find_first_not_of("0123456789") != string::npos)
            cout << "Reg no must be 2025 followed by 3 digits.\n";
        else if (registerStudent(id,name,ask("Password"))) {
            cout << "Account created. You can login now.\n";
            save();
        } else cout << "This reg no already has an account.\n";
    }
}
int main() {
    if (!load()) {
        cout << "Check the six CSV files in data/ and run from the project folder.\n";
        cleanup();
        return 1;
    }
    cout << "===== Welcome to University Course Management System =====\n";
    try {
        while (true) {
            int op = number("\nAre you an Admin or a Student?\n1 Student  2 Admin  0 Exit",0,2);
            if (!op) break;
            if (op == 1) student();
            else admin();
        }
    } catch (int) { cout << "\nInput ended.\n"; }
    cout << "Goodbye!\n";
    cleanup();
}