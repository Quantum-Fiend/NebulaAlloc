# NebulaAlloc Design

NebulaAlloc is designed to solve the common problems of dynamic memory allocation: performance, fragmentation, and thread safety.

## 1. Segregated Free Lists
We use 10 different size classes for free lists. By maintaining separate lists for common sizes (16B, 32B, 64B, etc.), we can find a suitable block in O(1) time without traversing the entire heap.

## 2. Thread-Local Arenas
To avoid global lock contention (a bottleneck in standard malloc implementations on older systems), NebulaAlloc uses `__declspec(thread)` to maintain a per-thread arena. Each arena has its own locks and free lists.

## 3. Memory Allocation Flow
1. **Request**: `nebula_malloc(size)` is called.
2. **Alignment**: Size is aligned to 64 bytes (cache-line).
3. **Lookup**: Check the corresponding size class in the thread's arena.
4. **Acquire**: If a block is found, remove it from the list and return its data pointer.
5. **Growth**: If no block is found, request a new chunk (1MB) from the OS via `VirtualAlloc`.
6. **Split**: If the acquired block is much larger than requested, split it and add the remainder to the free list.

## 4. Deallocation Flow
1. **Validation**: Check for pointer validity and canaries.
2. **Coalesce**: Check adjacent blocks (physically). If they are free, merge them to form a larger block.
3. **Return**: Add the (possibly merged) block back to the appropriate segregated free list.

## 5. Security and Debugging
- **Canaries**: Every block has a 4-byte canary (`0xDEADBEEF`) before the user data.
- **Poisoning**: (Experimental) Memory is often zeroed or filled with patterns on free to catch use-after-free bugs.
