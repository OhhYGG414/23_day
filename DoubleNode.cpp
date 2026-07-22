#include <iostream>
#include <stdexcept>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev; 
        Node* next; 

        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

public:
   
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    DoublyLinkedList(const DoublyLinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
        Node* current = other.head_;
        while (current != nullptr) {
            push_back(current->data);
            current = current->next;
        }
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            clear(); 

            Node* current = other.head_;
            while (current != nullptr) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value);

        if (empty()) {
            head_ = tail_ = newNode;
        }
        else {
            newNode->prev = tail_;
            tail_->next = newNode; 
            tail_ = newNode;       
        }
        ++size_;
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);

        if (empty()) {
            head_ = tail_ = newNode;
        }
        else {
            newNode->next = head_; 
            head_->prev = newNode; 
            head_ = newNode;       
        }
        ++size_;
    }

    void pop_back() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }

        Node* temp = tail_;

        if (head_ == tail_) {

            head_ = tail_ = nullptr;
        }
        else {
            tail_ = tail_->prev;    
            tail_->next = nullptr;  
        }

        delete temp; 
        --size_;
    }

    void pop_front() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }

        Node* temp = head_;

        if (head_ == tail_) {
           
            head_ = tail_ = nullptr;
        }
        else {
            head_ = head_->next;    
            head_->prev = nullptr;  
        }

        delete temp;
        --size_;
    }

    T& front() {
        if (empty()) throw std::out_of_range("List is empty");
        return head_->data;
    }

    T& back() {
        if (empty()) throw std::out_of_range("List is empty");
        return tail_->data;
    }

    void clear() {
        Node* current = head_;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    void print_forward() const {
        Node* current = head_;
        std::cout << "Forward: ";
        while (current != nullptr) {
            std::cout << current->data << " <-> ";
            current = current->next;
        }
        std::cout << "nullptr\n";
    }

    void print_reverse() const {
        Node* current = tail_;
        std::cout << "Reverse: ";
        while (current != nullptr) {
            std::cout << current->data << " <-> ";
            current = current->prev;
        }
        std::cout << "nullptr\n";
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
};

int main() {
    DoublyLinkedList<int> list;

    std::cout << "Pushing elements \n";
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.push_back(30);

    list.print_forward();
    list.print_reverse(); 
    std::cout << "Size: " << list.size() << "\n\n";

    std::cout << "Popping front and back \n";
    list.pop_front(); 
    list.pop_back();  

    list.print_forward();

    std::cout << "\nFront: " << list.front() << "\n";
    std::cout << "Back:  " << list.back() << "\n";

    return 0;
}