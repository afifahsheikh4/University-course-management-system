#include "system.h"

// Stack using an array (LIFO). Used to undo the last enroll or drop. Push and pop are O(1).
void Stack::push(string action) {
    if (top < 50) items[top++] = action;
}
string Stack::pop() { return top ? items[--top] : ""; }

void undoLast(Student *s, Stack &undo) {
    string action = undo.pop();
    if (action.empty()) { cout << "Nothing to undo.\n"; return; }
    Course *c = findCourse(action.substr(2));
    if (!c) cout << "Course no longer exists.\n";
    else if (action[0] == 'E') drop(s,c);
    else enroll(s,c);
}

// Queue using a circular array (FIFO). Used for breadth-first search on the prerequisite graph.
struct ArrayQueue {
    string items[64];
    int front = 0, count = 0;
    void enqueue(string v) { if (count < 64) items[(front + count++) % 64] = v; }
    string dequeue() { string v = items[front]; front = (front + 1) % 64; count--; return v; }
};
// BFS lists direct and indirect prerequisites. O(C + E h) for C courses, E edges, BST height h.
void prerequisiteChain(Course *start) {
    resetVisits(root);
    ArrayQueue q;
    q.enqueue(start->code);
    start->visited = true;
    bool any = false;
    cout << "Prerequisite chain of " << start->code << " (BFS)\n";
    while (q.count) {
        Course *c = findCourse(q.dequeue());
        for (Node *p = c->needs.head; p; p = p->next) {
            Course *need = findCourse(p->value);
            if (need->visited) continue;
            need->visited = any = true;
            cout << "  " << need->code << " is needed for " << c->code << '\n';
            q.enqueue(need->code);
        }
    }
    if (!any) cout << "  none\n";
}

// Circular doubly linked list. Lets a student browse courses with next and previous.
struct Ring {
    Course *course;
    Ring *prev, *next;
};
void buildRing(Course *tree, int semester, Ring *&head) {
    if (!tree) return;
    buildRing(tree->left, semester, head);
    if (tree->info.semester == semester) {
        Ring *r = new Ring{tree, nullptr, nullptr};
        if (!head) head = r->prev = r->next = r;
        else {
            r->prev = head->prev;
            r->next = head;
            head->prev->next = r;
            head->prev = r;
        }
    }
    buildRing(tree->right, semester, head);
}
void browse(int semester) {
    Ring *head = nullptr;
    buildRing(root, semester, head);
    if (!head) { cout << "No courses.\n"; return; }
    Ring *cur = head;
    while (true) {
        showCourse(cur->course);
        int op = number("1 Next  2 Previous  0 Stop", 0, 2);
        if (!op) break;
        cur = op == 1 ? cur->next : cur->prev;
    }
    for (Ring *p = head->next; p != head; ) {
        Ring *n = p->next;
        delete p;
        p = n;
    }
    delete head;
}

// Arrays with bubble sort O(n^2) and insertion sort O(n^2) for admin reports.
void collect(Course *tree, Course *a[], int &n) {
    if (!tree || n == 500) return;
    collect(tree->left, a, n);
    if (n < 500) a[n++] = tree;
    collect(tree->right, a, n);
}
int seatsLeft(Course *c) { return c->info.capacity - c->enrolled; }
void bubbleSortBySeats(Course *a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (seatsLeft(a[j]) < seatsLeft(a[j + 1])) swap(a[j], a[j + 1]);
}
void insertionSortByEnrolled(Course *a[], int n) {
    for (int i = 1; i < n; i++) {
        Course *key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j]->enrolled < key->enrolled) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}
void sortedCourses() {
    Course *a[500];
    int n = 0;
    collect(root, a, n);
    if (number("1 Most seats left (bubble sort)  2 Most enrolled (insertion sort)", 1, 2) == 1)
        bubbleSortBySeats(a, n);
    else insertionSortByEnrolled(a, n);
    for (int i = 0; i < n; i++)
        cout << a[i]->code << " enrolled " << a[i]->enrolled << " seats left " << seatsLeft(a[i]) << '\n';
}