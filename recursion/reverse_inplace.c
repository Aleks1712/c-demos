#include <stdio.h>
#include <string.h>

/*
 * reverse_inplace.c
 *
 * Safe recursive string reversal (in place).
 * Uses fgets (so it can handle spaces) and avoids static state.
 */

static void reverse_range(char *s, size_t left, size_t right) {
  if (right <= left) return;

  char tmp = s[left];
  s[left] = s[right];
  s[right] = tmp;

  reverse_range(s, left + 1, right - 1);
}

int main(void) {
  char buf[256];

  printf("Enter a string: ");
  if (!fgets(buf, sizeof(buf), stdin)) return 1;

  /* strip trailing newline */
  buf[strcspn(buf, "\n")] = '\0';

  size_t n = strlen(buf);
  printf("original: %s\n", buf);

  if (n > 0) reverse_range(buf, 0, n - 1);

  printf("reversed: %s\n", buf);
  return 0;
}

