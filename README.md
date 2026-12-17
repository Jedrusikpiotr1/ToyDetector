# ToyDetector

![CI](https://github.com/Jedrusikpiotr1/ToyDetector/actions/workflows/ci.yml/badge.svg)

Uproszczony symulator detektora cząstek naładowanych w polu magnetycznym
wraz z rekonstrukcją torów (metoda najmniejszych kwadratów i filtr Kalmana).
Projekt w C++17.

> Status: w budowie (etap 0: szkielet projektu).

## Budowanie

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/toydetector_app
```

## Struktura

| Katalog | Zawartość |
|---------|-----------|
| `include/toydetector/` | nagłówki biblioteki |
| `src/` | implementacja i `main` |
| `tests/` | testy jednostkowe (Catch2) |
| `docs/` | notatki fizyczne i matematyczne |
| `examples/` | przykładowe programy |

## Plan

- [x] Etap 0: szkielet, CMake, testy, CI
- [ ] Etap 1: podstawy fizyczne (docs)
- [ ] Etap 2: geometria i generator cząstek
- [ ] Etap 3: propagacja (RK4)
- [ ] Etap 4: symulacja trafień
- [ ] Etap 5: rekonstrukcja LSQ
- [ ] Etap 6: filtr Kalmana
- [ ] Etap 7: wielowątkowość
- [ ] Etap 8: analiza i wykresy
- [ ] Etap 9: wydanie v1.0

## Licencja

MIT
