#include <stdio.h>
#include <string.h>

struct MenuItem {
  char name[100];
  int price;
  short int stock;
};

void sortMenuItems(struct MenuItem *pMenuItem, short int arrayLength);
void printMenuItems(struct MenuItem *pMenuItem, short int arrayLength);
void searchMenuItem(struct MenuItem *pMenuItem, short int arrayLength);

int main()
{
  char mainLoopChoice;

  struct MenuItem items[5] = {
    {
      "Beng-beng",
      15000,
      10
    },
    {
      "Milo",
      20000,
      6
    },
    {
      "Kinder Joy",
      30000,
      9
    },
    {
      "Citato",
      16000,
      3
    },
    {
      "Snickers",
      25000,
      13
    },
  };

  short int arrayLength = sizeof(items) / sizeof(struct MenuItem);

  do {
    printf("Selamat Datang di Smart Vending Machine!\nSilahkan pilih opsi-opsi berikut:\n");
    printf("1. Beli Barang\n2. Restock Barang\n3. Keluar\n");    

    scanf("%c", &mainLoopChoice);
    while(getchar() != '\n');

    switch (mainLoopChoice) {
      case '1': 
        {
          // printf("foo1");
          searchMenuItem(items, arrayLength);

          break;
        }
      case '2':
        {
          printf("foo2");
          break;
        }
    };
  } while (mainLoopChoice != '3');

  return 0;
}

void sortMenuItems(struct MenuItem *pMenuItem, short int arrayLength)
{
  for (int i = 0; i < arrayLength; i++) {
    for (int y = 0; y < arrayLength; y++) {
      if (y + 1 == arrayLength) {
        break;
      }

      if (pMenuItem[y].stock < pMenuItem[y + 1].stock) {
        struct MenuItem tempMenuItem = pMenuItem[y];

        pMenuItem[y] = pMenuItem[y + 1];
        pMenuItem[y + 1] = tempMenuItem;
      }
    }
  }
}

void printMenuItems(struct MenuItem *pMenuItem, short int arrayLength)
{
  for (int i = 0; i < arrayLength; i++) {
    printf("Item #%d\nName: %s\nPrice: %d\nStock: %hd\n", (i + 1), pMenuItem[i].name, pMenuItem[i].price, pMenuItem[i].stock);
  }
}

void searchMenuItem(struct MenuItem *pMenuItem, short int arrayLength)
{
  char buffer[100];
  buffer[0] = '\0';

  printf("Silahkan tulis nama item yang ingin dicari: ");
  
  scanf("%99[^\n]", buffer);
  while(getchar() != '\n');

  for (int i = 0; i < arrayLength; i++) {
    if (strstr(pMenuItem[i].name, buffer) == NULL) {
      continue;
    }

    printf("Item #%d\nName: %s\nPrice: %d\nStock: %hd\n", (i + 1), pMenuItem[i].name, pMenuItem[i].price, pMenuItem[i].stock);
  }
}
