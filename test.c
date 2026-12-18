#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int pid, status, ret = -1;

int main(void) {
  char *env = getenv("PATH");
  char src[] = "ls -l";

  int i = 0;
  char *p = strtok(src, " \n");
  char *args[128];

  while (p != NULL) {
    args[i] = p;
    p = strtok(NULL, " \n");
    i++;
  }

  for (int a = 0; a < i; a++) {
    printf("%s\n", args[a]);
  }

  char *path = strtok(env, ":");
  char *temp;

  // while (ret == -1 && path != NULL) {
    pid = fork();
    if (pid != 0) {
      wait(&status);

    } else {
      usleep(1000);
      strcat(temp, path);
      strcat(temp, "/");
      strcat(temp, args[0]);
      printf("testing : %s\n", temp);
      ret = execvp("ls", args);
      path = strtok(NULL, ":");
      printf("path = %s\n", path);
    }
  // }
  printf("fin");

  exit(EXIT_FAILURE);
}
