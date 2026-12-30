# Comparing Synchronization Techniques

A C experiment that examines how concurrent threads can safely update shared data. Five threads increment the same counter using four alternative approaches, allowing correctness, coordination and performance to be compared.

## Implementations

| Approach | Purpose |
| --- | --- |
| Unsynchronized | Shows the risk of race conditions. |
| Mutex | Provides mutual exclusion. |
| Semaphore | Coordinates access to shared resources. |
| Condition variable | Coordinates threads around a condition. |

## Build and run

Requires GCC and POSIX threads.

```bash
gcc unsync_oghenedore.c -o unsync -pthread
gcc sync_mutex_oghenedore.c -o mutex -pthread
gcc sync_semaphore_oghenedore.c -o semaphore -pthread
gcc sync_condition_oghenedore.c -o condition -pthread

./unsync
./mutex
./semaphore
./condition
```

## Example output

![Examples of compiled output and race conditions](Screenshots%20of%20the%20compiled%20output%20showing%20race%20conditions.jpg)

[Written analysis](Written%20Analysis.pdf)


## Demo screenshot

Unsynchronized and synchronized counter results. The synchronized variants reach the expected count of 5,000.

![Comparing Synchronization Techniques demo output](02-Comparing-Synchronization-Techniques%281%29.png)
