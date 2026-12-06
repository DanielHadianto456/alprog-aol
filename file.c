#include <stdio.h>


typedef struct {
  char barang[51];
  int stok;
  int harga;
}Produk;

int main() {
  FILE *file = fopen("file.txt", "r");
  if(file == NULL)
 {
  printf("error reading file.\n");
  return 1;
 }

 Produk produk[50];
 int jumlah = 0;
 int cek = 0;

 do {
  cek = fscanf(file, "%50[^,], %d,%d\n", produk[jumlah].barang, &produk[jumlah].stok, &produk[jumlah].harga);

  if(cek == 3) {
    jumlah++;
  } else if(!feof(file)) {
    printf("there is something wrong in the file format.\n");
    fclose(file);
    return 1;
  }
  }while(!feof(file));

  fclose(file);

  printf("Total %d barang:\n\n", jumlah);
  for(int i = 0; i < jumlah; i++) {
    printf("%d. %-22s | %-2d | %d\n", i+1, produk[i].barang, produk[i].stok, produk[i].harga);
  }

  return 0;

}