#ifndef EXPERIMENT_H_
#define EXPERIMENT_H_

#include "point.h"

// Класс для генерации точек с нормальным распределением 
class BoxMullerGenerator {
 public:
  BoxMullerGenerator();
  double Generate();

 private:
  bool has_spare_;
  double spare_;
};

// Класс для автоматизации экспериментов
class ExperimentRunner {
 public:
  ExperimentRunner(int min_n, int max_n, int runs_per_n);
  void RunAll() const;

 private:
  int min_n_;
  int max_n_;
  int runs_per_n_;

  void RunForN(int n, BoxMullerGenerator& generator) const;
};

#endif  