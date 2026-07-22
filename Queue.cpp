#include <iostream>
#include <stdexcept>

template <typename T>
class Queue {
private:
    T* data;
    size_t capacity_;
    size_t size_;
    size_t head_; 
    size_t tail_; 

    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];

        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[(head_ + i) % capacity_];
        }

        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
        head_ = 0;
        tail_ = size_; 
    }

public:
    Queue() : data(nullptr), capacity_(0), size_(0), head_(0), tail_(0) {}

    ~Queue() {
        delete[] data;
    }

    Queue(const Queue& other)
        : capacity_(other.capacity_), size_(other.size_), head_(0), tail_(other.size_) {
        if (capacity_ > 0) {
            data = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data[i] = other.data[(other.head_ + i) % other.capacity_];
            }
        }
        else {
            data = nullptr;
        }
    }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            delete[] data;

            capacity_ = other.capacity_;
            size_ = other.size_;
            head_ = 0;
            tail_ = size_;

            if (capacity_ > 0) {
                data = new T[capacity_];
                for (size_t i = 0; i < size_; ++i) {
                    data[i] = other.data[(other.head_ + i) % other.capacity_];
                }
            }
            else {
                data = nullptr;
            }
        }
        return *this;
    }

    Queue(Queue&& other) noexcept
        : data(other.data), capacity_(other.capacity_), size_(other.size_), head_(other.head_), tail_(other.tail_) {
        other.data = nullptr;
        other.capacity_ = 0;
        other.size_ = 0;
        other.head_ = 0;
        other.tail_ = 0;
    }

    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = other.data;
            capacity_ = other.capacity_;
            size_ = other.size_;
            head_ = other.head_;
            tail_ = other.tail_;

            other.data = nullptr;
            other.capacity_ = 0;
            other.size_ = 0;
            other.head_ = 0;
            other.tail_ = 0;
        }
        return *this;
    }

    void push(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        data[tail_] = value;
        tail_ = (tail_ + 1) % capacity_; 
        ++size_;
    }

    void pop() {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }

        head_ = (head_ + 1) % capacity_; 
        --size_;
    }

    T& front() {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }
        return data[head_];
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }
        return data[head_];
    }

    T& back() {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }

        size_t prev_tail = (tail_ == 0) ? capacity_ - 1 : tail_ - 1;
        return data[prev_tail];
    }

    const T& back() const {
        if (empty()) {
            throw std::out_of_range("Queue is empty");
        }
        size_t prev_tail = (tail_ == 0) ? capacity_ - 1 : tail_ - 1;
        return data[prev_tail];
    }

    bool empty() const {
        return size_ == 0;
    }

    size_t size() const {
        return size_;
    }
};

int main() {
    Queue<int> q;

    std::cout << "Pushing: 10, 20, 30\n";
    q.push(10);
    q.push(20);
    q.push(30);

    std::cout << "Front element: " << q.front() << "\n";
    std::cout << "Back element: " << q.back() << "\n";
    std::cout << "Queue size: " << q.size() << "\n\n";

    std::cout << "Popping one element\n";
    q.pop(); // Удаляем 10

    std::cout << "Pushing: 40\n";
    q.push(40); 

    std::cout << "Remaining elements:\n";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << "\n";

    return 0;
}