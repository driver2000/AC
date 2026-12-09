# AC

[![ci](https://github.com/driver2000/AC/actions/workflows/ci.yml/badge.svg)](https://github.com/driver2000/AC/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A command-line file compressor in C++ based on arithmetic coding, with a static
byte-frequency model. It follows the integer arithmetic coder described in
[`doc/ac.pdf`](doc/ac.pdf) (Witten-Neal-Cleary, 48-bit registers).

## Build

```sh
g++ -std=c++17 -O2 -Wall -o ac main.cpp Encoder.cpp Decoder.cpp
```

Or with Docker (the image mounts the current directory as `/data`):

```sh
docker build -t ac .
docker run --rm -v "$PWD":/data ac input.txt input.ac
docker run --rm -v "$PWD":/data ac -d input.ac output.txt
```

## Usage

```sh
./ac    <input> <output.ac>     # compress
./ac -d <input.ac> <output>     # decompress
```

The compressor prints the input and output sizes, the theoretical entropy and
the compression ratio. The decompressor exits with status 1 and an error
message if the `.ac` file is truncated, extended or corrupted.

## File format

All integers are big-endian.

| Field | Size | Content |
|---|---|---|
| `cumfreq` | 4 bytes | number of input bytes |
| symbol table | 5 bytes per distinct byte | the byte value, then its count (4 bytes), in byte order |
| stream length | 4 bytes | length of the code stream |
| CRC32 | 4 bytes | over every byte of the file except this field |
| code stream | variable | arithmetic-coded bits, padded with zero bits |

## Limits

- The model is static and sent in the header, so very small files can come out larger than the input (the header costs `12 + 5n` bytes for `n` distinct byte values).
- The input is limited to 2^32 - 1 bytes.
- The CRC32 detects accidental damage. It is not a defence against deliberate tampering.

## Tests

```sh
tests/roundtrip.sh ./ac
```

The script round-trips 9 inputs (including an empty file, binary data and a
file whose name ends in `c`) and checks that 6 kinds of damaged `.ac` files are
rejected. CI builds with AddressSanitizer and UndefinedBehaviorSanitizer and
runs it on every pull request and on every push to `main`.

## License

[MIT](LICENSE)
