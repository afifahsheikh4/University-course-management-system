#include "system.h"

List::~List() {
    while (head) remove(head->value);
}
void List::add(string value) { head = new Node{value,head}; }
bool List::contains(string value) {
    for (Node *p=head; p; p=p->next)
        if (p->value == value) return true;
    return false;
}
bool List::remove(string value) {
    Node *prev = nullptr;
    for (Node *p=head; p; p=p->next) {
        if (p->value == value) {
            if (prev) prev->next = p->next;
            else head = p->next;
            delete p;
            return true;
        }
        prev = p;
    }
    return false;
}
int credits(List &list) {
    int total = 0;
    for (Node *p=list.head; p; p=p->next) total += findCourse(p->value)->info.credits;
    return total;
}
void printList(string label, List &list) {
    cout << label << " (" << credits(list) << " credits)\n";
    for (Node *p=list.head; p; p=p->next)
        cout << p->value << " " << findCourse(p->value)->info.title << '\n';
}
void records(Student *s) {
    printList("Current",s->current);
    printList("Completed",s->completed);
    cout << "History (newest first)\n";
    for (Node *p=s->history.head; p; p=p->next) cout << p->value << '\n';
}
void complete(Student *s, Course *c) {
    if (!s) cout << "Student not found.\n";
    else if (s->completed.contains(c->code)) cout << "Already completed.\n";
    else if (c->waiting.ids.contains(s->id)) cout << "Student is waiting for this course.\n";
    else {
        s->completed.add(c->code);
        if (s->current.remove(c->code)) {
            c->enrolled--;
            promote(c);
        }
        cout << "Completion recorded.\n";
    }
}