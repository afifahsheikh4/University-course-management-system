#include "system.h"

bool eligible(Student *s, Course *c) {
    if (s->current.contains(c->code)) cout << "Already enrolled.\n";
    else if (s->completed.contains(c->code)) cout << "Already completed.\n";
    else if (!prerequisites(s,c)) return false;
    else if (credits(s->current)+c->info.credits > LIMIT) cout << "Credit limit exceeded.\n";
    else {
        string clash = timetable(s,c);
        if (clash.empty()) return true;
        cout << "Clash with " << clash << '\n';
    }
    return false;
}

void enroll(Student *s, Course *c) {
    if (!eligible(s,c)) return;
    if (c->enrolled == c->info.capacity) return joinQueue(s,c);
    s->current.add(c->code);
    c->enrolled++;
    s->history.add("Enrolled in " + c->code);
    cout << "Enrolled in " << c->code << '\n';
}

void drop(Student *s, Course *c) {
    if (!s->current.remove(c->code)) {
        cout << "Not enrolled.\n";
        return;
    }
    c->enrolled--;
    s->history.add("Dropped " + c->code);
    cout << "Dropped " << c->code << '\n';
    promote(c);
}