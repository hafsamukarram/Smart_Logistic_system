#ifndef QUICKSORT_HPP
#define QUICKSORT_HPP

template <typename T, typename Comparator>
class QuickSort {
private:
    static void swap(T& a, T& b) {
        T temp = a;
        a = b;
        b = temp;
    }

    static int partition(T* arr, int low, int high, Comparator comp) {
        T pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; ++j) {
            if (comp(arr[j], pivot)) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }

    static void sortRecursive(T* arr, int low, int high, Comparator comp) {
        if (low < high) {
            int pi = partition(arr, low, high, comp);
            sortRecursive(arr, low, pi - 1, comp);
            sortRecursive(arr, pi + 1, high, comp);
        }
    }

public:
    static void sort(T* arr, int count, Comparator comp) {
        if (arr && count > 1) {
            sortRecursive(arr, 0, count - 1, comp);
        }
    }
};

#endif