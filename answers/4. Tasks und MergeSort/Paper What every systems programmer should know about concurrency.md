# Thema 1: volatile ist **nicht** für Thread-Kommunikation geeignet
- volatile wird verwendet, um dem Compiler zu sagen, dass sich jederzeit eine bestimmte Variable von außerhalb des Programmflusses ändern kann. Es wird also bei jedem Zugriff auf den Speicher zugegriffen und nichts optimiert oder gecashed. Man verwendet es für den Zugriff auf Hardware-Register, allerdings nicht für Thread-Kommunikation
- Verhindert, dass der Compiler Lese- und Schreibzugriffe entfernt oder zusammenfasst
- Verhindert, dass der Compiler andere volatile Zugriffe umsortiert
- der typische Einsatzbereich ist "Memory-Mapped I/O" oder "Sensorregister"
### Warum funktioniert volatile nicht für Threads?
- Volatile gibt keine memory barriers aus und garantiert auch keine Reihenfolge für normale (nicht volatile) Variablen.
- es garantiert keine atomaren Zugriffe
### Was ich daran besonders interessant finde
- wenn ich eine Variable volatile setze, dann wird das nicht vor Race Conditions, Gleichzeitigen Zugriffen mehrerer Threads oder Compiler- oder CPU-Reorderings bewahren
- volatilität und parallelität ist also nicht vereinbar miteinander
- Bsp. Man möchte in einem parallelen Programm eine Flag setzen, damit andere Threads aufhören zu arbeiten
	- man könnte denken volatile sorgt dafür, dass alle Threads diese Änderung mitbekommen. Das ist falsch. Dadurch wird keine Sichtbarkeit zwischen Threads auf modernen CPUs garantiert und der Thread könnte endlos weiterarbeiten, weil er die Änderung nie sieht

# Thema 2: std::atomic vs. std::mutex

- Verschiedene Werkzeuge zur Synchronisation zwischen Threads 
- beide haben unterschiedliche Strategien:
	- `std::mutex`:  
		- klassisches, blockierendes Lock, kann auch Deadlocks verursachen
		-  ein Thread hält den Zugriff, andere warten
		- ist für komplexe, zusammengesetzte Operationen
	    
	- `std::atomic<T>`:  
		- nicht-blockierend und leichtgewichtig
		- geeignet für einfache Operationen, ist bei hoher Parallelität sehr Performant
		- garantiert atomare Operationen auf `T`
		- Threads warten nicht – sie versuchen es einfach nochmal
		- Atomare Operationen garantieren Reihenfolge
    
### Warum ich dass relevant und wichtig finde
- für parallele Programmierung muss ich wissen, wie Synchronisation richtig funktioniert, damit keine Race Conditions, Inkonsistente Daten, Unvorhersehbares Verhalten der Cashes oder Abstürze passieren
- Atomare Operationen sind die Bausteine für jedes einzelne Parallelitätswerkzeug.