#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define DEBIT_CARD_NUMBER 9
#define LINE "+----+--------------------+------------+-------+\n"
#define ADMIN_PASS "admin123"
#define RESTOCK_ITEM_FLAG 101
#define REMOVE_ITEM_FLAG 102

struct MenuItem {
  char name[50];
  int price;
  short int stock;
  short int id;
};

void sortMenuItems(struct MenuItem *pMenuItem, short int arrayLength);
void printMenuItems(struct MenuItem *pMenuItem, short int arrayLength);
void searchMenuItem(struct MenuItem *pMenuItem, short int arrayLength);
void assignItemIds(struct MenuItem *pMenuItem, short int arrayLength);
void populateItems(struct MenuItem **pMenuItem, short int *pArrayLength);
void displayPaymentMethods();
void handleDebitPayment();
void handleCashPayment(int grandTotal);
void handlePayment(int grandTotal);
void buyMenuItem(struct MenuItem *pMenuItem, short int arrayLength);
// void saveItemsToFile(struct MenuItem *pMenuItem, short int arrayLength);

void clearScreen();
void pauseScreen();
void printHeader(const char *title);
void printItemsTable(struct MenuItem *pMenuItem, short int arrayLength);

void idleInput();

bool isAdmin();
void printAdminMenu(struct MenuItem *pMenuItem, short int arrayLength);
void handleAdminFlow(struct MenuItem **pMenuItem, short int *arrayLength);
void addNewItem(struct MenuItem **pMenuItem, short int *arrayLength);
void assignNewItemName(struct MenuItem *pMenuItem, short int targetIndex);
void assignNewItemStock(struct MenuItem *pMenuItem, short int index);
void assignNewItemPrice(struct MenuItem *pMenuItem, short int index);
void saveAppendNewItem(struct MenuItem *pMenuItem, short int index);
void saveWriteNewItem(struct MenuItem *menuItems, short int arrayLength);

int findItemIndex(struct MenuItem *menuItems, short int arrayLength, short int id);
void restockItem(struct MenuItem *pMenuItem);
void handleRestockOrRemove(struct MenuItem **menuItems, short int *arrayLength, char flag);
void removeItem(struct MenuItem **menuItems, short int *arrayLength, int index);

