# NebulaAlloc Internals

This document provides a deep technical dive into the algorithms and data structures that drive NebulaAlloc.

## 1. Segregated Free Lists (SFL)
NebulaAlloc uses a power-of-two (with intermediate) sizing strategy for its free lists.
- **Classes**: 16B, 32B, 64B, 128B, 256B, 512B, 1KB, 2KB, 4KB, 8KB.
- **Complexity**: O(1) for allocation and deallocation.
- **Search Strategy**: Best-fit within the specific size class, fallback to next higher class (next-fit/first-fit).

## 2. Slab Allocator
For objects <= 128 bytes, NebulaAlloc uses a Slab Allocator.
- **Pages**: Each slab is a 4KB OS page.
- **Slots**: The page is divided into fixed-size slots.
- **Free List**: Managed via a simple LIFO stack of slots within the page.
- **Performance**: Zero fragmentation for these sizes and extremely fast "pop/push" operations.

## 3. Thread-Local Arenas (TLA)
Lock contention is the enemy of multi-threaded performance.
- **TLS**: We use `__declspec(thread)` (or `thread_local` in C11) to store the arena pointer.
- **Lazy Initialization**: Arenas are created only when a thread first calls `nebula_malloc`.
- **Automatic Cleanup**: `DllMain` hooks `DLL_THREAD_DETACH` to ensure memory is released when threads exit.

## 4. Block Metadata & Alignment
- **Header**: Every block (except Slab objects) starts with a `nebula_block_t` header.
- **Alignment**: Every user pointer returned is aligned to **64 bytes** (cache-line). This prevents "false sharing" and improves SIMD performance.
- **Canaries**: A 4-byte `0xDEADBEEF` canary is placed immediately after the metadata to detect linear overflows.

## 5. Heap Growth
When an arena's free lists are exhausted:
1. It requests a **1MB chunk** from the OS using `VirtualAlloc`.
2. This chunk is initialized as one large free block.
3. Subsequent allocations "split" this block as needed.

## 6. Large Allocations (>2MB)
Objects larger than 2MB bypass the arena logic entirely:
- They are allocated directly using `VirtualAlloc`.
- They are freed using `VirtualFree`.
- This prevents large, short-lived objects from causing excessive fragmentation in the main heap chunks.
