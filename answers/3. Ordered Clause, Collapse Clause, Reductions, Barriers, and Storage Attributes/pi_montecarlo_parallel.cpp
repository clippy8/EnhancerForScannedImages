#include <iostream>
#include <omp.h>

double rnd(unsigned int* seed) {
    *seed = (1140671485 * (*seed) + 12820163) % (1 << 24);
    return ((double)(*seed)) / (1 << 24);
}

int main() {
    int n = 100000000;
    int hits = 0;
    double start_time = omp_get_wtime();

#pragma omp parallel reduction(+:hits)
    {
        unsigned int seed = omp_get_thread_num();
        for (int i = 0; i < n / omp_get_num_threads(); ++i) {
            double x = rnd(&seed);
            double y = rnd(&seed);
            if (x * x + y * y <= 1.0) {
                ++hits;
            }
        }
    }

    double pi = 4.0 * hits / n;
    double run_time = omp_get_wtime() - start_time;

    std::cout << "pi: " << pi << std::endl;
    std::cout << "runtime: " << run_time << " s" << std::endl;
}
