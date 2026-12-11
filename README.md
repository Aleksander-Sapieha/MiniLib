# Mini

Mini is a small Linux x86-64 freestanding C++ runtime experiment. It does not
include C or C++ standard-library headers and links without libc or libstdc++.
Linux syscalls provide process exit, file-descriptor I/O, memory mappings, and
random bytes.

## Build and smoke test

Requirements: GNU C++ compiler, and GNU Make.

```sh
make
make test
```

The resulting `build/smoke` is a static ELF executable. The test exercises the
custom entry point, string growth and self-append, stdin/stdout, and Linux
`getrandom`.

## API

- `mini::read`, `mini::write`, and `mini::write_all` operate on Linux file
  descriptors. Results are byte counts or negative Linux errno values.
- `mini::print` and `mini::println` concatenate `mini::String` values and
  null-terminated C strings to stdout. They return the byte count written or a
  negative Linux errno value.
- `mini::String` is a move-only, null-terminated string. `append` and
  `append_n` return `false` if the request cannot be satisfied.
- `mini::random_bytes` fills a buffer using Linux `getrandom(2)`.
- `mini::int_to_string` converts an integer to a `mini::String`.
- `mini::bool_to_string` converts a boolean to a `mini::String`.
