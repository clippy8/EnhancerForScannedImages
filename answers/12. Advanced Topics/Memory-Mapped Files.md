- Speicherabbildung für Effizenten Dateizugriff
- Memory-Mapped Files (MMFs) mappen Dateien direkt in den Adressraum des Prozesses
	- Dateien wie Speicherarrays behandelt
		- Zugriff erfolgt durch Zeigerarithmetik, nicht IO-Syscalls
	- IO-Zugriffe werden zu normalen Speicherzugriffen, die vom Betriebssystem (OS) verwaltet werden.
	-  Besonders nützlich bei großen Datenmengen (z. B. Bild-/Videodaten, wissenschaftliche Simulationen).

Beispiel aus der Vorlesung:

```cpp
int fd_in = open("input.dat", O_RDONLY);
char* data = (char*)mmap(NULL, size, PROT_READ, MAP_SHARED, fd_in, 0);
// Zugriff über data[i] statt read()
```

- Betriebssystem entscheidet, wann Seiten geladen oder zurückgeschrieben werden
- Funktion `mmap()` mappt Dateiinhalt auf einen virtuellen Speicherbereich
- Zugriffsrechte: `PROT_READ`, `PROT_WRITE`


- Synchronisierung: `msync()` stellt sicher, dass Änderungen auf Festplatte landen
- `munmap()` entfernt das Mapping
- Mit `MAP_SHARED` kann man schreibend auf die Datei zugreifen

## Anwendung

- erlaubt Nutzung von SSDs wie RAM
- nützlich für riesige Matrizen
- Nutzt maximale SSD Bandbreite
- Kein manuelles Buffern oder IO-Management
	- Erlaubt paralleles IO mit minimalem Overheat, verschiedene Threads können auf verschiedene Speicherbereiche zeigen
- OS nutzt Page Cache, Lazy Loading
    
## Herausforderungen

- Page Faults können zu unerwarteten Verzögerungen führen
- Speicherverbrauch schwer abschätzbar (dynamisches Nachladen)
- Synchronisation bei parallelem Schreiben erfordert Sorgfalt
- Nicht trivial bei portabler Programmierung (z. B. auf Windows vs. Unix)