#include <err.h>
// #include <stdio.h>
#include <stdlib.h>
// #include <string.h>
#include <unistd.h>

int main(void) {
  execl("/bin/ls", "/bin/ls", (char *)NULL);

  exit(EXIT_SUCCESS);
}
