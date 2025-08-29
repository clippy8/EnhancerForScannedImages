# Informationen zu meiner Benchmarking-Umgebung

## Hardwareinformationen
- Prozessor
	- AMD Ryzen 7 7730U with Radeon Graphics
	- 8 Physische Kerne
	- 2 Threads pro Kern
	- = 16 logische Threads
	- Hyperthreading aktiv
	- Max. Taktfrequenz: 4.55 GHz
	- L1-Cache: 512 KiB (8× 32 KiB Daten + 8× 32 KiB Instruktionen)
	- L2-Cache: 4 MiB
	- L3-Cache: 16 MiB (geteilt)
	- Virtualisierung: AMD-V unterstützt
- Arbeitsspeicher (RAM)
	- 21 GiB

## Systemumgebung
- Betriebssystem
	- Ubuntu 24.04.3 LTS
- Architektur
	- x86_64 (64-bit)
- Compiler
	- g++ 13.3.0 (Ubuntu)
- Buildsystem
	- CLion mit CMake & Ninja
- Generator
	- Ninja
- Build-Threads
	- 14 (gesetzt via `-j 14`)
- Build-Flags
	- `-fopenmp -Ofast -march=native -std=c++17`

# Threads Benchmark

- **Sortieralgorithmen im Vergleich**:
    
    - `std::sort` (Standard, Single-Threaded)
    - `__gnu_parallel::sort` (Multi-Threaded)
        
    - **Eigene** `Min-Max-Quicksort`-Implementierung mit `OpenMP`
        
- **Benchmark-Konfiguration**:
    
    - **Array-Größe**: `10⁷` (10 Millionen 64-bit Zufallszahlen)
        
    - **Zufallszahlengenerator**: `Xoroshiro128Plus` mit Seed = 42
        
    - **Wiederholungen**: 1 (→ Wird im nächsten Schritt auf 10 erweitert für Aufgabe 4)

## Visualisierung

- Der Plot zeigt die Skalierung der Algorithmen bei wachsender Threadanzahl.
- X-Achse: Anzahl der verwendeten Threads (1–16)
- Y-Achse: Speedup gegenüber `std::sort`
- Ergebnis:
    - GNU Parallel Sort skaliert fast linear
    - Min-Max Quicksort zeigt gute, aber begrenzte Skalierung (wegen sequentieller Partition)

# Problemgrößen-Benchmark
- Untersuchung der Skalierung von Sortieralgorithmen bei wachsender Eingabegröße während alle CPU-Kerne genutzt werden.

## Setup

- **Sortieralgorithmen im Vergleich**:
    
    - `std::sort` (Single-Threaded, Referenz)
    - `__gnu_parallel::sort` (GNU-Parallelisierung)
    - Eigene `Min-Max-Quicksort`-Implementierung mit `OpenMP Tasks`
        
- **System**:
    
    - 16 logische Threads (`omp_set_num_threads(16)` gesetzt)
        
- **Benchmark-Konfiguration**:
    
    - Array-Größen: `10⁴`, `10⁵`, `10⁶`, `5·10⁶`, `10⁷`, `2·10⁷`
        
    - Zufallszahlen: 64-bit Integer, Generator: `Xoroshiro128Plus`
        
    - Seed = `42 + SIZE` (damit deterministisch und variabel)
        
    - Jede Messung wird 1× durchgeführt (für Aufgabe 4 erweiterbar)
    

## **Visualisierung**

- **X-Achse**: Problemgröße (`log`-Skala wegen exponentieller Größensteigerung)
- **Y-Achse**: Speedup gegenüber `std::sort`
- GNU Parallel Sort:
    - Skaliert gut bei großen Arrays
    - Bereits ab `10⁵` erkennbarer Performancegewinn
    - Näher an theoretischem Maximum (nahezu lineare Speedups)
- Min-Max-Quicksort:
	-  Hat in kleinen Arrays noch relativ hohen Overhead
    - Ab `10⁶` deutlich effizienter
    - **Erklärung**:
        - Overhead durch Task-Management amortisiert sich erst bei größerer Datenmenge
        - Keine perfekte Lastverteilung bei unbalancierter Pivot-Wahl


# Benchmark über 10 Durchläufe
- Berechnet Mittelwerte, um Ausreißer zu glätten
- Aussagekräftiger

## **Konfiguration**
- **Array-Größe**: `10⁷` (10 Millionen Elemente)
- **Wiederholungen**: `10`
- **Zufallszahlengenerator**: `Xoroshiro128Plus`
    - Seed pro Run: `42 + RunIndex`
- **Benchmark-Metriken**:
    - Laufzeit von `std::sort`, `Min-Max-Quicksort`, `__gnu_parallel::sort`
    - Speedup-Werte gegenüber `std::sort` (Referenz)
        
## Visualisierung

- **X-Achse**: Anzahl Threads (1–16)
- **Y-Achse**: Durchschnittlicher Speedup gegenüber `std::sort`
- **GNU Parallel Sort**:
    - Skaliert **nahezu linear**
    - Besonders effektiv bei höherer Thread-Anzahl (12–16)
    - Gute Lastverteilung durch fortgeschrittene interne Optimierungen
        
- **Min-Max Quicksort**:
    - Solide Skalierung, aber mit **abflachender Tendenz** ab etwa 12 Threads
    - **Hauptursache**:
        - Sequentieller Partitionierungsschritt limitiert Parallelisierung
        - Task-Overhead bei kleinen Teilarrays bleibt spürbar
            
- **Schlussfolgerung**:
    - Skalierungstrends identisch mit der einfachen Messung
    - Bei sehr großen Arrays und vielen Threads ist GNU deutlich effizienter
    - Min-Max-Variante bietet dafür klaren Lernwert in Bezug auf Task-Parallele Algorithmen
