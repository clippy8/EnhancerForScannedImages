#include <iostream>
#include <omp.h>
#include <random>

int main() {
  int n = 100000000;
  int total_hits = 0;
  auto start_time = omp_get_wtime();

#pragma omp parallel
  {
    // Jeder Thread bekommt seinen eigenen Generator
    unsigned int seed = omp_get_thread_num();
    std::default_random_engine re(seed);
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    int hits_local = 0;

    // Worksharing: Jeder Thread übernimmt einen Teil der Schleife
#pragma omp for
    for (int i = 0; i < n; ++i) {
      auto x = dist(re);
      auto y = dist(re);
      if (x * x + y * y <= 1.0) {
        ++hits_local;
      }
    }

    // Sicheres Updaten der Gesamtanzahl mit atomarer Operation
#pragma omp atomic
    total_hits += hits_local;
  }

  double pi = 4.0 * total_hits / n;
  double run_time = omp_get_wtime() - start_time;

  std::cout << "pi: " << pi << "\n";
  std::cout << "runtime: " << run_time << " s\n";
}