# c-demos (C): threads, signals, recursion

A small collection of clean, GitHub-friendly C demos.

## Demos

- `threads/race_counter.c`: intentionally demonstrates a race condition (no mutex)
- `threads/mutex_counter.c`: fixes the race using a `pthread_mutex_t`
- `threads/condvar_barrier.c`: uses a condition variable as a simple barrier
- `signals/fork_tree.c`: `fork()` demo + `wait()` to avoid zombie processes
- `recursion/reverse_inplace.c`: safe recursive string reverse (in-place)

## Build

```bash
make
```

## Run examples

```bash
./race_counter
./mutex_counter
./condvar_barrier
./fork_tree
./reverse_inplace
```

