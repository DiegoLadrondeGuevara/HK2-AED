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

template<typename T>
int DoublyLinkedList<T> :: size() const {
    if (empty()) {
        return 0; // la lista está vacia
    }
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
    //Elimina todos los elementos de la lista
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
    //Si la lista está vacia o tiene solo un nodo
    if (empty()|| head->next == nullptr) {
        return;
    }

    Node<T>* actual = head;
    Node<T>* temp = nullptr;

    //Recorre la lista y cambia los punteros prev y next
    while (actual != nullptr) {
        //Intercambiar los punteros
        temp = actual->prev;
        actual->prev = actual->next;
        actual->next = temp;

        actual = actual->prev;
    }

    //Al final el ultimo nodo se convierte en el nuevo head
    if (temp != nullptr) {
        head = temp->prev;
    }
}

template<typename T>
T DoublyLinkedList<T>::pop_front() {
    //!Error si está vacía
    if (empty()) throw runtime_error("pop_front: Lista vacia");

    Node<T>* node = head;
    T out = node->data;
    if (head == tail) {
        //*Solo un elemento
        head = tail = nullptr;
    } else {
        //*Adelantar head y limpiar enlaces
        head = head->next;
        head->prev = nullptr;
        node->next = nullptr;
    }
    delete node;
    return out;
}

template<typename T>
T DoublyLinkedList<T>::pop_back() {
    //!Error si está vacía
    if (empty()) throw runtime_error("pop_back: Lista vacia");

    Node<T>* node = tail;
    T out = node->data;

    if (head == tail) {
        //*Solo un elemento
        head = tail = nullptr;
    } else {
        //*Retroceder tail y limpiar enlaces
        tail = tail->prev;
        tail->next = nullptr;
        node->prev = nullptr;
    }
    delete node;
    return out;
}

template<typename T>
void DoublyLinkedList<T>::insert(T val, int i) {
    if (i < 0) throw out_of_range("Insert: Indice negativo");
    int n = size();
    if (i > n) throw out_of_range("Insert: Indice fuera de rango");

    if (i == 0) { push_front(val); return; }
    if (i == n) { push_back(val);  return; }

    //*Buscar el nodo en la posición i
    Node<T>* curr = head;
    for (int pos = 0; pos < i; ++pos) curr = curr->next;

    //*Insertar antes de curr
    Node<T>* node = new Node<T>(val);
    Node<T>* L = curr->prev;

    node->next = curr;
    node->prev = L;
    L->next    = node;
    curr->prev = node;
}

template<typename T>
void DoublyLinkedList<T>::remove(int i) {
    // ? Elimina el nodo en índice i (0-based).
    if (i < 0) throw out_of_range("remove: Indice negativo");
    if (empty()) throw out_of_range("remove: Lista vacia");

    int n = size();
    if (i >= n) throw out_of_range("remove: Indice fuera de rango");

    if (i == 0) { (void)pop_front(); return; }
    if (i == n - 1) { (void)pop_back(); return; }

    //*Buscar el nodo a eliminar
    Node<T>* curr = head;
    for (int pos = 0; pos < i; ++pos) curr = curr->next;

    //*Desenlazar y liberar
    Node<T>* L = curr->prev;
    Node<T>* R = curr->next;

    L->next = R;
    R->prev = L;

    curr->next = curr->prev = nullptr;
    delete curr;
}


int main(){

    return 0;
}
