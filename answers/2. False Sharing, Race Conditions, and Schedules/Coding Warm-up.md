## Aufgabe 1 
**Ziel:**  
Ein Programm zur Berechnung von π enthält einen Race-Condition-Bug, da mehrere Threads gleichzeitig auf eine globale Variable (`pi`) schreiben.

wie kann man das fixen
- lokale Summe pro Thread berechnen
- Zugriff auf pi mit `std::mutex` absichern
- `mutex.lock()` und `mutex.unlock()` um kritische Sektion zu schützen

**Ergebnis:**
- Kein Datenverlust mehr (kein "Lost Update").
- Das Ergebnis für π ist stabil und korrekt.

## Aufgabe 2

**Ziel:**  
Ein Programm denoised eine Liste von Bildern, wobei der Aufwand pro Bild sehr unterschiedlich ist (unbalanced workload).

wie kann man das fixen
- Statt `schedule(static)`, wurde `schedule(dynamic, 1)` eingesetzt.
- Dadurch holt sich jeder Thread nacheinander ein Bild und bleibt aktiv, solange Arbeit da ist.

**Ergebnis:**

- Schneller (~0.22 s statt ~0.42 s bei statischem Schedule).
- Threads sind besser ausgelastet, keine lange Leerlaufzeit.
    

## Aufgabe 3: Mit Schedules experimentieren

**Ziel:**  
Verstehen, wie sich Schedules auf die Performance auswirken, speziell durch unpassende Einstellungen.

**Was wurde gemacht:**

- absichtlich einen ungünstigen Schedule verwenden
    
    `#pragma omp parallel for schedule(static, 16)`
    
- Dadurch erhielt jeder Thread große, feste Blöcke an Bildern – das führt zu schlechter Verteilung.
    

**Ergebnis:**

- **Längere Laufzeit** (~0.42 s), da einige Threads mehr zu tun haben als andere.
- Veranschaulicht, wie wichtig **Chunk-Größe** und **Scheduling-Strategie** sind.
