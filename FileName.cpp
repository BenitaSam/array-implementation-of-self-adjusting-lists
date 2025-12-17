#include <iostream>
using namespace std;

struct ArrList {
    int* data;
    int size;
    int cap;
};

void init(ArrList* L, int cap) {
    L->data = new int[cap];
    L->size = 0;
    L->cap = cap;
}

void free_list(ArrList* L) {
    delete[] L->data;
}

/* ensure capacity */
void ensure(ArrList* L) {
    if (L->size < L->cap) return;
    int newcap = L->cap * 2;
    int* b = new int[newcap];
    for (int i = 0; i < L->size; ++i) b[i] = L->data[i];
    delete[] L->data;
    L->data = b;
    L->cap = newcap;
}

/* insert value at front (index 0) */
void insert_front(ArrList* L, int v) {
    ensure(L);
    for (int i = L->size; i > 0; --i) L->data[i] = L->data[i - 1];
    L->data[0] = v;
    L->size++;
}

/* find value; if found move it to front preserving others' order */
int find_move_to_front(ArrList* L, int v) {
    int i;
    for (i = 0; i < L->size; ++i) if (L->data[i] == v) break;
    if (i == L->size) return -1; // not found
    int tmp = L->data[i];
    for (int j = i; j > 0; --j) L->data[j] = L->data[j - 1];
    L->data[0] = tmp;
    return 0; // success
}

/* demo main */
int main() {
    ArrList L;
    init(&L, 4);
    insert_front(&L, 10);
    insert_front(&L, 20);
    insert_front(&L, 30); // list: 30,20,10
    find_move_to_front(&L, 20); // list: 20,30,10
    for (int i = 0; i < L.size; ++i) cout << L.data[i] << ' ';
    cout << '\n';
    free_list(&L);
    return 0;
}