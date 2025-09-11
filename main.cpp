#include <iostream>
#include <stdexcept>
using namespace std;

template<typename T>
struct Node {
    T data;
    Node<T>* next;
    Node<T>* prev;
    Node(T val) : data(val), next(nullptr), prev(nullptr) {}
    ~Node() {}
};

template<typename T>
class DoublyLinkedList {
    Node<T>* head;
    Node<T>* tail;
public:
    DoublyLinkedList(): head(nullptr), tail(nullptr){}
    ~DoublyLinkedList() {}

    // Funciones principales
    T front() const;
    T back() const;
    void push_front(T val);
    void push_back(T val);
    T pop_front();
    T pop_back();
    void insert(T val, int i);
    void remove(int i);
    T operator [](int i);
    bool empty() const;
    int size() const;
    void clear();
    void reverser();
};

template<typename T>
T DoublyLinkedList<T>::front() const {
    if (empty()) {
        throw runtime_error("Lista vacía: no se puede obtener el primer elemento.");
    }
    return head->data;
}

template<typename T>
T DoublyLinkedList<T>::back() const {
    if (empty()) {
        throw runtime_error("Lista vacía: no se puede obtener el último elemento.");
    }
    return tail->data;
}

template<typename T>
void DoublyLinkedList<T>::push_front(T val) {
    auto* node = new Node<T>(val);
    if (empty()) {
        head = tail = node;
        return;
    }
    node->next = head;
    head->prev = node;
    head = node;
}

template<typename T>
void DoublyLinkedList<T>::push_back(T val) {
    auto* node = new Node<T>(val);
    if (empty()) {
        head = tail = node;
        return;
    }
    node->prev = tail;
    tail->next = node;
    tail = node;
}

template<typename T>
T DoublyLinkedList<T>::pop_front() {
    if (empty()) throw runtime_error("pop_front: Lista vacía");

    Node<T>* node = head;
    T out = node->data;

    if (head == tail) {
        head = tail = nullptr;
    } else {
        head = head->next;
        head->prev = nullptr;
        node->next = nullptr;
    }
    delete node;
    return out;
}

template<typename T>
T DoublyLinkedList<T>::pop_back() {
    if (empty()) throw runtime_error("pop_back: Lista vacía");

    Node<T>* node = tail;
    T out = node->data;

    if (head == tail) {
        head = tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
        node->prev = nullptr;
    }
    delete node;
    return out;
}

template<typename T>
void DoublyLinkedList<T>::insert(T val, int i) {
    if (i < 0) throw out_of_range("Insert: Índice negativo");
    int n = size();
    if (i > n) throw out_of_range("Insert: Índice fuera de rango");

    if (i == 0) { push_front(val); return; }
    if (i == n) { push_back(val);  return; }

    Node<T>* curr = head;
    for (int pos = 0; pos < i; ++pos) curr = curr->next;

    Node<T>* node = new Node<T>(val);
    Node<T>* L = curr->prev;

    node->next = curr;
    node->prev = L;
    L->next = node;
    curr->prev = node;
}

template<typename T>
void DoublyLinkedList<T>::remove(int i) {
    if (i < 0) throw out_of_range("Remove: Índice negativo");
    if (empty()) throw out_of_range("Remove: Lista vacía");

    int n = size();
    if (i >= n) throw out_of_range("Remove: Índice fuera de rango");

    if (i == 0) { (void)pop_front(); return; }
    if (i == n - 1) { (void)pop_back(); return; }

    Node<T>* curr = head;
    for (int pos = 0; pos < i; ++pos) curr = curr->next;

    Node<T>* L = curr->prev;
    Node<T>* R = curr->next;

    L->next = R;
    R->prev = L;

    curr->next = curr->prev = nullptr;
    delete curr;
}

template<typename T>
T DoublyLinkedList<T>::operator[](int i) {
    if (empty()) throw out_of_range("Lista vacía");
    if (i < 0) throw out_of_range("Índice negativo");

    Node<T>* curr = head;
    int pos = 0;
    while (pos != i && curr != nullptr) {
        curr = curr->next;
        pos++;
    }
    if (curr == nullptr) throw out_of_range("Índice fuera de rango");

    return curr->data;
}

template<typename T>
bool DoublyLinkedList<T>::empty() const {
    return (head == nullptr && tail == nullptr);
}

template<typename T>
int DoublyLinkedList<T>::size() const {
    if (empty()) return 0;
    int c = 0;
    auto temp = head;
    while (temp != nullptr) {
        c++;
        temp = temp->next;
    }
    return c;
}

template<typename T>
void DoublyLinkedList<T>::clear() {
    while (head != nullptr) {
        auto temp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
            temp->next = nullptr;
        }
        delete temp;
    }
    tail = nullptr;
}

template<typename T>
void DoublyLinkedList<T>::reverser() {
    if (empty() || head->next == nullptr) {
        return;
    }

    Node<T>* actual = head;
    Node<T>* temp = nullptr;

    while (actual != nullptr) {
        temp = actual->prev;
        actual->prev = actual->next;
        actual->next = temp;
        actual = actual->prev;
    }

    if (temp != nullptr) {
        head = temp->prev;
    }
}

int main() {
    return 0;
}
