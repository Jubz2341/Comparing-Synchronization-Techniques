# Comparing-Synchronization-Techniques
This project demonstrates the impact of synchronization mechanisms on shared data access in a multi-threaded program.

# Five threads increment a shared counter using four different approaches:
1. Unsynchronized Version
2. Mutex Version
3. Semaphore Version
4. Condition Variable Version
The project compares correctness, thread coordination, and performance across these synchronization techniques.

# Compilation
- gcc unsync_oghenedore.c -o unsync -pthread
- gcc sync_mutex_oghenedore.c -o mutex -pthread
- gcc sync_semaphore_oghenedore.c -o semaphore -pthread
- gcc sync_condition_oghenedore.c -o condition -pthread
