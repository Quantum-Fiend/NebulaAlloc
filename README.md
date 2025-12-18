# 🌌 NebulaAlloc

**NebulaAlloc** is an elite, high-performance, thread-aware dynamic memory allocator for C, engineered from the ground up to replace standard library implementations with modern, lock-free, and cache-optimized memory management strategies.

Designed for peak efficiency on Windows, NebulaAlloc leverages **VirtualAlloc**, **Segregated Free Lists**, **Thread-Local Arenas**, and **Slab Allocation** to deliver O(1) performance and deterministic latency.

---

## 🛠 Features & Engineering Excellence

> [!TIP]
> **Performance First**: NebulaAlloc achieves near-zero lock contention by providing each thread with its own isolated **Memory Arena**, inspired by modern giants like `jemalloc` and `tcmalloc`.

### ⚡ Core Architecture
- **Thread-Local Arenas (TLA)**: Eliminates the "global lock bottleneck" by using TLS-backed arenas.
- **Slab Allocator**: A specialized "Fast Path" for micro-objects (<= 128 bytes) using 4KB pages to eliminate fragmentation.
- **Segregated Free Lists (SFL)**: 10 precise size classes for rapid best-fit block reuse.
- **Windows-Native Architecture**: Direct interaction with the Windows Virtual Memory Manager (VMM) via `VirtualAlloc`.

### 🛡 Safety & Reliability
- **Canary Guardians**: Every memory block is guarded by `0xDEADBEEF` canaries to detect overflows instantly.
- **Memory Poisoning**: Automatically fills memory with `0xCC` (uninitialized) and `0xDF` (dead-free) in debug builds.
- **Automatic Lifecycle**: Professional `DllMain` hooks clean up thread resources automatically when threads exit.

---

## 📐 Internal Architecture

```mermaid
graph TD
    User([Application]) --> Malloc[nebula_malloc]
    User --> Free[nebula_free]

    subgraph "Allocation Layer"
        Malloc --> SizeChk{Size Class?}
        SizeChk -- "<= 128B" --> Slab[Slab Allocator]
        SizeChk -- "> 128B & < 2MB" --> SFL[Segregated Free Lists]
        SizeChk -- ">= 2MB" --> Direct[Direct VirtualAlloc]
    end

    subgraph "Memory Management"
        Slab --> PagePool[Page-Based Slots]
        SFL --> Arena[Thread-Local Arena]
        Arena --> OSReq[Windows Virtual Memory]
    end

    subgraph "Safety"
        SFL -.-> Canaries[Canary Checks]
        Free -.-> Poison[Memory Poisoning]
    end

    OSReq -- "VirtualAlloc" --> VMM[Windows Kernel]
```

---

## 🚀 Getting Started

### Prerequisites
- **Compiler**: GCC/MinGW (Windows) or MSVC.
- **Build Tool**: `make`.

### Installation & Build
```bash
# Clone the repository
git clone https://github.com/yourusername/NebulaAlloc.git
cd NebulaAlloc

# Build the dynamic library (DLL) and testing tools
make dll
make
```

### Usage
```c
#include "nebula_alloc.h"

int main() {
    // Allocate 1KB of memory (will go through Segregated Free Lists)
    void* buffer = nebula_malloc(1024);
    
    // Allocate 64 bytes (will go through the optimized Slab Allocator)
    void* small_obj = nebula_malloc(64);
    
    nebula_free(buffer);
    nebula_free(small_obj);
    
    // Print live allocator stats
    nebula_stats();
    
    return 0;
}
```

---

## 📊 Performance & Diagnostics

NebulaAlloc comes with a built-in diagnostic suite to visualize heap health:

```text
--- NebulaAlloc Statistics ---
Arena Address:    000001D4C8420000
Total Allocated:  64.53 KB
Peak Allocated:   102.10 KB

Segregated Free Lists:
Class 0: 12 blocks [16B]
Class 1: 5 blocks  [32B]
...
Slab Cache (64B): 64 objects available in 1 page.
------------------------------
```

### Benchmarks
Run the comparison benchmarks to see NebulaAlloc in action against the standard CRT allocator:
```bash
make bench
```

## 📂 Project Structure
- `include/` — Public & Internal API definitions.
- `src/` — Core implementation (Malloc, Free, Slabs, Arenas).
- `benchmarks/` — Performance & Fragmentation analysis tools.
- `tests/` — Multithreaded stress tests & Sanity checks.
- `docs/` — Deep dive into internals and algorithm design.

---

## 📜 License
This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

## 🤝 Contributing
Contributions are welcome! Please read [CONTRIBUTING.md](CONTRIBUTING.md) to get started.

---
*Built with passion by systems engineers for systems engineers.*
