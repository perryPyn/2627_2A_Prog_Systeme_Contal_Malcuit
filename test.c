#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  char *buf1;
  size_t len, size;

  size = strlen("Hello ") + strlen("world") + strlen("!") + 1;
  buf1 = malloc(sizeof(*buf1) * size);
  if (buf1 == NULL)
    err(EXIT_FAILURE, "malloc()");

  strcpy(buf1, "Hello ");
  strcat(buf1, "world");
  strcat(buf1, "!");
  len = strlen(buf1);

  printf("[len = %zu]: ", len);
  puts(buf1); // "Hello world!"
  free(buf1);

  exit(EXIT_SUCCESS);
}
