#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MSG_SHELL "enseash : \n"
#define MSG_USAGE "Usage : enseash arg1\n -h for help\n"
#define MSG_HELP "HELP\n"

#define BUFSIZE 128

char buf[BUFSIZE];

int main(int argc, char *argv[]) {
  // if (argc < 2) {
  //   write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
  //   return EXIT_FAILURE;
  // }

  while (1) {
    // Mesage du shell
    write(STDOUT_FILENO, MSG_SHELL, strlen(MSG_SHELL));
    write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
    return EXIT_SUCCESS;
  }

  return EXIT_SUCCESS;
}