int main()
{
  char mainLoopChoice;

  struct MenuItem *items = NULL;

  short int arrayLength = 0;
  
  populateItems(&items, &arrayLength);
  sortMenuItems(items, arrayLength);

  do {
    clearScreen();
    printf("\nSelamat Datang di Smart Vending Machine!\n");
    // printMenuItems(items, arrayLength);
    printHeader("Daftar Item");
    printItemsTable(items, arrayLength);
    pauseScreen();

    scanf("%c", &mainLoopChoice);
    while(getchar() != '\n');

    switch (mainLoopChoice) {
      case '1': 
        {
          buyMenuItem(items, arrayLength);
          idleInput();

          break;
        }
      case '2':
        {
          if (!isAdmin()) {
            printf("\nNot an admin!\n");
            idleInput();
          } else{
            handleAdminFlow(&items, &arrayLength);
          }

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

  assignItemIds(pMenuItem, arrayLength);
}

void printMenuItems(struct MenuItem *pMenuItem, short int arrayLength)
{
  for (int i = 0; i < arrayLength; i++) {
    printf("Item #%d\nName: %s\nPrice: %d\nStock: %hd\n", pMenuItem[i].id, pMenuItem[i].name, pMenuItem[i].price, pMenuItem[i].stock);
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

void assignItemIds(struct MenuItem *pMenuItem, short int arrayLength)
{
  for (int i = 0; i < arrayLength; i++) {
    pMenuItem[i].id = (i + 1);
  }
}

void populateItems(struct MenuItem **pMenuItem, short int *pArrayLength)
{
  FILE *file = fopen("file.txt", "r");
  int recordsRead = 0;
  short int columnsRead = 0;
  struct MenuItem *tempPointer = NULL;

  if (file == NULL) {
    printf("Error Reading File\n");
    exit(1);
  }

  tempPointer = malloc(sizeof(struct MenuItem));

  if (tempPointer == NULL) {
    printf("Error during malloc!\n");
    exit(1);
  }

  do {
    columnsRead = fscanf(file, 
        "%49[^,],%hd,%d\n", 
        tempPointer[recordsRead].name, 
        &tempPointer[recordsRead].stock, 
        &tempPointer[recordsRead].price);

    if (columnsRead != 3) {
      printf("Wrong format encountered!\n");

      fclose(file);
      exit(1);
    }

    recordsRead++;
    
    *pArrayLength = recordsRead;
    tempPointer = realloc(tempPointer, sizeof(struct MenuItem) * (recordsRead + 1));

    if (feof(file)) {
      tempPointer = realloc(tempPointer, sizeof(struct MenuItem) * recordsRead);

      if (tempPointer == NULL) {
        printf("Error while reallocating\n");
        
        fclose(file);
        exit(1);
      }

      break;
    }
  } while (true);

  *pMenuItem = tempPointer;

  fclose(file);
}

void displayPaymentMethods()
{
  printf("Pilih Metode Pembayaran Anda:\n1. QRIS\n2. Debit\n3. Tunai\n");
}

void handleDebitPayment()
{
  char debitCardBuff[DEBIT_CARD_NUMBER + 2] = "";

  do {
    // while(getchar() != '\n');

    printf("Masukkan nomor kartu debit anda (9 Digit): ");
    
    scanf("%10[0-9]", debitCardBuff);
    while(getchar() != '\n');

    if (strlen(debitCardBuff) != DEBIT_CARD_NUMBER) {
      if (strlen(debitCardBuff) > DEBIT_CARD_NUMBER) {
        printf("Digit Kartu Debit Melebihi 9!\n");
      }

      continue;
    }
  
    break;
  } while (true);
}

void handleCashPayment(int grandTotal)
{
  int cashInput = 0;

  do {
    printf("Total: Rp. %d\nIsi nominal: ", grandTotal);

    scanf("%d", &cashInput);
    while(getchar() != '\n');

    if (cashInput < grandTotal) {
      printf("Nominal yang dimasukkan tidak cukup!\n");
      
      continue;
    }

    if (cashInput > grandTotal) {
      printf("Kembalian: Rp. %d\n", (cashInput - grandTotal));
    }

    break;
  } while (true);
}

void handlePayment(int grandTotal)
{
  char selectedPayment;

  do {
    displayPaymentMethods();
    
    scanf("%c", &selectedPayment);
    while(getchar() != '\n');

    switch (selectedPayment) {
      case '1':
        {
          printf("Scan QRIS Berhasil!\n");          
          break;
        }
      case '2':
        {
          handleDebitPayment();
          break;
        }
      case '3':
        {
          handleCashPayment(grandTotal);
          break;
        }
    }
  } while (selectedPayment != '1' && selectedPayment != '2' && selectedPayment != '3');
}

void buyMenuItem(struct MenuItem *pMenuItem, short int arrayLength) {
  short int pilihId;
  short int kuantitas;
  int indexBarang = -1;

  do {
    printf("Masukkan Id barang yang ingin kamu beli : ");
    scanf("%hd", &pilihId);
    while(getchar() != '\n');

    for (int i = 0; i < arrayLength; i++) {
      if(pMenuItem[i].id == pilihId) {
        indexBarang = i;
        break;
      }
    }
    if(indexBarang == -1) {
      printf("Id tidak ditemukan.\n");
    }
  } while(indexBarang == -1);

  if(pMenuItem[indexBarang].stock == 0) {
    printf("Stok %s sedang habis.\n", pMenuItem[indexBarang].name);
    return;
  }

  do {
    printf("Masukkan jumlah %s yang ingin dibeli : ", pMenuItem[indexBarang].name);
    scanf("%hd", &kuantitas);
    while(getchar() != '\n');

    if(kuantitas > pMenuItem[indexBarang].stock) {
      printf("Kuantitas melebihi stok yang tersedia.\n");
    } else if(kuantitas <= 0) {
      printf("kuantitas minimal 1. Silahkan input ulang.\n");
    }
  } while(kuantitas > pMenuItem[indexBarang].stock || kuantitas <= 0);

  handlePayment(pMenuItem[indexBarang].price);
  
  pMenuItem[indexBarang].stock -= kuantitas;
  printf("Berhasil membeli %hd %s, sisa stok : %hd\n", kuantitas, pMenuItem[indexBarang].name, pMenuItem[indexBarang].stock);

  saveWriteNewItem(pMenuItem, arrayLength);
}

// void saveItemsToFile(struct MenuItem *pMenuItem, short int arrayLength) {
//   FILE *file = fopen("file.txt", "w");
//   if(file == NULL) {
//     printf("Error updating file.\n");
//     return;
//   }
//
//   for(int i = 0; i < arrayLength; i++) {
//     fprintf(file, "%s,%hd,%d\n", pMenuItem[i].name, pMenuItem[i].stock, pMenuItem[i].price);
//   }
//
//   fclose(file);
// }

void clearScreen()
{
  printf("\033[2J\033[H");
  fflush(stdout);
}

void pauseScreen()
{
  printf("\nPilih opsi yang tersedia:\n1. Beli Barang\n2. Ubah Barang\n3. Keluar\n\nSilahkan pilih opsi-opsi berikut: ");
}

void printHeader(const char *title)
{
  printf("=====================================\n");
  printf("  %s\n", title);
  printf("=====================================\n");
}

void printItemsTable(struct MenuItem *pMenuItem, short int arrayLength)
{
  sortMenuItems(pMenuItem, arrayLength);
  printf(LINE);
  printf("| %-2s | %-18s | %-10s | %-5s |\n", "ID", "Nama", "Harga", "Stok");
  printf(LINE);

  for (int i = 0; i < arrayLength; i++) {
    printf("| %-2d | %-18s | Rp %7d | %-5hd |\n", pMenuItem[i].id, pMenuItem[i].name, pMenuItem[i].price, pMenuItem[i].stock);
  }

  printf(LINE);
}

void idleInput()
{
  printf("\nPress enter to continue...\n\n");

  getchar();
}

bool isAdmin()
{
  char passBuff[32] = "";

  printf("\nHanya ADMIN saja yang boleh mengubah barang\n\nMasukkan password: ");
  
  scanf("%31s", passBuff);
  while(getchar() != '\n');

  return strcmp(passBuff, ADMIN_PASS) == 0 ? true : false;
}

void printAdminMenu(struct MenuItem *pMenuItem, short int arrayLength)
{
  clearScreen();
  printItemsTable(pMenuItem, arrayLength);
  printf("Selamat Datang, Admin!\nPilih salah satu menu yang ada!\n1. Restok item\n2. Tambah item baru\n3. Hapus item\n4. Exit\n");
}

void handleAdminFlow(struct MenuItem **pMenuItem, short int *arrayLength) {
  char option;

  do {
    printAdminMenu(*pMenuItem, *arrayLength);
    
    printf("Pilih menu: ");
    scanf("%c", &option);
    while(getchar() != '\n');

    switch (option) {
      case '1':
        {
          handleRestockOrRemove(pMenuItem, arrayLength, RESTOCK_ITEM_FLAG);
          break;
        }
      case '2':
        {
          addNewItem(pMenuItem, arrayLength);
          break;
        }
      case '3':
        {
          handleRestockOrRemove(pMenuItem, arrayLength, REMOVE_ITEM_FLAG);
          break;
        }
    }

  } while(option != '4');

  idleInput();
}

void addNewItem(struct MenuItem **pMenuItem, short int *arrayLength)
{
  struct MenuItem *temp = *pMenuItem;
  *arrayLength += 1;
  short int targetIndex = *arrayLength - 1;

  temp = realloc(temp, sizeof(struct MenuItem) * (*arrayLength));

  if (temp == NULL) {
    printf("Gagal membuat item baru!\n");
    exit(1);
  }

  assignNewItemName(temp, targetIndex);
  assignNewItemStock(temp, targetIndex);
  assignNewItemPrice(temp, targetIndex);
  saveAppendNewItem(temp, targetIndex);
  // printf("\n%s\n", temp[*arrayLength - 1].name);

  *pMenuItem = temp;
  // printf("\nInput your item name (Max 49 Characters): ");
  // scanf("%49[^\n]", temp[*arrayLength - 1].name);
  //
  //
  // do {
  //   printf("\nInput your item's initial stock: ");
  //   scanf("%49[^\n]", temp[*arrayLength - 1].name);
  // } while ();
}

void assignNewItemName(struct MenuItem *pMenuItem, short int index)
{
  char nameBuff[50] = "";
  size_t stringLength = 0;

  do {
    printf("\nTulis nama item yang ingin ditambahkan (Max 48 karakter): ");
    scanf("%48[^\n]", nameBuff);
    
    while(getchar() != '\n');

    stringLength = strlen(nameBuff);
  } while (stringLength < 1 || stringLength > 49);

  strcpy(pMenuItem[index].name, nameBuff);
}

void assignNewItemStock(struct MenuItem *pMenuItem, short int index)
{
  short int stockBuff = 0;

  do {
    printf("\nIsi stok: ");
    scanf("%hd", &stockBuff);
    
    while(getchar() != '\n');

  } while (stockBuff < 1);
  
  pMenuItem[index].stock = stockBuff;
}

void assignNewItemPrice(struct MenuItem *pMenuItem, short int index)
{
  int priceBuff = 0;

  do {
    printf("\nTulis harga: ");
    scanf("%d", &priceBuff);
    
    while(getchar() != '\n');

  } while (priceBuff < 1);
  
  pMenuItem[index].price = priceBuff;
}

void saveAppendNewItem(struct MenuItem *pMenuItem, short int index)
{
  FILE *file = fopen("file.txt", "a");
  
  if (file == NULL) {
    printf("Gagal menyimpan item baru!\n");
    exit(1);
  }

  if (fprintf(file, "%s,%hd,%d\n", pMenuItem[index].name, pMenuItem[index].stock, pMenuItem[index].price) < 0) {
    printf("Terjadi keasalahan saat menyimpan item baru!\n");
    exit(1);
  }

  fclose(file);
}

void saveWriteNewItem(struct MenuItem *menuItems, short int arrayLength)
{
  FILE *file = fopen("file.txt", "w");

  if (file == NULL) {
    printf("Gagal menyimpan semua item baru!\n");
    
    fclose(file);
    
    exit(1);
  }

  for (int i = 0; i < arrayLength; i++) {
    if (fprintf(file, "%s,%hd,%d\n", menuItems[i].name, menuItems[i].stock, menuItems[i].price) < 0) {
      printf("Terjadi kesalahan saat menyimpan semua item baru!\n");
      
      fclose(file);
      
      exit(1);
    }
  }

  fclose(file);
}

int findItemIndex(struct MenuItem *menuItems, short int arrayLength, short int id)
{
  for (int i = 0; i < arrayLength; i++) {
    if (menuItems[i].id != id) {
      continue;
    }

    return i;
  }

  return -1;
}

void restockItem(struct MenuItem *pMenuItem)
{
  short int stockBuff = 0;

  do {
    printf("Tulis kuantitas stok: ");
    
    scanf("%hd", &stockBuff);
    while(getchar() != '\n');

  } while (stockBuff < 1);

  pMenuItem->stock += stockBuff;
}

void removeItem(struct MenuItem **menuItems, short int *arrayLength, int index)
{
  struct MenuItem *tempMenuItems = *menuItems;
  
  *arrayLength -= 1;

  for (int i = index; i < *arrayLength; i++) {
    tempMenuItems[i] = tempMenuItems[i + 1];
  }

  tempMenuItems = realloc(tempMenuItems, *arrayLength * sizeof(struct MenuItem));
  
  if (tempMenuItems == NULL) {
    printf("Terjadi kesalahan saat menghapus item!\n");

    exit(1);
  }

  *menuItems = tempMenuItems;
}

void handleRestockOrRemove(struct MenuItem **menuItems, short int *arrayLength, char flag)
{
  int itemIdBuff = 0;
  int itemIndexBuff = -1;
  struct MenuItem *tempMenuItems = *menuItems;

  do {
    printf("Pilih item berdasarkan ID: ");
  
    scanf("%d", &itemIdBuff);
    while(getchar() != '\n');

    itemIndexBuff = findItemIndex(tempMenuItems, *arrayLength, itemIdBuff); 
  } while (itemIndexBuff < 0);

  switch (flag) {
    case RESTOCK_ITEM_FLAG:
      {
        restockItem(&tempMenuItems[itemIndexBuff]);
        break;
      }
    case REMOVE_ITEM_FLAG:
      {
        removeItem(menuItems, arrayLength, itemIndexBuff);
        break;
      }
    default:
      {
        printf("DEBUG: incorrect flag!\n");
        return;
      }
  }

  saveWriteNewItem(tempMenuItems, *arrayLength);
}
