#include "system.h"
Course *&locate(Course *&tree, string code);

Details readDetails(string code) {
    Details d{};
    d.title = ask("Title");
    d.dept = ask("Department");
    d.credits = number("Credits",1,LIMIT);
    d.semester = number("Semester (1 or 2)",1,2);
    d.capacity = number("Capacity",1,10000);
    d.count = number("Weekly meetings",1,3);
    for (int i=0; i<d.count; i++) {
        Slot &t = d.slots[i];
        t.code = code;
        t.day = number("Day (Monday = 1)",1,7);
        t.start = number("Start in minutes from midnight",0,1439);
        t.end = number("End in minutes from midnight",t.start+1,1440);
        for (int j=0; j<i; j++) {
            Slot &u = d.slots[j];
            if (t.day == u.day && t.start < u.end && u.start < t.end) {
                cout << "Overlap. Re-enter meeting.\n";
                i--;
                break;
            }
        }
    }
    return d;
}
bool hasHistory(string code) {
    for (Student *head : students)
        for (Student *s=head; s; s=s->next)
            if (s->completed.contains(code)) return true;
    return false;
}
void admin() {
    if (ask("Admin password") != "admin123") {
        cout << "Access denied.\n";
        return;
    }
    while (true) {
        int op = number("\nAdmin menu\n1 See courses offered  2 Add course  3 Edit course  4 Delete course\n"
                        "5 Change capacity  6 Add prerequisite  7 Remove prerequisite  8 Record completion\n"
                        "9 Course roster  10 Seat summary  11 All student records  12 Sort courses  0 Logout",0,12);
        if (!op) return;
        if (op == 1) { offered(); continue; }
        if (op == 10) { summary(root); continue; }
        if (op == 11) { allRecords(); continue; }
        if (op == 12) { sortedCourses(); continue; }
        string code = ask("Course code");
        Course *&c = locate(root,code);
        if (op == 2) {
            if (c) { cout << "Duplicate code.\n"; continue; }
            insertCourse(code,readDetails(code));
        } else if (!c) { cout << "Course not found.\n"; continue; }
        else if (op == 9) { roster(c); continue; }
        else if (op == 8) complete(findStudent(ask("Reg no")),c);
        else if (op == 5) {
            c->info.capacity = number("Capacity",c->enrolled ? c->enrolled : 1,10000);
            promote(c);
        } else if (c->enrolled || c->waiting.size) {
            cout << "Active course. Only capacity can change.\n";
            continue;
        } else if (op == 3 && !hasHistory(code)) c->info = readDetails(code);
        else if (op == 4 && !hasHistory(code) && !referenced(root,code)) eraseCourse(c);
        else if (op == 6) {
            if (!addRequirement(c,findCourse(ask("Required code"))))
                cout << "Unknown, duplicate or cyclic prerequisite.\n";
        } else if (op == 7) {
            if (!c->needs.remove(ask("Required code"))) cout << "Requirement not found.\n";
        } else cout << "Course has history or is required elsewhere.\n";
        save();
    }
}
