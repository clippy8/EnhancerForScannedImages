- `pi_monte_carlo.cpp` iteriert in sequentieller Version über 100 Millionen Zufallspunkte
- Parallelisierung mit OpenMP
	- Jeder Thread erhält einen eigenen Zufallsgenerator und bearbeitet unabhängig einen Teil der Punkte.
## Zusammenfassung der  Ergebnisse (Monte-Carlo Pi)

|Threads|Pi-Wert|Laufzeit (s)|
|---|---|---|
|1|3.14176|1.28366|
|2|3.14172|0.64534|
|4|3.14182|0.33368|
|8|3.14198|0.18632|
# Bewertung der Ergebnisse
- **Sehr gute Skalierung**: Nahezu lineare Beschleunigung von 1.28s → 0.18s.
- **Pi-Wert bleibt stabil**, kleine Abweichungen (typisch für Montecarlo) 
    
- Die Parallelisierung  korrekt umgesetzt, auch durch:
    - Lokale Trefferzählung (`hits_local`)
    - Eigener Zufallsgenerator pro Thread (`omp_get_thread_num()` als Seed)
    - Sicheres Aufsummieren mit `#pragma omp atomic`