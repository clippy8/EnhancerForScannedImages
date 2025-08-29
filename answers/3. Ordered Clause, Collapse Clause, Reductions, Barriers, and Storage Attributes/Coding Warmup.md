## Teil 1: Vergleich der parallelen und seriellen Version

## Ergebnisse
- seriell: 0.27861 Sekunden
- parallel: 0.047986 Sekunden
- beide Versionen liefern denselben Wert (präzision erhalten geblieben)

## Analyse
- Es musste nur eine einzige Zeile hinzugefügt werden
- Performancegewinn ohne zusätzlichen Verwaltungsaufwand (kein Lock, keine explizite Threadverteilung)
- Schleifeniteration ist perfekt parallelisierbar, da es zwischen den Iterationen keine Abhängigkeiten gibt (Datenparallelität)
- `reduction(+:sum)` sorgt dafür, dass die Variable `sum` Thread-sicher zusammengeführt wird


## Teil 2: Mandelbrot – Vergleich und OpenMP-Optimierung

## Ergebnisse
- 4,4 Sekunden statt 23,2 Sekunden

## Analyse
- neue Version wurde parallelisiert mit `#pragma omp parallel for collapse(2)`
	- gleichmäßige Lastverteilung auf Threads, weil beide Schleifen zu einer 1d Schleife mit width x height Iterationen zusammengeführt werden
- Zuerst Rechnen (parallel) und dann Schreiben (seriell) -> bessere CPU und IO Auslastung
- IO-Zugriff findet nicht mehr direkt in der Datei statt, sondern wird in vector gespeichert und danach wird 1x geschrieben dies ist deutlich effizienter
- collapse(2) zur besseren Lastverteilung
- Pixelwerte werden erst berechnet und dann gespeichert