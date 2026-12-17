#define _XOPEN_SOURCE 600
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>

#define SECS_IN_DAY (24 * 60 * 60)

static void displayClock(clockid_t clock, const char *name, time_t *time) {
  struct timespec ts;

  if (clock_gettime(clock, &ts) == -1) {
    perror("clock_gettime");
    exit(EXIT_FAILURE);
  }

  *time = ts.tv_nsec;
  printf("%03ld\n", ts.tv_nsec);

  // printf("%-15s: %10jd.%03ld (", name, (intmax_t)ts.tv_sec,
  //        ts.tv_nsec / 1000000);
  //
  // printf("%2dh %2dm %2ds", (int)(ts.tv_sec % SECS_IN_DAY) / 3600,
  //        (int)(ts.tv_sec % 3600) / 60, (int)ts.tv_sec % 60);
  // printf(")\n");
  //
  // if (clock_getres(clock, &ts) == -1) {
  //   perror("clock_getres");
  //   exit(EXIT_FAILURE);
  // }
}
int main(int argc, char *[]) {

  time_t *tmp;
  displayClock(CLOCK_REALTIME, "1 : ", tmp);
  displayClock(CLOCK_REALTIME, "2 : ", tmp);
  exit(EXIT_SUCCESS);
}
