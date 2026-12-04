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

  // char mainLoopChoice;

  // do {
  //   printf("Selamat Datang di Smart Vending Machine!\nSilahkan pilih opsi-opsi berikut:\n");
  //   printf("1. Beli Barang\n2. Restock Barang\n3. Keluar\n");    
  //
  //   scanf("%c", &mainLoopChoice);
  //   while(getchar() != '\n');
  //
  //   switch (mainLoopChoice) {
  //     case '1': 
  //       {
  //         printf("foo1");
  //         break;
  //       }
  //     case '2':
  //       {
  //         printf("foo2");
  //         break;
  //       }
  //   };
  // } while (mainLoopChoice != '3');

  return 0;
}
