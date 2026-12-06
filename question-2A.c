#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define DEBIT_CARD_NUMBER 9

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
void handleCashPayment();
void handlePayment();

int main()
{
  char mainLoopChoice;

  struct MenuItem *items = NULL;

  short int arrayLength = 0;
  
  populateItems(&items, &arrayLength);
  sortMenuItems(items, arrayLength);

  do {
    printf("Selamat Datang di Smart Vending Machine!\nSilahkan pilih opsi-opsi berikut:\n");
    printf("1. Beli Barang\n2. Restock Barang\n3. Keluar\n");    
    printMenuItems(items, arrayLength);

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

void handleCashPayment()
{
  unsigned int tempTotal = 50000; // change later, gotta use pointer
  unsigned int cashInput = 0;

  do {
    printf("Total: Rp. %d\nIsi nominal: ", tempTotal);

    scanf("%d", &cashInput);
    while(getchar() != '\n');

    if (cashInput < tempTotal) {
      printf("Nominal yang dimasukkan tidak cukup!\n");
      
      continue;
    }

    if (cashInput > tempTotal) {
      printf("Kembalian: Rp. %d\n", (cashInput - tempTotal));
    }

    break;
  } while (true);
}

void handlePayment()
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
          handleCashPayment();
          break;
        }
    }
  } while (selectedPayment != '1' && selectedPayment != '2' && selectedPayment != '3');
}
