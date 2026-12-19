#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
// #include <time.h>
#include <unistd.h>

#define BUFSIZE 128

int extract_args(char *buf, char *args[128], char *delimiter) {
  int i = 0;
  char *p = strtok(buf, delimiter); // On coupe jusqu'à '>'

  while (p != NULL) {
    args[i] = p;
    p = strtok(
        NULL,
        " \n"); // Puis jusqu'à la fin de la ligne en pensant à enlever la
                // fin de ligne et l'espace potentiel après ">". Il faut
                // juste qu'il n'y ai pas d'espace dans le nom du fichier.
    i++;
  }
  return EXIT_SUCCESS;
}

int exec_prog(char *args[BUFSIZE]) {
  // Création du child qui va lancer l'execution
  int status, pid = fork();
  if (pid != 0) {
    wait(&status);

  } else {
    execvp(args[0], args); // execvp permet de chercher de lui même dans $PATH
    exit(EXIT_FAILURE);
  }

  return status;
}

int launch_prog(char *buf) {
  char *args[BUFSIZE] = {};
  extract_args(buf, args, " \n");

  time_t start, finish;

  int status = exec_prog(args);

  return EXIT_SUCCESS;
}

int main(void) {
  char buf[128] = {};
  char *args[128] = {};
  if (read(STDIN_FILENO, buf, 128 - 1) == -1) { // -1 for \n
    exit(EXIT_FAILURE);
  }
  printf("buf :%s\n", buf);

  // extract_args(buf, args, " \n");
  // printf("args 0 :%s\n", args[0]);
  // printf("args 1 :%s\n", args[1]);

  launch_prog(buf);

  return 0;
}
