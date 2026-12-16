#include "system.h"

void Queue::enqueue(string id) {
    Node *n = new Node{id,nullptr};
    if (rear) rear->next = n;
    else ids.head = n;
    rear = n;
    size++;
}
string Queue::peek() { return ids.head ? ids.head->value : ""; }
string Queue::dequeue() {
    string id = peek();
    if (ids.remove(id)) size--;
    if (!ids.head) rear = nullptr;
    return id;
}
void joinQueue(Student *s, Course *c) {
    Queue &q = c->waiting;
    if (q.ids.contains(s->id)) cout << "Already waiting.\n";
    else if (number("Full. Join queue? 1 Yes 0 No",0,1)) {
        q.enqueue(s->id);
        cout << "Waiting position " << q.size << '\n';
    }
}
void promote(Course *c) {
    while (c->waiting.size && c->enrolled < c->info.capacity) {
        Student *s = findStudent(c->waiting.dequeue());
        if (eligible(s,c)) {
            s->current.add(c->code);
            c->enrolled++;
            s->notices += " | Seat granted in " + c->code;
            cout << "Waiting student promoted.\n";
        } else s->notices += " | No longer eligible for " + c->code;
    }
}
