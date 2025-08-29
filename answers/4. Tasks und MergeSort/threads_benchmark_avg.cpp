#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>
#include <parallel/algorithm>
#include <numeric> // für std::accumulate

inline int64_t average(int64_t a, int64_t b) {
    return (a & b) + ((a ^ b) >> 1);
}

inline int64_t partition(int64_t *arr, int64_t left, int64_t right, int64_t pivot, int64_t &smallest, int64_t &biggest) {
    int64_t *left_ptr = &arr[left];
    int64_t *right_ptr = &arr[right];
    while (left_ptr < right_ptr) {
        smallest = (*left_ptr < smallest) ? *left_ptr : smallest;
        biggest = (*left_ptr > biggest) ? *left_ptr : biggest;
        if (*left_ptr > pivot) {
            --right_ptr;
            std::swap(*left_ptr, *right_ptr);
        } else {
            ++left_ptr;
        }
    }
    return left_ptr - arr;
}

inline void insertion_sort(int64_t *arr, int64_t left, int64_t right) {
    for (int64_t i = left + 1; i <= right; i++) {
        int64_t key = arr[i];
        int64_t j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void qs_core(int64_t *arr, int64_t left, int64_t right, const int64_t pivot) {
    if (right - left < 32) {
        insertion_sort(arr, left, right);
        return;
    }

    int64_t smallest = std::numeric_limits<int64_t>::max();
    int64_t biggest = std::numeric_limits<int64_t>::min();
    int64_t bound = partition(arr, left, right + 1, pivot, smallest, biggest);

    if (smallest == biggest) return;

#pragma omp task final(bound - left < 10000)
    qs_core(arr, left, bound - 1, average(smallest, pivot));
    qs_core(arr, bound, right, average(pivot, biggest));
}

void min_max_quicksort(int64_t *arr, int64_t n, int num_threads = omp_get_max_threads()) {
#pragma omp parallel num_threads(num_threads)
#pragma omp single nowait
    qs_core(arr, 0, n - 1, n > 0 ? arr[average(0, n - 1)] : 0);
}

class Xoroshiro128Plus {
    uint64_t state[2]{};

    static inline uint64_t rotl(const uint64_t x, int k) {
        return (x << k) | (x >> (64 - k));
    }

public:
    explicit Xoroshiro128Plus(uint64_t seed = 0) {
        state[0] = (12345678901234567 + seed) | 0x9180908190908181ULL;
        state[1] = (98765432109876543 + seed) | 0x4193193190909090ULL;
        for (int i = 0; i < 10; ++i) { operator()(); }
    }

    uint64_t operator()() {
        const uint64_t s0 = state[0];
        uint64_t s1 = state[1];
        const uint64_t result = s0 + s1;

        s1 ^= s0;
        state[0] = rotl(s0, 24) ^ s1 ^ (s1 << 16);
        state[1] = rotl(s1, 37);
        return result;
    }
};

int main() {
    const int64_t SIZE = 10'000'000;
    const int REPEATS = 10;

    std::cout << "#Threads\tMinMaxQS\tGNU_Parallel\tSpeedup_MinMax\tSpeedup_GNU\n";

    for (int num_threads = 1; num_threads <= 16; ++num_threads) {
        std::vector<double> times_std(REPEATS), times_minmax(REPEATS), times_gnu(REPEATS);

        for (int run = 0; run < REPEATS; ++run) {
            uint64_t seed = 42 + run;
            Xoroshiro128Plus generator(seed);

            std::vector<int64_t> data(SIZE);
            for (int64_t i = 0; i < SIZE; ++i)
                data[i] = generator();

            std::vector<int64_t> data_copy = data;
            std::vector<int64_t> data_copy_parallel = data;

            // std::sort
            double start = omp_get_wtime();
            std::sort(data.begin(), data.end());
            double end = omp_get_wtime();
            times_std[run] = end - start;

            // min_max_quicksort
            omp_set_num_threads(num_threads);
            start = omp_get_wtime();
            min_max_quicksort(data_copy.data(), SIZE, num_threads);
            end = omp_get_wtime();
            times_minmax[run] = end - start;

            // gnu_parallel::sort
            omp_set_num_threads(num_threads);
            start = omp_get_wtime();
            __gnu_parallel::sort(data_copy_parallel.begin(), data_copy_parallel.end());
            end = omp_get_wtime();
            times_gnu[run] = end - start;
        }

        // Mittelwerte berechnen
        double avg_std = std::accumulate(times_std.begin(), times_std.end(), 0.0) / REPEATS;
        double avg_minmax = std::accumulate(times_minmax.begin(), times_minmax.end(), 0.0) / REPEATS;
        double avg_gnu = std::accumulate(times_gnu.begin(), times_gnu.end(), 0.0) / REPEATS;

        std::cout << num_threads << "\t"
                  << avg_minmax << "\t"
                  << avg_gnu << "\t"
                  << avg_std / avg_minmax << "\t"
                  << avg_std / avg_gnu << "\n";
    }

    return 0;
}
