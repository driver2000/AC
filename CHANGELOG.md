# Changelog

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [1.0.0] - 2026-12-09

### Added
- Dockerfile (`gcc:14`) that builds the `ac` binary.
- `tests/roundtrip.sh`: round-trip checks on 9 inputs and rejection checks on 6 kinds of damaged `.ac` files.
- GitHub Actions workflow that builds with AddressSanitizer/UndefinedBehaviorSanitizer and runs the test script.
- MIT license.

### Changed
- **Breaking:** the `.ac` file format changed; files from earlier versions can no longer be decoded.
  - The code is now a bit stream instead of one 64-bit `double`.
  - `cumfreq` and the symbol counts are 4 bytes each, instead of 1 byte.
  - The header also stores the stream length and a CRC32.
- Replaced the `double`-based coder with a 48-bit integer arithmetic coder (Witten-Neal-Cleary), so inputs of any length encode and decode correctly instead of silently corrupting past about 50 bits of information.
- The reported output size and compression ratio use the real file size.

### Fixed
- The decoder rejects truncated, extended or corrupted `.ac` files (exit status 1) instead of producing wrong output.
- `0xFF` and newline bytes in the input were silently dropped.
- Inputs longer than 32767 bytes, or with symbol counts above 255, were encoded incorrectly (`cumfreq` was a `short`).
- Empty input caused a division by zero in the encoder.
- Undefined behavior from pointer-cast type punning of the `double` code, and from dereferencing `end()` in the decoder loop.
- `main.cpp` refused input files whose name ends in `c`, and read out of bounds on an empty argument.

[Unreleased]: https://github.com/driver2000/AC/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/driver2000/AC/releases/tag/v1.0.0
