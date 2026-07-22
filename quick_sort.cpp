#include <iostream>
#include <vector>
#include <utility> // Для std::swap

// Вспомогательная функция разбиения массива (Hoare Partition) - БЕЗ do-while
template <typename T>
int partition(T* arr, int low, int high) {
    // Выбираем центральный элемент как опорный
    T pivot = arr[low + (high - low) / 2];

    // Ставим указатели ровно на границы
    int i = low;
    int j = high;

    while (true) {
        // Двигаем левый указатель вправо, пока элементы строго меньше pivot
        while (arr[i] < pivot) {
            ++i;
        }

        // Двигаем правый указатель влево, пока элементы строго больше pivot
        while (arr[j] > pivot) {
            --j;
        }

        // Если указатели пересеклись или сошлись на одном элементе, разбиение окончено
        if (i >= j) {
            return j;
        }

        // Меняем элементы местами
        std::swap(arr[i], arr[j]);

        // ОБЯЗАТЕЛЬНЫЙ ШАГ: принудительно сдвигаем указатели после обмена.
        // Без этого шага, если arr[i] == pivot и arr[j] == pivot, 
        // внутренние циклы while не сдвинутся, и мы получим бесконечный цикл.
        ++i;
        --j;
    }
}

// Рекурсивная функция сортировки
template <typename T>
void quick_sort_impl(T* arr, int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        quick_sort_impl(arr, low, p);
        quick_sort_impl(arr, p + 1, high);
    }
}

// Главная функция-обертка
template <typename T>
void quick_sort(T* arr, size_t size) {
    if (size > 1) {
        quick_sort_impl(arr, 0, static_cast<int>(size - 1));
    }
}

// Обертка для std::vector
template <typename T>
void quick_sort(std::vector<T>& vec) {
    if (!vec.empty()) {
        quick_sort(vec.data(), vec.size());
    }
}

template <typename T>
void print_array(const T* arr, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

int main() {
    std::vector<int> vec = { 10, 7, 8, 9, 1, 5, 2, 4, 3, 6 };
    std::cout << "Original vector: ";
    print_array(vec.data(), vec.size());

    quick_sort(vec);

    std::cout << "Sorted vector:   ";
    print_array(vec.data(), vec.size());

    return 0;
}