# Contributing to NebulaAlloc

Thank you for your interest in improving NebulaAlloc! 

## Code of Conduct
- Follow standard systems engineering best practices.
- Ensure all new features are thread-safe and verified on Windows.

## Development Setup
1. Clone the repository.
2. Use `make` to build the core library and basic tests.
3. Run `make test` for sanity checks.
4. Run `make bench` to ensure no performance regressions.

## Pull Request Process
1. Base your branch on `main`.
2. Ensure `NEBULA_DEBUG` build passes all stress tests.
3. Document any changes to block metadata or alignment in `docs/internals.md`.
4. Update the `CHANGELOG.md` with your changes.
