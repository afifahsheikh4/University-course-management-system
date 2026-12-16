#include "system.h"
Course *root = nullptr;

// Return the link itself so insertion and deletion can change it.
Course *&locate(Course *&tree, string code) {
    if (!tree || tree->code == code) return tree;
    if (code < tree->code) return locate(tree->left, code);
    return locate(tree->right, code);
}
Course *findCourse(string code) { return locate(root, code); }

bool insertCourse(string code, Details info) {
    Course *&place = locate(root, code);
    if (place) return false;
    place = new Course;
    place->code = code;
    place->info = info;
    return true;
}

void eraseCourse(Course *&tree) {
    Course *old = tree;
    if (!old->left) tree = old->right;
    else if (!old->right) tree = old->left;
    else {
        // Move the smallest node from the right subtree, including its queue.
        Course **link = &old->right;
        while ((*link)->left) link = &(*link)->left;
        tree = *link;
        *link = tree->right;
        tree->left = old->left;
        tree->right = old->right;
    }
    delete old;
}

void showCourse(Course *c) {
    Details &d = c->info;
    cout << c->code << " | " << d.title << " | " << d.dept
         << " | semester " << d.semester << " | credits " << d.credits
         << " | free " << d.capacity-c->enrolled << "/" << d.capacity
         << " | waiting " << c->waiting.size << " | requires";
    if (!c->needs.head) cout << " none";
    for (Node *n = c->needs.head; n; n = n->next) cout << " " << n->value;
    cout << '\n';
    for (int i=0; i<d.count; i++) showSlot(d.slots[i]);
}

void catalog(Course *tree, int semester, int &matches) {
    if (!tree) return;
    catalog(tree->left, semester, matches);
    if (tree->info.semester == semester) {
        showCourse(tree);
        matches++;
    }
    catalog(tree->right, semester, matches);
}
