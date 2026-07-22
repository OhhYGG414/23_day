#include <iostream>
#include <stdexcept>

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size_;

public:
    
    SinglyLinkedList() : head(nullptr), tail(nullptr), size_(0) {}

    ~SinglyLinkedList() {
        clear();
    }

    SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr), tail(nullptr), size_(0) {
        Node* current = other.head;
        while (current != nullptr) {
            push_back(current->data);
            current = current->next;
        }
    }

    SinglyLinkedList& operator=(const SinglyLinkedList& other)
    {
        if (this != &other) {
            clear(); 

            Node* current = other.head;
            while (current != nullptr) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    T* find(const T& value) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == value) {
                return &(current->data); 
            }
            current = current->next;
        }
        return nullptr;
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;

        if (tail == nullptr) {
            tail = head; 
        }
        ++size_;
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        ++size_;
    }

    void pop_front() {
        if (head == nullptr) {
            throw std::out_of_range("List is empty");
        }

        Node* temp = head;
        head = head->next;
        delete temp;

        if (head == nullptr) {
            tail = nullptr; 
        }
        --size_;
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        size_ = 0;
    }

    void print() const {
        Node* current = head;
        while (current != nullptr) {
            std::cout << current->data << " -> ";
            current = current->next;
        }
        std::cout << "nullptr\n";
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
};

int main() {
    SinglyLinkedList<int> list;

    std::cout << "Pushing elements \n";
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.push_back(30);

    list.print();
    std::cout << "Size: " << list.size() << "\n\n";

    int* found = list.find(20);
    if (found != nullptr) {
        std::cout << "Found: " << *found << "\n";
        *found = 42;
    }
    else {
        std::cout << "Not found\n";
    }

    list.print(); 

    std::cout << "Popping front element \n";
    list.pop_front();
    list.print();
    std::cout << "Size: " << list.size() << "\n\n";

    std::cout << "Testing copy constructor\n";
    SinglyLinkedList<int> copiedList = list;
    list.pop_front(); 

    std::cout << "Original list: ";
    list.print();
    std::cout << "Copied list: ";
    copiedList.print();

    return 0;
}