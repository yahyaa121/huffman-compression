# Huffman Compression in C

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white) ![Make](https://img.shields.io/badge/Build-Make-334155?style=flat-square)

An academic implementation of Huffman coding using a binary tree and a custom minimum heap. The interactive console program demonstrates variable-length prefix coding, frequency analysis, encoding and decoding.

## Features

- Custom minimum heap with insertion and extraction tests.
- Huffman tree construction and character-frequency analysis.
- Separate code table and encoded-text output.
- Reconstruction from saved codes and encoded text.
- Example inputs representing favorable, unfavorable and repeated-character distributions.

**Format limitation:** the encoded sequence stores bit values as text characters rather than packed binary bits. The example illustrates the algorithm and theoretical compression ratio; its physical output file is not necessarily smaller than the original.

## Build and run

Install GCC and Make, then run from the repository root:

```sh
make
./huffman_V2
```

The French-language menu offers built-in tests, compression, decompression and exit. For compression, supply an input file such as `best1.txt`, a code-table path and an output path. To decode, supply the same code table, encoded file and a new output path.

## Files

| File | Responsibility |
|---|---|
| `main.c` | Interactive console and demonstrations |
| `huffman.c`, `huffman.h` | Frequency analysis, code generation and encoding/decoding |
| `tas_min.c`, `tas_min.h` | Minimum-heap data structure |
| `couleurs.h` | Console formatting |
| `Makefile` | GCC build |

Generated files and executables are intentionally excluded. This is an educational implementation, not a production archive format.

## License

The original project code is licensed under the [MIT License](LICENSE). Third-party materials retain their respective licenses and rights.
