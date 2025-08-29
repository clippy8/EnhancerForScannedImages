= Non-Uniform Memory Access

- Numa System
	- jeder CPU-Socket hat eigenen Speicher (DRAM)
		- Jede CPU ist mit lokalem RAM verbunden; Interconnects verbinden Sockets untereinander
		- Betriebssystem legt den physikalischen Speicherort einer Seite in dem Moment fest, wo sie das erste Mal beschrieben wird (First Touch Placement)
	- Zugriff auf "fremden" Speicher (andere Sockets) ist langsamer als auf lokalen Speicher
- ist Standard in modernen Mehrsockel-Systemen, z. B. Workstations oder Server
- Bekannte Beispielsysteme
	- Nehalem EX: 4-Socket-System, 12.8 GB/s zwischen Sockets
	-  Sandy Bridge EP: 16.0 GB/s Interconnect
- Tools wie `numactl`, `hwloc` helfen beim Verstehen und Steuern von NUMA-Layouts


## Interessante Erkenntnisse

- Speicherzugriffe können asymmetrisch schnell sein
- Falsche Datenplatzierung kann zu Performance-Einbrüchen führen
- auch bei wissenschaftlichen Berechnungen (z. B. Finite Elemente, lineare Algebra) kann das System massiv die Performance beeinflussen
- Besonders Effizient, wenn man das mit Multi-Threaded Programmierung kombiniert

## Beispiel
```cpp
int* a = (int*)malloc(size * sizeof(int));
#pragma omp parallel for
for (int i = 0; i < size; ++i)
    a[i] = 0; // Erst hier erfolgt der First Touch
```
