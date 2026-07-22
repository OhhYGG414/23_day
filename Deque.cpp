#include <iostream>
#include <stdexcept>

template <typename T>
class Deque {
private:
    T* data;
    size_t capacity_;
    size_t size_;
    size_t head_; 

    void resize(size_t new_capacity) {
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data[(head_ + i) % capacity_];
        }
        delete[] data;
        data = new_data;
        capacity_ = new_capacity;
        head_ = 0; 
    }

public:
    Deque() : data(nullptr), capacity_(0), size_(0), head_(0) {}

    ~Deque() {
        delete[] data;
    }

    Deque(const Deque& other)
        : capacity_(other.capacity_), size_(other.size_), head_(0) {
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

    Deque& operator=(const Deque& other) {
        if (this != &other) {
            delete[] data;

            capacity_ = other.capacity_;
            size_ = other.size_;
            head_ = 0;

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

    void push_back(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        size_t tail_ = (head_ + size_) % capacity_;
        data[tail_] = value;
        ++size_;
    }

    void push_front(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        head_ = (head_ == 0) ? capacity_ - 1 : head_ - 1;
        data[head_] = value;
        ++size_;
    }

    void pop_back() {
        if (empty()) {
            throw std::out_of_range("Deque is empty");
        }
        --size_; 
    }

    void pop_front() {
        if (empty()) {
            throw std::out_of_range("Deque is empty");
        }
        head_ = (head_ + 1) % capacity_;
        --size_;
    }

    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[(head_ + index) % capacity_];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[(head_ + index) % capacity_];
    }

    T& front() {
        if (empty()) throw std::out_of_range("Deque is empty");
        return data[head_];
    }

    T& back() {
        if (empty()) throw std::out_of_range("Deque is empty");
        return data[(head_ + size_ - 1) % capacity_];
    }

    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }
};

int main() {
    Deque<int> dq;

    std::cout << "Pushing elements\n";
    dq.push_back(10);  
    dq.push_front(20); 
    dq.push_back(30);  
    dq.push_front(40); 

    std::cout << "Deque size: " << dq.size() << "\n";
    std::cout << "Elements via operator[]: ";
    for (size_t i = 0; i < dq.size(); ++i) {
        std::cout << dq[i] << " ";
    }
    std::cout << "\n\n";

    std::cout << "Popping front and back...\n";
    dq.pop_front(); 
    dq.pop_back();  

    std::cout << "Front element: " << dq.front() << "\n"; 
    std::cout << "Back element: " << dq.back() << "\n";   

    return 0;
}