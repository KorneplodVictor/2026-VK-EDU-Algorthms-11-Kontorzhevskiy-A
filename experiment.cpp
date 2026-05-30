#include "experiment.h"
#include "tsp_solver.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

BoxMullerGenerator::BoxMullerGenerator() : has_spare_(false), spare_(0.0) {}

double BoxMullerGenerator::Generate() {
  if (has_spare_) {
    has_spare_ = false;
    return spare_;
  }

  double u, v, s;
  do {
    u = (rand() / (static_cast<double>(RAND_MAX))) * 2.0 - 1.0;
    v = (rand() / (static_cast<double>(RAND_MAX))) * 2.0 - 1.0;
    s = u * u + v * v;
  } while (s >= 1.0 || s == 0.0);

  double mul = std::sqrt(-2.0 * std::log(s) / s);
  spare_ = v * mul;
  has_spare_ = true;
  return u * mul; 
}

ExperimentRunner::ExperimentRunner(int min_n, int max_n, int runs_per_n)
    : min_n_(min_n), max_n_(max_n), runs_per_n_(runs_per_n) {}

void ExperimentRunner::RunForN(int n, BoxMullerGenerator& generator) const {
  double sum_quality = 0.0;
  double sum_quality_sq = 0.0;

  for (int run = 0; run < runs_per_n_; ++run) {
    Point* points = new Point[n];
    for (int i = 0; i < n; ++i) {
      points[i] = Point(generator.Generate(), generator.Generate());
    }

    TspSolver solver(points, n);
    double exact_cost = solver.SolveExact();
    double approx_cost = solver.SolveApproximateKruskal();

    double quality = approx_cost / exact_cost;
    sum_quality += quality;
    sum_quality_sq += quality * quality;

    delete[] points;
  }

  double mean = sum_quality / runs_per_n_;
  double variance = (sum_quality_sq / runs_per_n_) - (mean * mean);
  double std_dev = variance > 0.0 ? std::sqrt(variance) : 0.0;

  std::cout << "N = " << n << " | Mean Quality = " << mean 
            << " | Std Deviation = " << std_dev << "\n";
}

void ExperimentRunner::RunAll() const {
  BoxMullerGenerator generator;
  std::cout << "Running TSP Approximation Experiments...\n";
  std::cout << "Approximation Quality = Approx_Cost / Exact_Cost (>= 1.0)\n\n";

  for (int n = min_n_; n <= max_n_; ++n) {
    RunForN(n, generator);
  }
}