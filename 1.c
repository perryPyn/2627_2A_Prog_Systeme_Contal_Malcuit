#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MSG_SHELL_IN "enseash[exit:"
#define MSG_SHELL_OUT "] : "
#define MSG_EXIT "Bye bye...\n"
#define MSG_USAGE "Usage : enseash arg1\n -h for help\n"
#define MSG_HELP "HELP\n"

#define BUFSIZE 128

char buf[BUFSIZE];
int pid, status = -1;

int write_msg(char *msg) {
  write(STDOUT_FILENO, msg, strlen(msg));
  return EXIT_SUCCESS;
}

int read_comp(char *msg) { return strncmp(buf, msg, BUFSIZE); }

int exec_prog() {
  // Concaténation du chemin
  char path[128] = "/bin/";
  strcat(path, buf);

  // Création du child qui va lancer l'execution
  pid = fork();
  if (pid != 0) {
    wait(&status);

  } else {
    // exit(EXIT_SUCCESS);
    // execl(path, "");
    execl("/bin/ls", "");
    // exit(EXIT_FAILURE);
  }

  return EXIT_SUCCESS;
}

// int main(int argc, char *argv[]) {
// if (argc < 2) {
//   write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
//   return EXIT_FAILURE;
// }
int main(void) {

  while (1) {
    // Mesage du shell
    write_msg(MSG_SHELL_IN);
    char status_c[128];
    sprintf(status_c, "%d", status);
    write_msg(status_c);
    write_msg(MSG_SHELL_OUT);

    // Lecture de la commande
    if (read(STDIN_FILENO, buf, BUFSIZE) == -1) {
      exit(EXIT_FAILURE);
    }

    if ((read_comp("exit\n") == 0)) {
      write_msg(MSG_EXIT);
      return EXIT_SUCCESS;
    } else if (read_comp("\n") == 0) {
      write_msg(MSG_HELP);
    } else {
      exec_prog();
    }
  }

  return EXIT_SUCCESS;
}
