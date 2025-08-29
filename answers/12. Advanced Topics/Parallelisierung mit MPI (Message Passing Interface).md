
- MPI ist der de-facto Standard für verteilte Speicherarchitekturen (distributed-memory systems)
- wurde in den 1990er-Jahren standardisiert und ist heute in Version 4.0 verfügbar
- ist mit verschiedenen Implementierungen verfügbar: OpenMPI, MPICH, Intel MPI, MVAPICH
- besonders beliebt im High Performance Computing, Cluster, Supercomputer
- MPI-Programm besteht aus Prozessen, die über ein Netzwerk kommunizieren.
	- Netzwerk zwischen den Prozessen kann aus verschiedenen Knoten bestehen, jeder mit eigenem Speicher
	- Send-/Receive-Aufrufe `MPI_Send`, `MPI_Recv` oder kollektive Operationen (`MPI_Bcast`, `MPI_Reduce`, `MPI_Gather`).
	- Alle Prozesse erhalten durch `MPI_Comm_rank` ihre ID (Rank) innerhalb eines Communicators wie `MPI_COMM_WORLD`.
    

## Beispiel aus Vorlesung:

```cpp
MPI_Init(...);
int size;
MPI_Comm_size(MPI_COMM_WORLD, &size);
int rank;
MPI_Comm_rank(MPI_COMM_WORLD, &rank);
printf("Hallo von %d von %d\n", rank, size);
MPI_Finalize();
```
- startet mehrere Prozesse, bei denen jeder seine ID kennt und Ausgabe erzeugt


## wichtige Unterschiede zu Shared-Memory-Modellen (OpenMP):

- Speicherzugriff Distributed Memory und nicht geteilter Speicher
- Parallelisierung läuft über Prozesse und nicht über Threads
- Kommunikation findet manuell über send/Recv statt und nicht über gemeinsamen Speicher
	- manuelle Synchronisation und Datenverteilung, also mehr Planungsaufwand
	- 
- Ist besonders gut Skalierbar über viele Knoten, man ist also nicht Begrenzt auf einen Rechner (Tausende oder Millionen Prozesse möglich)



## Quellen:
- Vorlesungsunterlagen 
- [MPI Standard (mpi-forum.org)](https://www.mpi-forum.org/docs/)
- Gropp et al.: _Using MPI: Portable Parallel Programming with the Message-Passing Interface_, MIT Press