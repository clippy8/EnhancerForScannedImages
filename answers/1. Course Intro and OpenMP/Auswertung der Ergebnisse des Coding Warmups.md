- Ich habe 2 Testreihen ausgeführt

## Ohne Optimierung (`-O0` – Standard)

`OMP_NUM_THREADS=1 → 0.081s OMP_NUM_THREADS=2 → 0.077s OMP_NUM_THREADS=4 → 0.077s OMP_NUM_THREADS=8 → 0.077s`

- **Keine Verbesserung bei mehr Threads**, weil der Compiler nicht optimiert und wahrscheinlich auch keine Vektorisierung einsetzt

## Mit Optimierung (`-Ofast`)

`OMP_NUM_THREADS=1 → 0.028s OMP_NUM_THREADS=2 → 0.028s OMP_NUM_THREADS=4 → 0.028s OMP_NUM_THREADS=8 → 0.027s`

- **Optimierung bringt massiv Speedup**
- allerdings:
	- Parallelisierung bringt fast nichts mehr, weil der Compiler den Code so aggressiv optimiert, dass die CPU durch Vektorisierung und Pipelining schon sehr effizient arbeitet – schneller als die Thread-Verwaltungwirkt

## Fazit:
-  Thread-Skalierung bringt nur was, wenn der Compiler nicht bereits alles herausoptimiert
- Optimierungsflags wie `-Ofast` können entscheidend sein (vor allem in numerischer Mathematik und beim Algorithm Engineering) 
