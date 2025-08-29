## Eigene Grafik - Erklärung
- In der Grafik sieht man, dass 2 Threads auf unterschiedliche Variablen zugreifen, die in der selben Cache-Line liegen. Dabei führt jeder Schreibzugriff zur Invalidation in der anderen CPU und es gibt unnötigen Synchronisationsaufwand. Dies führt zu massiven Leistungseinbrüchen


## Erklärung False Sharing
- tritt auf, wenn **mehrere Threads** auf **unterschiedliche Variablen** zugreifen, die jedoch im selben Cache-Line liegen
	- Diese Variablen haben nichts miteinander zu tun, liegen aber nah beieinander im Speicher
- tritt besonders in Arrays oder structs auf


## auftretende Probleme
- CPUs arbeiten heutzutage alle mit einem Cache-System, um Daten schneller zu verarbeiten. Dabei wird der Speicher in Cache-Lines aufgeteilt, die meistens 64 Byte groß sind.
	- Beispiel:
		- bei `int x[2];` liegen `x[0]` und `x[1]` direkt nebeneinander, also in derselben Cache Line
		- Wenn ein Thread ständig in `x[0]`und ein anderer ständig in `x[1]` schreibt, dann könnte man denken, dass Beide unabhängig arbeiten, aber der Cache denkt, sie arbeiten am selben Speicherblock. Dadurch muss ständig die Cache-Line zwischen den Caches der Threads hin und hergeschoben werden. Somit kommt es zu Performanceeinbußen, da die Threads sich gegenseitig blockieren (obwohl sie unabhängig voneinander funktionieren könnten) und es zu ständigem Speicherbus-Verkehr kommt.
		- Ein Thread schreibt --> CPU bekommt Cache-Line exklusiv
		- anderer Thread will schreiben --> merkt, dass CacheLine veraltet ist und läd alles neu. Bei jedem Zugriff wiederholt sich der Prozess

## Vermeidung von False Sharing
- Padding verwenden (zwischen Variablen 64 Byte Abstand einbauen)
- alignaas(64) nutzen - richtet Variable an Cache-Line-Grenzen aus
- Stuktur-Design ändern
	- Variablen so anordnen, dass Threads nicht nebeneinander arbeitende Daten Verwenden
- jedem Thread eigene private Variablen geben (Thread-Local Storage)