- ist eine Form des Debugging (der Performance auf Zeilenebene)
- Es erlaubt
	- Zahlenbasierte Verifikation von Optimierungen
	- Vergleich zwischen Varianten (z. B. Speicherzugriff, Alignment, Branches)
	- Integration in CI, Unit Tests und manuelles Benchmarking
- PerfEvent liefert folgende Metriken 
	- Zyklen (`cycles`)
	- Instruktionen (`instructions`)
	- L1-Cache Misses
	- LLC Misses
	- Branch Misses
	- IPC (Instructions per Cycle)
	-  CPUs (Auslastung)
	- GHz (geschätzte Taktfrequenz)
- Messung findet statt beim Erstellen eines `PerfEventBlock`-Objekts und endet beim Verlassen des Blocks. Ergebnisse werden automatisch aggregiert und ausgegeben
- direkt im Code ohne GUI (im Gegensatz zu VTune), ohne große Setups
- perf_event_open() API seit Linux Kernel 2.6.31 verfügbar
	- Zugriff auf Hardware-Performance-Counter  (CPU-Zyklen, Cache-Misses, Instruktionsanzahl)
	- Doku: https://man7.org/linux/man-pages/man2/perf_event_open.2.html
	- `PerfEvent.hpp` als Header-only Bibliothek
		- [https://github.com/viktorleis/perfevent](https://github.com/viktorleis/perfevent)


## Beispiel aus der Vorlesung : `perf_demo.cpp`

- Column-wise (`mat[i + j * n]`) = Stride-N
- Row-wise (`mat[i * n + j]`) = Stride-1
- Ergebnis
	-  IPC (Instructions per Cycle) deutlich höher bei Row-wise
	- Cache Misses deutlich geringer
	- Bestätigt die Vorlesungsthese zu Stride-1 vs Stride-N

## Wichtige Erkenntnisse

- Premature Optimization vermeiden und stattdessen gezielte Messungen anstellen
	- PerfEvent perfektes Tool dafür
- Speicherlayouts optimieren, indem man Stride-1 statt Stride-N sichtbar macht mit PerfEvent oder VTune
- Compilerflags wie `-g -O2 -march=native` für realistische Performance-Benchmarks nutzen
- Codequalität durch Messen sichern
	- PerfEvent zusammen mit VTune präzise Inline-Messung auf Funktionsebene
