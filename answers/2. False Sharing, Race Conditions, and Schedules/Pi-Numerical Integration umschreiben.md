
**Ziel:**  
Die Schleife zur Berechnung von π soll nicht mehr manuell auf Threads verteilt werden, sondern per `#pragma omp parallel for` parallelisiert werden.

**Was wurde gemacht:**

- Die Schleife wurde mit `#pragma omp parallel for reduction(+:sum)` ersetzt.
    
- Kein `thread_id`, kein `num_threads` mehr notwendig.
    
- Parallelisierung ist übersichtlich, modern und OpenMP-konform.
    
**Ergebnis:**

- Pi korrekt berechnet.
    
- **Massive Beschleunigung** (~0.28 s → ~0.08 s).