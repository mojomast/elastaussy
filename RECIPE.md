# Elasta C CLI Recipe

This project uses the tournament C CLI layout:

- `elasta.h` — public structs and rule-engine API
- `elasta.c` — deterministic elastomer-aging triage logic
- `main.c` — thin command-line wrapper
- `test_elasta.c` — Greatest unit tests

Build and verify:

```sh
make clean
make test
make
./elasta --help
./elasta analyze --fixture fridge
```
