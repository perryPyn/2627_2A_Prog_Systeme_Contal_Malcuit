#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MSG_WELCOME "Welcome in the shell ! If you need any help try 'help'"
#define MSG_SHELL_IN "\nenseash % "
#define MSG_TERM_CODE " ↝ exit "
#define MSG_EXIT "Bye bye...\n"
#define MSG_USAGE "Usage : enseash arg1\n -h for help\n"
#define MSG_HELP "HELP\n"

#define BUFSIZE 128

int get_time(time_t *time) {
  struct timespec ts;

  if (clock_gettime(CLOCK_REALTIME, &ts) == -1) {
    perror("clock_gettime\n");
    return EXIT_FAILURE;
  }
  *time = ts.tv_nsec;
  return EXIT_SUCCESS;
}

int write_msg(char *msg) {
  write(STDOUT_FILENO, msg, strlen(msg));
  return EXIT_SUCCESS;
}

int read_comp(char *msg, char *buf) {
  return (strncmp(buf, msg, BUFSIZE) == 0);
}

int exec_prog(char *buf) {
  // Création du child qui va lancer l'execution
  int status, pid = fork();
  if (pid != 0) {
    wait(&status);

  } else {
    int i = 0;
    char *p = strtok(buf, " \n");
    char *args[128] = {NULL};

    while (p != NULL) {
      args[i] = p;
      p = strtok(NULL, " \n");
      i++;
    }
    execvp(args[0], args); // execvp permet de chercher de lui même dans $PATH
    exit(EXIT_FAILURE);
  }

  return status;
}

// int main(int argc, char *argv[]) {
// if (argc < 2) {
//   write(STDOUT_FILENO, MSG_USAGE, strlen(MSG_USAGE));
//   return EXIT_FAILURE;
// }
int main(void) {

  write_msg(MSG_WELCOME);
  while (1) {
    char buf[BUFSIZE] = {}; // On impose une liste vide pour vider le buffer à
                            // chaque nouvelle lecture
    // Mesage du shell
    write_msg(MSG_SHELL_IN);

    // Lecture de la commande
    if (read(STDIN_FILENO, buf, BUFSIZE - 1) == -1) { // -1 for \n
      exit(EXIT_FAILURE);
    }

    // On compare l'input avec les commandes du shell et des binaires dans le
    // $PATH
    if (read_comp("exit\n", buf)) {
      write_msg(MSG_EXIT);
      return EXIT_SUCCESS;
    } else if (read_comp("help\n", buf) || read_comp("\n", buf)) {
      write_msg(MSG_HELP);
    } else if (strchr(buf, '>') != NULL) { // Si char de redirection dans input
                                           // execut progam et récupère sortie
      FILE *fptr = fopen("file.txt", "w");

      char output_char[] = "Test\nWrite in file"; // le string qui serait en sorie
      int n = fwrite(output_char, sizeof(char), strlen(output_char), fptr);
      fclose(fptr);

    } else { // Si aucun match, on part du principe qu'on essaye de lancer un
             // executable
      time_t start, finish;

      get_time(&start);
      int status = exec_prog(buf);
      get_time(&finish);

      if (WIFEXITED(status)) { // Print exit code + tps
        char status_c[16], exit_msg[BUFSIZE] = MSG_TERM_CODE;

        sprintf(status_c, "%d", WEXITSTATUS(status));
        strcat(exit_msg, status_c);

        strcat(exit_msg, " in ");
        sprintf(status_c, "%ld", (finish - start) / 1000000);
        strcat(exit_msg, status_c);
        strcat(exit_msg, "ms\n");

        write_msg(exit_msg);
      }
    }
  }

  exit(EXIT_SUCCESS);
}
