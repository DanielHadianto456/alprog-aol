#include <stdio.h>

struct MenuItem {
  char name[100];
  int price;
  int stock;
};

int main()
{
  struct MenuItem items[5] = {
    {
      "Beng-beng",
      10,
      15000
    },
    {
      "Milo",
      6,
      20000
    },
    {
      "Kinder Joy",
      9,
      30000
    },
    {
      "Citato",
      3,
      16000
    },
    {
      "Snickers",
      13,
      25000
    },
  };

  printf("%s\n", items[1].name);

  return 0;
}
