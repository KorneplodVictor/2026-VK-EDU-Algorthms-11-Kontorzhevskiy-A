#ifndef DSU_H_
#define DSU_H_

// Класс Системы Непересекающихся Множеств.
class Dsu {
 public:
  explicit Dsu(int size);
  ~Dsu();

  // Правило трёх: конструктор копирования и оператор присваивания
  Dsu(const Dsu& other);
  Dsu& operator=(const Dsu& other);

  // Найти корень множества с эвристикой сжатия пути
  int Find(int i);
  
  // Объединить два множества с эвристикой рангов
  void Union(int i, int j);

 private:
  int size_;
  int* parent_;
  int* rank_;
};

#endif  