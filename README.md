# huff-huff

huffman file compressor and decompressor built from scratch in C. no external compression libraries—just raw bytes, pointers, a custom min-heap, and bit-packing.

## what it does

- **compress:** counts byte frequencies (`0..255`), pushes leaf nodes onto a `MinHeap`, runs `distincts - 1` merges to build the huffman tree, generates bit codes via `give_code`, packs bits MSB-first into bytes (zero-padding the final byte), and writes the header + bitstream to `<name>_compressed.huff`.
- **decompress:** reads `ext_len`, `real_ext`, `total_bytes`, `distincts`, and sparse `(unsigned char token, size_t freq)` entries from `<name>_compressed.huff`, rebuilds the tree, walks the packed bitstream bit-by-bit (stopping early via `if (--total_bytes == 0) break;`), and writes `<name>_decoded<real_ext>`.

## file layout

- `main.c` — `makeNode`, `merge`, CLI dispatch (`compress` and `decompress`), compression loop, and decompression loop.
- `Structs.h` — `Node`, `MinHeap`, and `Code` structs plus `static inline` helpers (`swap`, `return_name`, `return_extension`, `free_tree`, `sift_up`, `sift_down`, `push`, `pop`, `give_code`).

## `.huff` binary format

1. `size_t ext_len` — length of the original file extension
2. `char[ext_len]` — original extension string (e.g. `.txt`)
3. `size_t total_bytes` — exact uncompressed byte count
4. `int distincts` — count of distinct byte values (`1..256`)
5. `distincts` entries of:
   - `unsigned char` byte value (`token`)
   - `size_t` frequency
6. packed MSB-first bitstream (trailing bits on the last byte padded with `0`; `if (--total_bytes == 0) break;` stops right after the last original byte)

## build and run

compile with warnings enabled so signedness, braces, and missing returns don't sneak past you:

```bash
gcc -Wall -Wextra main.c -o huff-huff

compress a file:

```bash
./huff-huff compress susFile.txt

decompress a file:

```bash
./huff-huff decompress susFile_compressed.huff