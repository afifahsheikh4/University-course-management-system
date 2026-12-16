#include "system.h"

bool load() {
    ifstream users("data/students.csv"), courses("data/courses.csv");
    if (!users || !courses) return false;
    string line, id, name, password, code, other;
    while (getline(users,line)) {
        if (line.empty()) continue;
        istringstream row(line);
        if (!getline(row,id,',') || !getline(row,name,',') || !getline(row,password,',')
            || !registerStudent(id,name,password)) return false;
        getline(row,findStudent(id)->notices);
    }
    while (getline(courses,line)) {
        if (line.empty()) continue;
        Details d{};
        istringstream row(line);
        getline(row,code,',');
        getline(row,d.title,',');
        getline(row,d.dept,',');
        string numbers;
        getline(row,numbers);
        for (char &ch : numbers) if (ch == ',') ch = ' ';
        istringstream fields(numbers);
        if (!(fields >> d.credits >> d.semester >> d.capacity >> d.count)
            || d.count < 1 || d.count > 3 || d.credits < 1 || d.credits > LIMIT
            || d.capacity < 1) return false;
        for (int i=0; i<d.count; i++) {
            Slot &t = d.slots[i];
            t.code = code;
            if (!(fields >> t.day >> t.start >> t.end) || t.day < 1 || t.day > 7
                || t.start < 0 || t.end > 1440 || t.end <= t.start) return false;
        }
        if (!insertCourse(code,d)) return false;
    }
    string files[] = {"prereqs","completed","enrollments","waitlists"};
    for (string file : files) {
        ifstream input("data/"+file+".csv");
        if (!input) return false;
        while (getline(input,line)) {
            if (line.empty()) continue;
            istringstream row(line);
            if (!getline(row,other,',') || !getline(row,code)) return false;
            Course *c = findCourse(code);
            if (!c) return false;
            if (file == "prereqs") {
                if (!addRequirement(c,findCourse(other))) return false;
                continue;
            }
            Student *s = findStudent(other);
            if (!s || s->completed.contains(code) || s->current.contains(code)) return false;
            if (file == "completed") s->completed.add(code);
            else if (file == "enrollments") {
                if (!eligible(s,c) || c->enrolled >= c->info.capacity) return false;
                s->current.add(code);
                c->enrolled++;
            } else {
                if (c->waiting.ids.contains(other)) return false;
                c->waiting.enqueue(other);
            }
        }
    }
    return true;
}

void writeTree(Course *c, ofstream &courses, ofstream &edges, ofstream &queues) {
    if (!c) return;
    Details &d = c->info;
    courses << c->code << ',' << d.title << ',' << d.dept << ',' << d.credits
            << ',' << d.semester << ',' << d.capacity << ',' << d.count;
    for (int i=0; i<d.count; i++) {
        Slot &t = d.slots[i];
        courses << ',' << t.day << ',' << t.start << ',' << t.end;
    }
    courses << '\n';
    for (Node *p=c->needs.head; p; p=p->next) edges << p->value << ',' << c->code << '\n';
    for (Node *p=c->waiting.ids.head; p; p=p->next) queues << p->value << ',' << c->code << '\n';
    writeTree(c->left,courses,edges,queues);
    writeTree(c->right,courses,edges,queues);
}
bool save() {
    ofstream users("data/students.csv"), courses("data/courses.csv"), edges("data/prereqs.csv");
    ofstream current("data/enrollments.csv"), done("data/completed.csv"), queues("data/waitlists.csv");
    writeTree(root,courses,edges,queues);
    for (Student *head : students)
        for (Student *s=head; s; s=s->next) {
            users << s->id << ',' << s->name << ',' << s->password << ',' << s->notices << '\n';
            for (Node *p=s->current.head; p; p=p->next) current << s->id << ',' << p->value << '\n';
            for (Node *p=s->completed.head; p; p=p->next) done << s->id << ',' << p->value << '\n';
        }
    if (users.flush() && courses.flush() && edges.flush() && current.flush()
        && done.flush() && queues.flush()) return true;
    cout << "Save failed. Check data folder permissions.\n";
    return false;
}
void cleanup() {
    while (root) eraseCourse(root);
    for (Student *&head : students)
        while (head) {
            Student *old = head;
            head = head->next;
            delete old;
        }
}
