# docenhancer – Enhancer for Scanned Images

Ein leichtgewichtiges, portables **C++17**-Tool zur Verbesserung von fotografierten oder gescannten Dokumenten. Fokus: **klar lesbarer Text, saubere Hintergründe, reproduzierbare CLI-Pipelines**.

```
Pipeline (standard):
Graustufen → (Deskew) → (Denoise) → Hintergrundkorrektur → (Kontrast) → Binarisierung
```

---

## Highlights

* **Portabel & minimal:** CMake-Projekt ohne schwere Abhängigkeiten; optional **OpenMP**.
* **Robustes I/O:** PPM (P6, 8/16-bit) inkl. Header-Kommentaren; 16-bit wird sauber auf 8-bit skaliert.
* **Module:** Deskew, Denoise (Gaussian, NLM), Hintergrund (*subtract*, *divide*, *divide_edgeaware*), Kontrast (Unsharp, CLAHE), Binarisierung (Otsu, Sauvola, NICK).
* **CLI-first:** Jeder Schritt separat steuerbar; optionale Zwischenstände pro Schritt.
* **Tests:** Unit-Tests (Catch2) für I/O und Kernalgorithmen.

---

## Inhaltsverzeichnis

1. [Installation & Build](#installation--build)
2. [CLI – Schnelleinstieg](#cli--schnelleinstieg)
3. [CLI – Alle Optionen](#cli--alle-optionen)
4. [Rezepte](#rezepte)
5. [I/O & Konvertierung](#io--konvertierung)
6. [Zwischenstände](#zwischenstände)
7. [Performance-Hinweise](#performance-hinweise)  
   7.5 [Benchmark-Setup & Reproduktion](#benchmark-setup--reproduktion)
8. [Tests](#tests)
9. [Troubleshooting](#troubleshooting)
10. [Repository-Dokumente](#repository-dokumente)
11. [Entwicklungsleitlinien & Beiträge](#entwicklungsleitlinien--beiträge)
12. [Roadmap & Grenzen](#roadmap--grenzen)
13. [Zitation](#zitation)
14. [Lizenz](#lizenz)

---

## Installation & Build

**Voraussetzungen:** CMake ≥ 3.20, C++17-Compiler (GCC/Clang/MSVC).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DUSE_OPENMP=ON -DBUILD_TESTING=ON
cmake --build build -j
# optional: Unit-Tests ausführen
ctest --test-dir build -V

```

**Optionale CMake-Schalter**

* `-DUSE_OPENMP=ON|OFF` – parallele Ausführung (wenn Plattform unterstützt)
* `-DUSE_STB=ON|OFF` – PNG/JPEG via stb\_image(\_write) (optional)
* `-DUSE_OPENCV=ON|OFF` – Perspektivische Entzerrung (geplant)
* `-DENABLE_NLM=ON|OFF` – Non-Local-Means Denoiser ein-/ausschalten

> **Hinweis:** Aktuelles Standardformat ist **PPM (P6)**. Siehe [I/O & Konvertierung](#io--konvertierung) für Tipps.

---

## CLI – Schnelleinstieg

```bash
./build/src/docenhancer_cli \
  --input  ./input.ppm \
  --output ./output.ppm \
  --deskew on \
  --bg-mode divide --bg-sigma 42 --bg-target 190 \
  --binarize sauvola --window 51 --k 0.15 --R 128 \
  --save-intermediate ./_intermediate
```

**Tipps**

* Parameter als **Einzelwerte** angeben (nicht `0.6–0.8`).
* In mehrzeiligen Shell‑Kommandos Zeilen mit `\` fortsetzen.
* Immer nur **ein** Hintergrundmodus (`--bg-mode`) aktivieren.

---

## CLI – Alle Optionen

```text
docenhancer_cli --input in.ppm --output out.ppm [options]

Required:
  --input <file.ppm>                 Input PPM (P6)
  --output <file.ppm>                Output PPM (P6)

General:
  --save-intermediate <dir>          Schreibe Pipeline-Zwischenstände in <dir>
  -h | --help                        Hilfe anzeigen

Step 1 – Denoise:
  --denoise <none|gauss|nlm>         (default: none)
  --denoise-sigma <f>                Gauss-Sigma (z. B. 0.6 ... 1.0)
  --nlm-patch <int>                  NLM Patchradius (z. B. 2..4)
  --nlm-search <int>                 NLM Suchradius (z. B. 8..12)
  --nlm-h <f>                        NLM Glättungsparameter

Step 2 – Deskew:
  --deskew <off|on>                  (default: off)
  --deskew-maxdeg <f>                Max. Winkel (Grad)
  --deskew-step <f>                  Grob-Raster (Grad)
  --deskew-refine <f>                Feinsuche (Grad)

Step 3 – Background:
  --bg-mode <off|subtract|divide|divide_edgeaware> (default: off)
  --bg-sigma <f>                     Glättung (typ. 30..50)
  --bg-offset <f>                    additiver Offset (subtract)
  --bg-target <f>                    Zielhelligkeit (divide, z. B. 180..200)

Step 4 – Contrast (optional):
  --unsharp <off|on>                 (default: off)
  --unsharp-sigma <f> --unsharp-amount <f>
  --clahe <off|on>                   (default: off)
  --clahe-tile-w <int> --clahe-tile-h <int> --clahe-clip <f>

Step 5 – Binarize:
  --binarize <none|otsu|sauvola|nick>   (default: none)
  --window <odd int>                    Fenster (lokale Methoden)
  --k <f>                               Sauvola/NICK Parameter
  --R <f>                               Sauvola R (typ. 128)
```

---

## Best Practices zur Nutzung

**A) Divide + Sauvola** (robust bei Buchseiten/Falzschatten)

```bash
./build/src/docenhancer_cli \
  --input ./build/src/Dokument.ppm \
  --output ./build/src/out_div_sauvola.ppm \
  --denoise gauss --denoise-sigma 0.7 \
  --deskew on \
  --bg-mode divide --bg-sigma 42 --bg-target 190 \
  --binarize sauvola --window 51 --k 0.15 --R 128 \
  --save-intermediate ./build/src/_out_div_sauvola
```

**B) Subtract + NICK** (starke, „druckfertige“ Buchstaben)

```bash
./build/src/docenhancer_cli \
  --input ./build/src/Dokument.ppm \
  --output ./build/src/out_sub_nick.ppm \
  --denoise none \
  --deskew on \
  --bg-mode subtract --bg-sigma 40 --bg-offset 128 \
  --binarize nick --window 51 --k -0.10 \
  --save-intermediate ./build/src/_out_sub_nick
```

**Parametertipps**

* **divide:** `bg-sigma` 38–45 (zu groß ⇒ Halos), `bg-target` 180–200
* **sauvola:** `window` 41–61, `k` 0.12–0.18 (kleiner ⇒ kräftigerer Text)
* **nick:** `window` 41–61, `k` −0.05 … −0.20 (negativ!)
* **unsharp / clahe:** bei starker Papierstruktur eher **aus** lassen

---

## I/O & Konvertierung

Das Tool arbeitet aktuell mit **PPM (P6)**. Für typische Workflows:

**Eingabe** (PNG/JPG → PPM), z. B. mit ImageMagick:

```bash
magick input.png -colorspace sRGB -depth 8 input.ppm
```

**Ausgabe** (PPM → PNG):

```bash
magick output.ppm output.png
```

> Tipp: Bei 16‑bit‑Quellen `-depth 16` setzen; intern wird korrekt auf 8‑bit skaliert.

---

## Zwischenstände

Wenn `--save-intermediate <dir>` gesetzt ist, werden – abhängig von aktiven Schritten – u. a. folgende Dateien abgelegt:

```
01_gray.ppm
02_deskew.ppm
03_background.ppm
04_contrast.ppm
05_binarized.ppm
```

So lässt sich die Pipeline Schritt für Schritt nachvollziehen.

---

## Performance-Hinweise

* **OpenMP** kann die Verarbeitung, insbesondere bei lokalen Methoden (NLM, Sauvola, NICK), deutlich beschleunigen.
* Für reproduzierbare Vergleiche dieselben Parameter und denselben Build verwenden.

---

## Benchmark-Setup & Reproduktion

Die mitgelieferten Benchmarks laufen über `bench/bench.cpp` und werden als `bench_perf` gebaut.

**Build (Release + OpenMP):**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DUSE_OPENMP=ON
cmake --build build -j
```

**Konstante Thread-Umgebung**
export OMP_NUM_THREADS=8
export OMP_DYNAMIC=FALSE
export OMP_PROC_BIND=close
export OMP_PLACES=cores

**Run & Ergebnisse festhalten:**
```bash
# Baseline (vorher)
./build/bench_perf | tee bench_before.txt

# ... Code/Optimierung ändern ...

# Nachher
./build/bench_perf | tee bench_after.txt

# Schneller Vergleich der Kernzeilen
grep -E "gaussian|background|unsharp|clahe|otsu|sauvola|nick|deskew" bench_before.txt bench_after.txt

```

**Bildgröße steuern** per Umgebungsvariable, z. B.:
```bash
BENCH_WH=2048x1536 ./build/bench_perf
```

**Was misst der Benchmark?**
- Synthetisches Graubild (Basis 180, sanfter Sinus-Verlauf, künstliche „Linien“ alle 64 px, additive Normalverteilung N(0,3)).

- Pro Operator wird die Median-Laufzeit aus mehreren Wiederholungen ausgegeben (Warmup 1, Samples 3–7; siehe bench.cpp).

- Deskew-Schätzung skaliert intern auf max. 1024 Kantenlänge herunter; Rotationskosten werden separat gemessen.

**Beispielwerte (2048×1536, 8 Threads):**
- Background (3× Box-Blur-Approx. für große σ): ~45 ms (statt ~400 ms mit „echtem“ Gauß)
- Deskew (Winkelschätzung ±3°, 0.5°/0.1°): 207.44 ms → 48.88 ms
Rotation 2° (full): 22.52 ms → 4.57 ms
- CLAHE (256-Bin-Spezialpfad): 8.1–9.0 ms → 4.40 ms
- Otsu (neu getrennt): 0.48 ms für Threshold + 1.09 ms Apply ≈ 1.6 ms (vorher ~10 ms „otsu+apply“)

Reproduzierbarkeit: Für stabile Zahlen CPU-Governor auf performance, identische Thread-Zahl/Bindung, gleicher Build-Typ, gleiche Bildgröße & gleiche Seeds verwenden.

## Tests

Die Unit‑Tests (Catch2 v3) werden bei `-DBUILD_TESTING=ON` mitgebaut und können via `ctest` gestartet werden:

```bash
ctest --test-dir build -V
```

**Abgedeckte Bereiche:** PPM‑I/O (inkl. Kommentare, 8/16‑bit), Gaussian/NLM, Background, CLAHE, Otsu/Sauvola/NICK.

---

## Troubleshooting

* **`read_ppm: cannot open <file>`** – Pfad/Arbeitsverzeichnis prüfen; ggf. absolute/relative Pfade verwenden.
* **`--save-intermediate: Befehl nicht gefunden`** – In mehrzeiligen Shell‑Kommandos fehlt vermutlich `\` am Zeilenende.
* **Sehr weiche Zwischenstufe ab `03_background.ppm`** – `bg-sigma` reduzieren (Start: 38–45). Nur **einen** `--bg-mode` setzen.

---

## Repository-Dokumente

* **`status.json`** – Maschinenlesbarer Überblick über Module, Pipeline, Build‑Optionen, CLI‑Optionen, Tests.
* **`status.schema.json`** – JSON‑Schema zur Validierung von `status.json`.
* **`presets.json`** – Kuratierte CLI‑Profile (z. B. *divide+sauvola*, *subtract+nick*).
* **`HOWTO.md`** – Leitfaden für Beiträge (Patches, Tests, Schema‑Update).

> Empfehlung: Bei Änderungen an CLI/Modulen **`status.json`** und **`presets.json`** aktualisieren und Schema‑Validierung laufen lassen.

---

## Entwicklungsleitlinien & Beiträge

* **Korrektheit vor Performance.** Klare, modulare Implementierungen, aussagekräftige Kommentare.
* **Portabler Build** mit CMake (OpenMP optional).
* **Nachvollziehbarkeit:** CLI‑Parameter sind sichtbar; Zwischenstände erleichtern Debugging.
* **Contributing:**

  * Lies `HOWTO.md`.
  * Propose Änderungen als Unified Diff gegen `src/*` / `include/*`.
  * Tests in `tests/` ergänzen/erweitern.
  * CLI-Optionen rückwärtskompatibel halten; neue Optionen in `README.md` & `presets.json` dokumentieren.

---

## Roadmap & Grenzen

* **Formate:** Derzeit PPM (P6). PNG/JPEG via `stb` optional, weitere Formate denkbar.
* **Geometrie:** Deskew (Rotation) vorhanden; **Dewarp** (Seitenkrümmung) ist geplant.
* **Edge‑aware Background:** als Modus im Code angelegt, CLI-Schalter kommt.
* **Nach Binarisierung:** Kleinkomponenten‑Filter & 3×3‑Closing geplant.

---

## Zitation

* N. Otsu (1979): *A Threshold Selection Method from Gray‑Level Histograms*.
* J. Sauvola & M. Pietikäinen (2000): *Adaptive Document Image Binarization*.
* NICK (lokale Schwellenwertmethode).
* CLAHE (OpenCV/He et al.);
* NLM (Buades et al.).
