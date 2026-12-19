#include "helpers.h"

void clearScreen()
{
  printf("\033[2J\033[H");
  fflush(stdout);
}

void pauseScreen()
{
  printf("\nPilih opsi yang tersedia:\n1. Beli Barang\n2. Ubah Barang\n3. Keluar\n\nSilahkan pilih opsi-opsi berikut: ");
}

void idleInput()
{
  printf("\nPress enter to continue...\n\n");

  getchar();
}

void printHeader(const char *title)
{
  printf("=====================================\n");
  printf("  %s\n", title);
  printf("=====================================\n");
}
