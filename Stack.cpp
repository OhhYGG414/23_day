#include <iostream>
#include <stdexcept>

template <typename T>
class Stack {
private:
    T* data;
    size_t size_;
    size_t capacity_;

    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
    }

public:

    Stack() : data(nullptr), size_(0), capacity_(0) {}

    ~Stack() {
        delete[] data;
    }

    Stack(const Stack& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data[i] = other.data[i];
            }
        }
        else {
            data = nullptr;
        }
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            delete[] data;

            size_ = other.size_;
            capacity_ = other.capacity_;

            if (capacity_ > 0) {
                data = new T[capacity_];
                for (size_t i = 0; i < size_; ++i) {
                    data[i] = other.data[i];
                }
            }
            else {
                data = nullptr;
            }
        }
        return *this;
    }

    void push(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data[size_++] = value;
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("Stack is empty");
        }
        --size_; 
    }

    T& top() {
        if (empty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data[size_ - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("Stack is empty");
        }
        return data[size_ - 1];
    }

    bool empty() const {
        return size_ == 0;
    }

    size_t size() const {
        return size_;
    }
};

int main() {
    Stack<int> stack;

    std::cout << "Pushing: 10, 20, 30\n";
    stack.push(10);
    stack.push(20);
    stack.push(30);

    std::cout << "Top element is: " << stack.top() << "\n";
    std::cout << "Stack size is: " << stack.size() << "\n\n";

    std::cout << "Popping elements...\n";
    while (!stack.empty()) {
        std::cout << "Popped: " << stack.top() << "\n";
        stack.pop();
    }

    // Проверка защиты от ошибок
    try {
        stack.pop(); // Ожидаем исключение, так как стек пуст
    }
    catch (const std::exception& e) {
        std::cout << "\nException caught: " << e.what() << "\n";
    }

    return 0;
}