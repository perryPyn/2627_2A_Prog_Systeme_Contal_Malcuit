#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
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
#define TIME_MS 1000000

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
  args[i] = NULL; // Permet d'arrêter execvp dans la lecture des arguments
  return EXIT_SUCCESS;
}

int exec_prog(char *args[BUFSIZE]) {
  // Création du child qui va lancer l'execution
  int status;
  pid_t pid = fork();
  if (pid != 0) {
    wait(&status);

  } else {
    execvp(args[0], args); // execvp permet de chercher de lui même dans $PATH
    exit(EXIT_FAILURE);
  }

  return status;
}

int exec_prog_redirect(char *args[], char output[4096]) {
  pid_t pid;
  int status;
  int pipe_fd[2];

  if (pipe(pipe_fd) == -1)
    return EXIT_FAILURE;

  pid = fork();
  if (pid == -1) {
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    return EXIT_FAILURE;
  }

  if (pid != 0) {
    if (close(pipe_fd[1]) == -1) {
      close(pipe_fd[0]);
      return EXIT_FAILURE;
    }

    size_t total = 0;
    ssize_t n;

    while (total < 4096 - 1 &&
           (n = read(pipe_fd[0], output + total, 4096 - 1 - total)) > 0) {
      total += (size_t)n;
    }
    output[total] = '\0'; // On termine par NULL string

    close(pipe_fd[0]);
    wait(&status);

  } else {
    if (close(pipe_fd[0]) == -1) {
      exit(EXIT_FAILURE);
    }

    if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
      close(pipe_fd[1]);
      exit(EXIT_FAILURE);
    }
    close(pipe_fd[1]);

    execvp(args[0], args);
    exit(EXIT_FAILURE);
  }

  return status;
}

int launch_prog(char *buf) {
  char *args[BUFSIZE] = {};
  extract_args(buf, args, " \n");

  time_t start, finish;

  get_time(&start);
  int status = exec_prog(args);
  get_time(&finish);

  if (WIFEXITED(status)) { // Print exit code + tps
    char temp_char[16], exit_msg[BUFSIZE] = MSG_TERM_CODE;

    sprintf(temp_char, "%d", WEXITSTATUS(status));
    strcat(exit_msg, temp_char);

    strcat(exit_msg, " in ");
    sprintf(temp_char, "%ld", (finish - start) / TIME_MS);
    strcat(exit_msg, temp_char);
    strcat(exit_msg, "ms\n");

    write_msg(exit_msg);
  }

  return EXIT_SUCCESS;
}

int write_file(char *name, char *content) {
  FILE *fptr = fopen(name, "w");
  fwrite(content, sizeof(char), strlen(content), fptr);
  fclose(fptr);

  return EXIT_SUCCESS;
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
    if (read(STDIN_FILENO, buf, BUFSIZE - 1) == -1) // -1 for \n
      exit(EXIT_FAILURE);

    // On compare l'input avec les commandes du shell et des binaires dans le
    // $PATH
    if (read_comp("exit\n", buf)) {
      write_msg(MSG_EXIT);
      return EXIT_SUCCESS;

    } else if (read_comp("help\n", buf) || read_comp("\n", buf)) {
      write_msg(MSG_HELP);

    } else if (strchr(buf, '>') != NULL) { // Si redirection dans input
                                           // execut progam et récupère sortie
                                           // Commentaires ajoutés pour la q7
      char *args[BUFSIZE] = {}, *args1[BUFSIZE] = {};
      char output[4096];
      extract_args(buf, args, ">");

      extract_args(args[0], args1, " \n"); // On extait les arguments de la
                                           // première partie de la commande
      exec_prog_redirect(args1, output);
      write_file(args[1],
                 output); // On écrit le fichier avec le contenu du pipe
    } else { // Si aucun match, on part du principe qu'on essaye de lancer un
             // executable
      if (launch_prog(buf) != 0)
        exit(EXIT_FAILURE);
    }
  }

  exit(EXIT_SUCCESS);
}
