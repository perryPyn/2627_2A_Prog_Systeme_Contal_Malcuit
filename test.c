#include <string.h>
#define _XOPEN_SOURCE 600
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>

int main(void) {
  // char src[] = "ls -l --author";
  char src[] = "aaa bbb\n ccc dd";

  int i = 0;
  char *p = strtok(src, " \n");
  char *argv[128];

  while (p != NULL) {
    argv[i] = p;
    p = strtok(NULL, " \n");
    i++;
  }
  argv[i] = NULL;

  for (int a = 0; a < i; a++) {
    printf("%s\n", argv[a]);
  }

  exit(EXIT_SUCCESS);
}
