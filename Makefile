CC ?= cc
CFLAGS ?= -Wall -Wextra -Wpedantic -O2 -g

ALL = race_counter mutex_counter condvar_barrier fork_tree reverse_inplace

all: $(ALL)

race_counter: threads/race_counter.c
	$(CC) $(CFLAGS) -pthread -o $@ $<

mutex_counter: threads/mutex_counter.c
	$(CC) $(CFLAGS) -pthread -o $@ $<

condvar_barrier: threads/condvar_barrier.c
	$(CC) $(CFLAGS) -pthread -o $@ $<

fork_tree: signals/fork_tree.c
	$(CC) $(CFLAGS) -o $@ $<

reverse_inplace: recursion/reverse_inplace.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(ALL)

.PHONY: all clean

