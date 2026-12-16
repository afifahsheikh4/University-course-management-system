#include "system.h"

// Each course points to its requirements. A path back would form a cycle.
void resetVisits(Course *tree) {
    if (!tree) return;
    tree->visited = false;
    resetVisits(tree->left);
    resetVisits(tree->right);
}
bool reaches(Course *from, Course *target) {
    if (from == target) return true;
    if (from->visited) return false;
    from->visited = true;
    for (Node *p = from->needs.head; p; p = p->next)
        if (reaches(findCourse(p->value),target)) return true;
    return false;
}
bool addRequirement(Course *c, Course *required) {
    if (!required || c->needs.contains(required->code)) return false;
    resetVisits(root);
    if (reaches(required,c)) return false;
    c->needs.add(required->code);
    return true;
}
bool prerequisites(Student *s, Course *c) {
    bool ok = true;
    for (Node *p = c->needs.head; p; p = p->next)
        if (!s->completed.contains(p->value)) {
            cout << "Missing prerequisite " << p->value << '\n';
            ok = false;
        }
    return ok;
}
bool referenced(Course *tree, string code) {
    return tree && (tree->needs.contains(code) || referenced(tree->left,code)
                    || referenced(tree->right,code));
}
