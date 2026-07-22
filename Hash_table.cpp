#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <functional> 

std::string normalize(const std::string& word) {
    std::string result;
    result.reserve(word.size());
    for (unsigned char ch : word) {
        if (std::isalnum(ch)) {
            result += std::tolower(ch);
        }
    }
    return result;
}

template <class Key, class Value>
class HashMap {
private:
    static constexpr size_t minbucksize = 8;

    struct Node {
        Key k;
        Value v;
        Node* next;
        size_t hash;

        Node(Key k_, Value v_, Node* next_, size_t hash_)
            : k(k_), v(v_), next(next_), hash(hash_) {
        }
    };

    std::vector<Node*> buckets;
    size_t cur_cap;
    size_t size_;
    double max_load_factor = 0.75;

    void resize(size_t new_cap) {
        if (new_cap < minbucksize) {
            new_cap = minbucksize;
        }

        std::vector<Node*> new_buckets(new_cap, nullptr);

        for (Node* head : buckets) {
            Node* current = head;
            while (current != nullptr) {
                Node* nextNode = current->next;

                size_t new_index = current->hash % new_cap;

                current->next = new_buckets[new_index];
                new_buckets[new_index] = current;

                current = nextNode;
            }
        }

        buckets = std::move(new_buckets);
        cur_cap = new_cap;
    }

public:
    HashMap(size_t init_size = minbucksize) : size_(0) {
        cur_cap = std::max(init_size, minbucksize);
        buckets.resize(cur_cap, nullptr);
    }

    ~HashMap() {
        for (size_t i = 0; i < cur_cap; ++i) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* next = current->next;
                delete current;
                current = next;
            }
        }
    }

    void insert(const Key& key, const Value& value) {
        size_t hash_val = std::hash<Key>{}(key);
        size_t index = hash_val % cur_cap;

        Node* current = buckets[index];

        while (current != nullptr) {
            if (current->k == key) {
                current->v = value;
                return;
            }
            current = current->next;
        }

        if (static_cast<double>(size_ + 1) / cur_cap > max_load_factor) {
            resize(cur_cap * 2);
            index = hash_val % cur_cap;
        }

        buckets[index] = new Node(key, value, buckets[index], hash_val);
        ++size_;
    }

    Value* find(const Key& key) {
        size_t hash_val = std::hash<Key>{}(key);
        size_t index = hash_val % cur_cap;

        Node* current = buckets[index];
        while (current != nullptr) {
            if (current->k == key) {
                return &(current->v);
            }
            current = current->next;
        }
        return nullptr;
    }

    bool remove(const Key& k) {
        size_t hash_val = std::hash<Key>{}(k);
        size_t ind = hash_val % cur_cap;

        Node* current = buckets[ind];
        Node* prev = nullptr;

        while (current != nullptr) {
            if (current->k == k) {
                if (prev == nullptr) {
                    buckets[ind] = current->next;
                }
                else {
                    prev->next = current->next;
                }
                delete current;
                --size_;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    Value& operator[](const Key& key) {
        Value* val = find(key);
        if (val != nullptr) {
            return *val;
        }
        insert(key, Value{});
        return *find(key);
    }

    template <typename Func>
    void for_each(Func&& func) const {
        for (size_t i = 0; i < cur_cap; ++i) {
            Node* current = buckets[i];
            while (current != nullptr) {
                func(current->k, current->v);
                current = current->next;
            }
        }
    }
};

int main() {
    HashMap<std::string, int> dict;

    std::string str = "hello my dear world my hello my";
    std::istringstream iss(str);
    std::string word;

    while (iss >> word) {
        std::string clean_word = normalize(word);
        if (!clean_word.empty()) {
            ++dict[clean_word];
        }
    }

    dict.for_each([](const std::string& key, int value) {
        std::cout << key << " " << value << "\n";
        });

    return 0;
}