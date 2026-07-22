#include <iostream>
#include <stdexcept>

template <typename T>
class DynamicArray
{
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
    
    DynamicArray() : data(nullptr), size_(0), capacity_(0) {}

    
    DynamicArray(const DynamicArray& other) : size_(other.size_), capacity_(other.capacity_) {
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

    
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) { // «ащита от самоприсваивани€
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

    
    ~DynamicArray() {
        delete[] data;
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data[size_++] = value;
    }

    void pop_back() {
        if (size_ == 0) {
            throw std::out_of_range("Array is empty");
        }
        --size_;
    }

    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void clear() {
        size_ = 0;
    }
};

int main() {
    DynamicArray<int> arr;

    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);

    std::cout << "Size: " << arr.size() << '\n';     
    std::cout << "arr[1] = " << arr[1] << '\n';      

    arr.pop_back();
    std::cout << "After pop, size: " << arr.size() << '\n'; 

    DynamicArray<int> arr2 = arr;
    arr2.push_back(99);
    std::cout << "arr2[2] = " << arr2[2] << '\n';    
    std::cout << "arr[2] не существует, arr.size() = " << arr.size() << '\n'; 

    return 0;
}