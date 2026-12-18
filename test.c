#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
  FILE *fptr = fopen("file.txt", "w");

  char s[] = "Test\nWrite in file";

  int n = fwrite(s, sizeof(char), strlen(s), fptr);

  fclose(fptr);
  return 0;
}
