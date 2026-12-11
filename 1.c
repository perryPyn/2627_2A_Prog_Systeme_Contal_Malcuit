#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MSG_SHELL "enseash : "
#define MSG_EXIT "Bye bye...\n"
#define MSG_USAGE "Usage : enseash arg1\n -h for help\n"
#define MSG_HELP "HELP\n"

#define BUFSIZE 128

char buf[BUFSIZE];

int write_msg(char *msg) {
  write(STDOUT_FILENO, msg, strlen(msg));
  return EXIT_SUCCESS;
}

int read_comp(char *msg) { return strncmp(buf, msg, BUFSIZE); }

int main(int argc, char *argv[]) {
  // if (argc < 2) {
  //   write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
  //   return EXIT_FAILURE;
  // }

  while (1) {
    // Mesage du shell
    write_msg(MSG_SHELL);

    // Lecture de la commande
    if (read(STDIN_FILENO, buf, BUFSIZE) == -1) {
      exit(EXIT_FAILURE);
    }

    if (read_comp("exit\n") == 0) {
      write_msg(MSG_EXIT);
      return EXIT_SUCCESS;
    } else if (read_comp("\n") == 0) {
      write_msg(MSG_HELP);
    }
  }

  return EXIT_SUCCESS;
}
