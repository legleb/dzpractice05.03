#include <iostream>
#include <cstddef>

template< class T >
T* merge(const T* const* a, size_t sa, size_t* sai, T* c)
{
  size_t count = 0;
  for (size_t i = 0; i < sa; ++i)
  {
    count += sai[i];
  }
  while (count > 0)
  {
    size_t ind_max = 0;
    while (ind_max < sa && sai[ind_max] == 0)
    {
      ++ind_max;
    }
    T max_t;
    try {
      max_t = a[ind_max][sai[ind_max] - 1];
    }
    catch (...) {
      std::cerr << "Exception in constructor\n";
      throw;
    }
    for (size_t i = ind_max + 1; i < sa; ++i)
    {
      try {
        if (sai[i] > 0 && max_t < a[i][sai[i] - 1])
        {
          max_t = a[i][sai[i] - 1];
          ind_max = i;
        }
      }
      catch (...) {
        std::cerr << "Failed\n";
        throw;
      }
    }
    try {
      c[count - 1] = max_t;
    }
    catch (...) {
      std::cerr << "Exception in operator copy\n";
      throw;
    }
    --count;
    --sai[ind_max];
  }
  return c + count;
}

int main()
{
  try {
  int* arr0 = new int[3]{50, 105, 401};
  int* arr1 = new int[3]{50, 102, 402};
  int* arr2 = new int[3]{5, 201, 1001};
  const int* a[] = {arr0, arr1, arr2};

  size_t sai[] = {3, 3, 3};
  size_t sa = 3;
  int* c = new int[9];

  merge(a, sa, sai, c);
  for (size_t i = 0; i < 9; ++i)
  {
    std::cout << c[i] << " ";
  }
  std::cout << '\n';
  delete[] arr0;
  delete[] arr1;
  delete[] arr2;
  delete[] c;
  }
  catch (...) {
    std::cerr << "Error!\n";
    return 1;
  }
  return 0;
}
