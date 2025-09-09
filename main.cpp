#include <iostream>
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
    DoublyLinkedList(Node<T>* head, Node<T>* tail): head(nullptr), tail(nullptr){}
    ~DoublyLinkedList() {}

    // Funciones principales
    T front() const;
    T back() const;
    void push_front(T val);
    void push_back(T val);
    T pop_front();
    T pop_back();
    void insert(T, int i);
    void remove(int i);
    T operator [](int i);
    bool empty() const;
    int size() const;
    void clear();
    void reverser();
};

template<typename T>
bool DoublyLinkedList<T>::empty() const {
    if (head == nullptr && tail == nullptr) {
        return true;
    }
    return false;
}

//revisar en casos de prueba
template<typename T>
int DoublyLinkedList<T> :: size() const {
    if (head == nullptr && tail == nullptr) {
        return 0; // la lista está vacia
    }
    int c = 0;
    auto temp = head;
    while (temp != nullptr) {
        temp = temp->next;
        c++;
    }
    return c;
}

template<typename T>
void DoublyLinkedList<T>::clear() {
    //elimina todos los elementos de la lista
    if (head == nullptr && tail == nullptr) {return;}

    auto temp = head;
    while (temp != nullptr) {
        if (temp == head) {
            //Cuando empiezo borrando la cabeza
            head = head->next;
            temp -> next = nullptr;
            delete temp;
        }
        //cabeza = tail
        if(head == tail) {
            delete temp;
        }
        auto siguiente = head -> next; siguiente->prev = nullptr;
        head = head->next;
        temp -> next = nullptr;
        delete temp;
    }
}

int main(){
    return 0;
}
