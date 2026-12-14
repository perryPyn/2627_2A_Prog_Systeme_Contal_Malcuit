#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
// #include <time.h>
#include <unistd.h>

#define MSG_SHELL_IN "\nenseash % "
#define MSG_TERM_CODE " ↝ "
#define MSG_EXIT "Bye bye...\n"
#define MSG_USAGE "Usage : enseash arg1\n -h for help\n"
#define MSG_HELP "HELP\n"

#define BUFSIZE 128

char buf[BUFSIZE];
char status_c[128];
int pid, status;

int write_msg(char *msg) {
  write(STDOUT_FILENO, msg, strlen(msg));
  return EXIT_SUCCESS;
}

int read_comp(char *msg) { return (strncmp(buf, msg, BUFSIZE) == 0); }

int exec_prog() {
  // Concaténation du chemin
  char path[128] = "/bin/";
  strcat(path, buf);
  path[strlen(path) - 1] = '\0'; // On enlève le '\n'

  // Création du child qui va lancer l'execution
  pid = fork();
  if (pid != 0) {
    wait(&status);

  } else {
    execl(path, path, (char *)NULL);
    exit(EXIT_FAILURE);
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

    // Lecture de la commande
    if (read(STDIN_FILENO, buf, BUFSIZE - 1) == -1) { // -1 for \n
      exit(EXIT_FAILURE);
    }

    if (read_comp("exit\n")) {
      write_msg(MSG_EXIT);
      return EXIT_SUCCESS;
    } else if (read_comp("\n")) {
      write_msg(MSG_HELP);
      // } else if (read_comp("date\n")) {
      //   execl("/bin/date", "/bin/date", (char *)NULL);
    } else {
      exec_prog();
    }

    sprintf(status_c, "%d", status);
    write_msg(MSG_TERM_CODE);
    write_msg(status_c);
    write_msg("\n");
  }

  return EXIT_SUCCESS;
}
