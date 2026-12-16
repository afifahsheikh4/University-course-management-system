#include "system.h"

void roster(Course *c) {
    cout << "Enrolled (" << c->enrolled << ")\n";
    for (Student *head : students)
        for (Student *s=head; s; s=s->next)
            if (s->current.contains(c->code)) cout << s->id << " " << s->name << '\n';
    cout << "Waiting in order\n";
    for (Node *p=c->waiting.ids.head; p; p=p->next) cout << p->value << '\n';
}
void allRecords() {
    for (Student *head : students)
        for (Student *s=head; s; s=s->next) {
            cout << '\n' << s->id << " " << s->name << '\n';
            records(s);
        }
}
void summary(Course *tree) {
    if (!tree) return;
    summary(tree->left);
    cout << tree->code << " enrolled " << tree->enrolled << " capacity "
         << tree->info.capacity << " free " << tree->info.capacity-tree->enrolled
         << " waiting " << tree->waiting.size << '\n';
    summary(tree->right);
}
