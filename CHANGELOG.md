# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2025-12-18
### Added
- Core `malloc`, `free`, `calloc`, `realloc` implementation.
- Segregated Free Lists (SFL) for efficient block reuse.
- Thread-Local Arenas (TLA) to minimize lock contention.
- Slab Allocator for small object (<= 128B) optimizations.
- Windows-specific OS abstraction using `VirtualAlloc`.
- Memory Poisoning (0xCC, 0xDF) for debugging.
- Canary-based overflow detection.
- Benchmarking suite (Performance vs StdLib, Fragmentation Analysis).
- DLL build support and `DllMain` for automatic thread cleanup.
- Professional documentation (README, Internals, Design).
