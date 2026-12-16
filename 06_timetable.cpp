#include "system.h"

void printTime(int t) {
    cout << t/60 << ':' << (t%60 < 10 ? "0" : "") << t%60;
}
void showSlot(Slot slot) {
    const string days[] = {"","Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
    cout << "  " << days[slot.day] << " ";
    printTime(slot.start);
    cout << "-";
    printTime(slot.end);
    cout << " " << slot.code << '\n';
}

void mergeSort(Slot a[], Slot temp[], int lo, int hi) {
    if (hi-lo < 2) return;
    int mid = (lo+hi)/2;
    mergeSort(a,temp,lo,mid);
    mergeSort(a,temp,mid,hi);
    int i = lo, j = mid;
    for (int k=lo; k<hi; k++) {
        if (j == hi || (i < mid && (a[i].day < a[j].day ||
            (a[i].day == a[j].day && a[i].start <= a[j].start))))
            temp[k] = a[i++];
        else temp[k] = a[j++];
    }
    for (int k=lo; k<hi; k++) a[k] = temp[k];
}

void appendSlots(Slot a[], int &n, Course *c) {
    for (int i=0; i<c->info.count; i++) a[n++] = c->info.slots[i];
}
string timetable(Student *s, Course *extra) {
    Slot a[3*(LIMIT+1)], temp[3*(LIMIT+1)];
    int n = 0;
    for (Node *p=s->current.head; p; p=p->next) appendSlots(a,n,findCourse(p->value));
    if (extra) appendSlots(a,n,extra);
    mergeSort(a,temp,0,n);
    if (!n) cout << "No classes.\n";
    for (int i=0; i<n; i++) {
        if (!extra) showSlot(a[i]);
        else if (i && a[i-1].day == a[i].day && a[i].start < a[i-1].end)
            return a[i].code == extra->code ? a[i-1].code : a[i].code;
    }
    return "";
}
