Ich wähle **Folie 13: OpenMP Programming Model – Fork-Join Parallelism**, weil ich mich mit FORK-Join Parallelism näher beschäftigen will und daraus ein Merkblatt erstellen möchte

## Fork-Join-Modell

- Das Konzept macht es möglich, dass Programme zwischen sequenziellen und parallelen Phasen wechseln
- Diese Ausführung wird vor allem von OpenMP verwendet
- wird umgesetzt duch `#pragma omp parallel`-Direktiven
- Der Ablauf ist wie folgt:
	- **Fork:** Ein einzelner Thread (der "Master") erzeugt mehrere neue Threads – ein sogenanntes **Thread-Team**.
	-  **Parallelregion:** Alle Threads im Team führen denselben Code gleichzeitig aus (ggf. mit geteilten Aufgaben).
	- **Join:** Die Threads synchronisieren sich am Ende der Region – nur der Master macht anschließend **sequentiell weiter**
- Diese Struktur kann sich beliebig oft im Programmablauf wiederholen
- OpenMP setzt auf klare Abgrenzung zwischen sequenziellen und parallelen Teilen. Das soll die hardwarenahe Programmierung effizient und leicht kontrollierbar machen
## Fork-Join in der Praxis
- OpenMP wurde vor allem für Shared-Memory-Systeme entworfen, bei denen alle Threads auf denselben Speicher zugreifen. Hierfür ist das Fork-Join Modell ideal, weil:
	- Es gibt eine klare Trennung zwischen parallelen und sequentiellen Abschnitten
	- es durch die Einschränkung des Modells weniger Fehlerquellen gibt
	- Das Verhalten gut vorhersehbar ist und das Ganze somit einfach zu analysieren und debuggen ist
- Fork-Join ist ideal für grobe Parallelisierung (z. B. große Schleifen, Blöcke)
	- Ideal zur Umsetzung von Programmen im wissenschaftlichen Rechnen und Numerik
	- Weniger geeignet für feinkörnige Aufgabenverteilung
- Typische Anwendungsfälle sind
	- Datenparallele Algorithmen
		- Schleifen über Arrays, Matrizen, Vektoren (z. B. Bildverarbeitung, Finite-Differenzen, etc.)
	- **Monte Carlo Simulationen** (viele unabhängige Wiederholungen)
	- **Numerische Integration** (Rechteck- oder Trapezmethoden)
	- **Algorithmen mit Phasenstruktur**, z. B.:
		- Preprocessing (sequenziell), Rechenphase (parallel), Auswertung (wieder sequenziell)

## Ablauf in OpenMP

- passiert automatisch
 ```cpp 
 #pragma omp parallel {
    // dieser Block wird von allen Threads ausgeführt
}
```
	- vor der Region läuft der Code sequentiell
	- Dann startet die Fork
	- Dannach wird synchronisiert (Join)
	- Dann geht es sequentiell weiter
	
- mit `omp_get_thread_num()` kann man erkennen, welcher Thread gerade welchen Teil des Codes ausführt
- man kann in einer Parallelregion erneut eine Parallelregion öffnen (nested parallelism)
	- Das muss explizit aktiviert werden z. B. durch `omp_set_nested(1);
	- nicht jede Plattform oder Runtime unterstützt das effizient
		- manchmal wird verzichtet oder durch Tasks ersetzt

## Grenzen des Modells

- Threads leben nur temporär
- Synchronisierung erfolgt automatisch, man kann sie **nicht flexibel verzögern**
- Ist weniger geeignet
	- Bei sehr feingranularen Aufgaben führt **zu häufiges Fork/Join** zu spürbarem Overhead (z.B. bei <1000 Iterationen)
	- Ergebnisgesteurete Systeme (GUI, Server, Event Handler)
	- Rekursive Algorithmen mit unregelmäßiger Baumstruktur
	- Programme mit dynamischer Task-Erzeugung zur Laufzeit

## Probleme in der Praxis

- Parallelregion zu klein
	- Bsp.: 
		```cpp 
		    for (int i = 0; i < 100; ++i) {
		         #pragma omp parallel
		              do_work(i);
			}
		```
	- bei jedem Schleifendurchlauf wird das Thread-Team neu erzeugt und beendet (Overhead)
	- Lösung: Eine einzige Parallelregion außen herum und `#pragma omp for` verwenden.
- Race Conditions
	- Wenn mehrere Threads dieselbe Speicherstelle ohne Synchronisierung verändern → undefiniertes Verhalten
	- man muss sich selbst um `critical`, `atomic` oder `reduction` kümmern
- Ungleichmäßige Lastverteilung
	- Threads teilen sich Arbeit nach Default-Scheduling (static)
	- wenn Aufgaben unterschiedlich teuer sind, dann sind manche Threads früh fertig und andere müssen noch arbeiten
	- Lösung: `#pragma omp for schedule(dynamic)` oder `guided`
- Oversubscription durch nested parallelism
	- mehr Threads als CPU-Kerne
	- Lösung: Nur aktivieren, wenn wirklich nötig (`omp_set_nested(1)`), oder auf Tasks umstellen (siehe unten).

## Alternativen zum Fork-Join-Modell

### 1. **Task-basierte Parallelität (OpenMP Tasks)**

- Threads erzeugen keine Teams mehr, sondern **dynamische Aufgaben**.
    
- Gut für rekursive Strukturen (Divide-and-Conquer):
    ```cpp
    #pragma omp parallel {
        #pragma omp single
		{
			#pragma omp task
			foo();
			
			#pragma omp task
			bar();
		 }
	 }
    ```
    

### 2. **Intel TBB (Threading Building Blocks)**

- **Task-basiertes C++ Framework**, nutzt Work Stealing.    
- Threads leben dauerhaft, Aufgaben werden effizient verteilt.
- Gut geeignet für **dynamische und rekursive Algorithmen**.

### 3. **C++ Standard-Library (`std::async`, `std::thread`)**

- Mehr Kontrolle, aber auch mehr Verantwortung.
- Keine automatische Synchronisation, keine Worksharing-Konstrukte.
    

### 4. **GPU-Programmierung (CUDA, OpenCL)**

- Für massiv parallele Berechnungen.    
- Fork-Join dort nur als Startpunkt – es geht v.a. um Datenparallelität auf tausenden Threads.

## Fazit
- Das Fork-Join-Modell ist ein leistungsfähiges Modell, das sich ideal eignet für strukturierte Parallelisierung auf Shared-Memory-Systemen
- Allerdings ist es Hilfreich zu wissen, wie und wann man es einsetzen sollte und wann man zu anderen, flexibleren Alternativen greift