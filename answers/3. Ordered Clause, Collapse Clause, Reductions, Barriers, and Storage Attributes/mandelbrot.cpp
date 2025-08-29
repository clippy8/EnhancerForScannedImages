#include <complex>
#include <fstream>
#include <iostream>
#include <omp.h>
#include <vector>

using namespace std;

constexpr int width = 4000;
constexpr int height = width;

int compute_pixel(int x, int y) {
  complex<double> point(2.0 * x / width - 1.5, 2.0 * y / height - 1.0);
  complex<double> z(0, 0);
  constexpr int iterations = 100;
  int nb_iter = 0;
  while (abs(z) < 2 && nb_iter < iterations) {
    z = z * z + point;
    nb_iter++;
  }
  return (255 * nb_iter) / iterations;
}

int main() {
  const string image_name = "mandelbrot_optimized.pgm";
  remove(image_name.c_str());

  const double start = omp_get_wtime();

  // vorberechneter Bildpuffer
  vector<vector<int>> pixels(height, vector<int>(width));

  // parallele Berechnung
#pragma omp parallel for collapse(2)
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      pixels[i][j] = compute_pixel(j, i);
    }
  }

  // Bild schreiben
  ofstream image(image_name);
  if (image.is_open()) {
    image << "P2\n" << width << " " << height << "\n255\n";
    for (int i = 0; i < height; i++) {
      for (int j = 0; j < width; j++) {
        image << pixels[i][j] << "\n";
      }
    }
    image.close();
  } else {
    cout << "Could not open the file!";
  }

  cout << "Runtime: " << omp_get_wtime() - start << " seconds" << endl;
  return 0;
}
