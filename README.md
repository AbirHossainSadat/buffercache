# Buffer Cache — GNU Automake Project (CSE325 Group 2)

A minimal, cross-platform **GNU Automake** build setup for a C **Buffer Cache** simulation (hash queues, LRU free list, dirty flags, and simulated disk I/O), created for **CSE325: Operating Systems** at **East West University** (Group 2 — Makefile Automation).

## Project Structure

- **Main Project (`buffer_cache`)**
  - `buffer_cache_types.h` — Core types (`file_id_t`, `block_id_t`), status flags (`BUFFER_CLEAN`, `BUFFER_DIRTY`, `BUFFER_PINNED`, `BUFFER_VALID`), `buffer_header_t`, `hash_bucket_t`, `buffer_cache_t`.
  - `buffer_cache_internals.h` — Hash queue and LRU free list internal function declarations.
  - `buffer_cache.h` — Public API (`buffer_cache_init`, `buffer_cache_destroy`, `buffer_read`, `buffer_release`, `buffer_flush`, `buffer_flush_all`).
  - `buffer_cache.c` — Implementation with a simple simulated in-memory disk (`sim_disk[8][64]`).
  - `main.c` — 6-step demonstration (Init -> Cache Miss -> Modify Dirty -> Cache Hit -> Flush -> Destroy).
  - `configure.ac` — Minimal 5-line Autoconf configuration.
  - `Makefile.am` — Minimal 2-line Automake build definition.
- **Practice Folder (`test_folder/`)**
  - Minimal beginner Automake practice with `hello_world.c`, `add.h`, `minus.h`, `henten.c`, `gg.c`, `configure.ac`, and `Makefile.am`.

## Build & Run

### Linux (Ubuntu / Debian)
```bash
sudo apt update && sudo apt install build-essential autoconf automake
autoreconf -i
./configure
make
./buffer_cache
```

### Windows (MinGW / MSYS Bash)
```powershell
$env:PATH = "C:\MinGW\msys\1.0\bin;$env:PATH"
C:\MinGW\msys\1.0\bin\bash.exe
```
Then inside MSYS Bash:
```bash
autoreconf -i
./configure
make
./buffer_cache.exe
```

## Useful Make Commands
- `make` — Compile modified source files and link the executable.
- `make clean` — Remove `.o` files and compiled executables.
- `make distclean` — Remove build outputs plus `Makefile`, `config.log`, and `config.status` (run before switching between Windows and Linux).
- `make dist` — Package the source files into a `.tar.gz` archive.

## Group 2 — East West University (CSE325)
- Md. Abir Hossain (`2024-3-60-699`)
- Md. Abdur Rahim (`2024-3-60-313`)
- Irin Akter Tonni (`2024-3-60-560`)
- Tanmim Ahmed (`2024-3-60-784`)
- Mst. Ishrat Jahan Jannati (`2023-1-60-149`)
