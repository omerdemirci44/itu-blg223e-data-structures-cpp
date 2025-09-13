#ifndef DOUBLY_LL_HPP
#define DOUBLY_LL_HPP

template<typename T>
struct Node {
    T data;
    Node *next = 0;
    Node *previous = 0;
};

template<typename T>
struct DoublyList
{
    Node<T>* head = 0;
    Node<T>* tail = 0;
    int elemcount = 0;

    void addFront(T);
    void addBack(T);
    void add(T, int);
    void removeFront();
    void removeBack();
    void remove(int);
    T get(int);
};

template<class T>
void DoublyList<T>::addBack(T new_element) {
    Node<T>* newnode = new Node<T>;
    newnode->data = new_element;
    newnode->previous = this->tail;
    if (this->tail) this->tail->next = newnode;
    this->tail = newnode;
    elemcount++;
    if(elemcount == 1) this->head = newnode;
}

template<class T>
T DoublyList<T>::get(int position)
{
    if (position < 0 || position >= elemcount) {
        // Sınır koruması: çağrılar geçerli indekslerle yapılmalı; emniyet için başı döndür.
        return this->head ? this->head->data : T();
    }
    Node<T>* it = this->head;
    for(int i = 0; i < position ; i++) it = it->next;
    return it->data;
}

template<class T>
void DoublyList<T>::removeBack() {
    if (this->tail) {
        Node<T>* old = this->tail;
        if (this->tail->previous) this->tail->previous->next = 0;
        this->tail = this->tail->previous;
        delete old;
        elemcount--;
        if (elemcount == 0) this->head = 0; // boşalınca head=NULL
    }
}

template<class T>
void DoublyList<T>::removeFront() {
    if (this->head) {
        Node<T>* old = this->head;
        if (this->head->next) this->head->next->previous = 0;
        this->head = this->head->next;
        delete old;
        elemcount--;
        if (elemcount == 0) this->tail = 0; // boşalınca tail=NULL
    }
}

template<class T>
void DoublyList<T>::addFront(T new_element) {
    Node<T>* n = new Node<T>;
    n->data = new_element;
    n->next = this->head;
    if (this->head) this->head->previous = n;
    this->head = n;
    elemcount++;
    if(elemcount == 1) this->tail = n;
}

template<class T>
void DoublyList<T>::add(T new_element, int position)
{
    if (position == 0) { addFront(new_element); return; }
    else if (position > elemcount) return;

    if (position == elemcount) { // sona ekleme yolu
        addBack(new_element);
        return;
    }

    Node<T>* n = new Node<T>;
    n->data = new_element;
    Node<T>* prev = 0;
    Node<T>* posp = this->head;

    for(int i = 0; i < position ; i++) {
        prev = posp;
        posp = posp->next;
    }

    prev->next = n;
    n->next = posp;
    n->previous = prev;
    if (posp) posp->previous = n;

    elemcount++;
}

template<class T>
void DoublyList<T>::remove(int position)
{
    if (position == 0) { removeFront(); return; }
    else if (position == elemcount-1) { removeBack(); return; }
    else if(position >= elemcount) return;

    Node<T>* prev = 0;
    Node<T>* posp = this->head;

    for(int i = 0; i < position ; i++) {
        prev = posp;
        posp = posp->next;
    }
    Node<T>* old = posp;
    prev->next = posp->next;
    if (posp->next) posp->next->previous = prev;
    delete old;
    elemcount--;
}

#endif
