#include "system.h"
Student *students[BUCKETS] = {};

int bucket(string id) {
    int h = 0;
    for (unsigned char ch : id) h = (31*h + ch) % BUCKETS;
    return h;
}

Student *findStudent(string id) {
    for (Student *s = students[bucket(id)]; s; s = s->next)
        if (s->id == id) return s;
    return nullptr;
}

bool registerStudent(string id, string name, string password) {
    if (findStudent(id)) return false;
    Student *s = new Student;
    s->id = id;
    s->name = name;
    s->password = password;
    int i = bucket(id);
    s->next = students[i];
    students[i] = s;
    return true;
}

Student *login() {
    Student *s = findStudent(ask("Reg no"));
    string password = ask("Password");
    if (!s || password != s->password) {
        cout << "Invalid reg no or password.\n";
        return nullptr;
    }
    cout << "Welcome " << s->name << s->notices << '\n';
    s->notices.clear();
    return s;
}
