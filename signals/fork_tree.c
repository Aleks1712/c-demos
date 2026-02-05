#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

/*
 * fork_tree.c
 *
 * Demonstrates that fork() duplicates the current process.
 * With two forks you can create up to 4 processes (parent + children).
 *
 * This version also waits for children to avoid zombies.
 */

static void print_ids(const char *label, int n1, int n2) {
  printf("%s\n", label);
  printf("  fork returns: n1=%d n2=%d\n", n1, n2);
  printf("  pid=%d ppid=%d\n", getpid(), getppid());
}

int main(void) {
  int n1 = fork();
  if (n1 < 0) {
    perror("fork");
    return 1;
  }

  int n2 = fork();
  if (n2 < 0) {
    perror("fork");
    return 1;
  }

  if (n1 > 0 && n2 > 0) {
    print_ids("parent", n1, n2);

    /* parent waits for all children it created */
    while (1) {
      int status = 0;
      pid_t w = wait(&status);
      if (w < 0) {
        if (errno == ECHILD) break;
        perror("wait");
        return 1;
      }
    }
  } else if (n1 == 0 && n2 > 0) {
    print_ids("first child", n1, n2);
  } else if (n1 > 0 && n2 == 0) {
    print_ids("second child", n1, n2);
  } else {
    print_ids("third child (grandchild)", n1, n2);
  }

  return 0;
}

