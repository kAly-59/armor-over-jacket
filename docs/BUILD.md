# Building Jacket Armor Layer (JOA)

## Requirements

- Linux x86-64.
- GCC, GNU binutils (i386pep support), GNU Make, Python 3 and Bash.
- No proprietary SDK or game files required for the build.

## Build and test

On Debian 13, from the repository root:

```sh
sudo apt-get update
sudo apt-get install gcc libc6-dev binutils make python3
make test
```

The Windows x64 DLL is generated at `dist/JacketArmorLayer.dll`. The instrumented `.build/trace.dll` is for testing only.

Verify the published build against the recorded checksum:

```sh
sha256sum -c SHA256SUMS
```

See [validation](VALIDATION.md) for coverage and limitations.
