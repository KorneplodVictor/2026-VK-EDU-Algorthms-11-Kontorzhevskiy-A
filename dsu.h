#ifndef DSU_H_
#define DSU_H_

// Класс Системы Непересекающихся Множеств 
class Dsu {
 public:
  explicit Dsu(int size);
  ~Dsu();

  Dsu(const Dsu& other);
  Dsu& operator=(const Dsu& other);

  int Find(int u);
  
  void Union(int u, int v);

 private:
  int size_;
  int* parent_;
  int* rank_;
};

#endif  