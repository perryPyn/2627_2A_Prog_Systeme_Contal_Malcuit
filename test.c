#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define BUFSIZE 128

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

    printf("%s", output);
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

int main(int argc, char *argv[]) {
  char *args[] = {"ls", "-l", NULL};
  char output[4096];
  exec_prog_redirect(args, output);
  printf("%s", output);
}
