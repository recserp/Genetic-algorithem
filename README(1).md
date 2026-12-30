# String-Evolving Genetic Algorithm in C++

A genetic algorithm that starts with random strings and evolves them until one matches the target, `my name is Ozuss`. It uses only the C++ standard library.

## Requirements

A C++20 compiler (the code uses `std::ranges::find`).

## Build and run

```bash
g++ -std=c++20 -O2 -o ga main.cpp
./ga
```

**Note for GCC on Linux:** the global vector named `random` clashes with the C library function `random()`. Rename it to `population` everywhere it refers to that vector (not the `<random>` header) before building.

## How it works

1. `generator` creates 100 random strings, each as long as the target.
2. `fitness` scores each string by the number of characters in the correct position.
3. `fit_normalization` turns the scores into selection probabilities.
4. `elitism` picks the best string, which is carried over unchanged.
5. `wheel_of_fortune` selects two parents by roulette-wheel selection. It retries up to 100 times to get two different ones.
6. `crossover` joins the first half of one parent to the second half of the other.
7. `mutation` replaces each character with a random one with probability 0.4%.
8. Steps 5–7 produce 99 children. With the elite, they form the next generation.

Steps 2–8 repeat until the target appears.

## Settings

These values are set directly in `main.cpp`.

| Setting | Value | Where to change it |
|---|---|---|
| Target string | `my name is Ozuss` | `name` |
| Allowed characters | A–Z, a–z, space | `pool` |
| Population size | 100 | `generator` call and child loop (99) |
| Mutation rate | 4 in 1000 per character | `propability < 5` in `mutation` |
| Elite count | 1 | `main` |

Every character in the target must also be in `pool`, or the program will never finish.

## Output

```
Generation 1 Best: <best string>
Generation 2 Best: <best string>
...
SUCCESS! Target string found!
--- Final Population Vector Elements ---
my name is Ozuss
final no <number>
```

The number after `final no` is the match's index in the population plus the generation count. Results differ between runs because the random seeds are not fixed.

## Limitations

- The crossover point is always the middle of the string.
- If every string scores zero, normalisation divides by zero. This is very unlikely with the current target, but more likely with a very short one.
- A new random engine is created on every selection and mutation call, which slows the program.
