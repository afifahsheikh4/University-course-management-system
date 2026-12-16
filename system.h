#pragma once
#include <iostream>
#include <sstream>
#include <fstream>
using namespace std;

const int LIMIT = 21, BUCKETS = 101;
struct Node {
    string value;
    Node *next;
};
struct List {
    Node *head = nullptr;
    List() = default;
    List(const List&) = delete;
    ~List();
    bool contains(string value);
    void add(string value);
    bool remove(string value);
};
struct Queue {
    List ids;
    Node *rear = nullptr;
    int size = 0;
    void enqueue(string id);
    string peek();
    string dequeue();
};
struct Student {
    string id, name, password, notices;
    List current, completed, history;
    Student *next = nullptr;
};
struct Stack {
    string items[50];
    int top = 0;
    void push(string action);
    string pop();
};
struct Slot {
    int day, start, end;
    string code;
};
struct Details {
    string title, dept;
    int credits, semester, capacity, count;
    Slot slots[3];
};
struct Course {
    string code;
    Details info;
    int enrolled = 0;
    List needs;
    Queue waiting;
    Course *left = nullptr, *right = nullptr;
    bool visited = false;
};
extern Student *students[BUCKETS];
extern Course *root;
string ask(string prompt);
int number(string prompt, int low, int high);
Student *findStudent(string id);
bool registerStudent(string id, string name, string password);
Student *login();
Course *findCourse(string code);
bool insertCourse(string code, Details info);
void eraseCourse(Course *&tree);
void catalog(Course *tree, int semester, int &matches);
void showCourse(Course *c);
void showSlot(Slot slot);
string timetable(Student *s, Course *extra = nullptr);
int credits(List &list);
void records(Student *s);
void complete(Student *s, Course *c);
bool addRequirement(Course *c, Course *required);
bool prerequisites(Student *s, Course *c);
bool referenced(Course *tree, string code);
bool eligible(Student *s, Course *c);
void enroll(Student *s, Course *c);
void drop(Student *s, Course *c);
void promote(Course *c);
void joinQueue(Student *s, Course *c);
void admin();
void summary(Course *tree);
void allRecords();
void resetVisits(Course *tree);
void undoLast(Student *s, Stack &undo);
void prerequisiteChain(Course *start);
void browse(int semester);
void sortedCourses();
void offered();
void roster(Course *c);
bool load();
bool save();
void cleanup();