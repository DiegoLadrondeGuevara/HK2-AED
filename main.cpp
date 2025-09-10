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
    void insert(T, int i);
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
        throw runtime_error("Lista vacia: no se puede obtener el primer elemento.");
    }
    return head->data;
}

template<typename T>
T DoublyLinkedList<T>::back() const {
    if (empty()) {
        throw runtime_error("Lista vacía, no hay elemento final");
    }
    return tail->data;
}

template<typename T>
void DoublyLinkedList<T>::push_front(T val) {
    auto* node = new Node<T>(val);
    if (empty()) {
        head = node;
        tail = node;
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
        head = node;
        tail = node;
        return;
    }
    node->prev = tail;
    tail->next = node;
    tail = node;
}

template<typename T>
T DoublyLinkedList<T>:: operator[] (int i) {
    if (empty()) {
        throw out_of_range("Lista vacía");
    }
    if (i<0) {
        throw out_of_range("El indice no puede ser negativo");
    }
    Node<T>* curr = head;
    int pos = 0;
    while (pos != i && curr->next !=nullptr) {
        curr = curr->next;
        pos++;
    }
    if (curr==nullptr) {
        throw out_of_range("Índice fuera de rango");
    }
    return curr->data;
}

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

template<typename T>
void DoublyLinkedList<T>::reverser() {
    //Si la lista está vacía o tiene solo un nodo
    if (head == nullptr || head->next == nullptr) {
        return;
    }

    Node<T>* current = head;
    Node<T>* temp = nullptr;

    //Recorre la lista y cambia los punteros prev y next
    while (current != nullptr) {
        //Intercambiar los punteros
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;

        current = current->prev;
    }

    // Al final, el último nodo se convierte en el nuevo head
    if (temp != nullptr) {
        head = temp->prev;
    }
}


int main(){

    return 0;
}
