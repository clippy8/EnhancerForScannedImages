- Das Paper von Leiserson diskutiert die bevorstehende Leistungsstagnation von Computern durch das Ende von Moore’s Law. Gleichzeitig macht es auch deutlich, dass in Zukunft noch weiteres Performancepotential besteht. Dieses geschieht nicht mehr automatisch, sondern nur durch gezielte Optimierung auf mehreren Gebieten. 
- Bisher wurden die Fortschritte hauptsächlich durch Hardware-Innovationen wie der Miniaturisierung der Transistoren ("Bottom") erzielt. Diese Entwicklung wurde durch Moores Law beschrieben
- Aus Heutiger und Zukünftiger Sicht müssen Leistungsgewinne durch intelligente Optimierungen im "Top" geschehen. Dort liegt auch das größere Potential. Dies meint Software, Algorithmen und Hardware-Architektur
- Das Paper sagt aus, dass genau dieses Performancepotential nicht mehr automatisch geschieht , sondern nur durch gezielte Optimierung auf mehreren Ebenen. Besonders große Komponenten wie Browser, Datenbanksysteme oder Compiler werden Schlüsselrollen einnehmen, da sie tiefgreifende Änderungen bei vertretbarem Aufwand ermöglichen.


- Die gezeigte Abbildung "Performance gains after Moores Law ends" verdeutlicht diesen **Paradigmenwechsel**:

	- Performanceverbesserungen müssen aus Algorithm Engineering- Sicht aktiv gestaltet werden, und laufen nicht mehr "automatisch"
	- Komplexe Systemverbesserungen erfordern **interdisziplinäre Zusammenarbeit** zwischen Softwareentwicklung, Algorithmik und Hardwaredesign

Die Abbildung Teilt sich in 2 Bereiche auf : "The Top" und "The Bottom"
- The Bottom
	- war die frühere Hauptquelle für Performancegewinne
	- klassische Moores Law Skalierung durch Transistor-Miniaturisierung
		- bedeuted auch: Fortschritte waren automatisch und ein Stück weit vorhersehbar. Die Leistungszuwächse waren breit angelegt
- The Top
	- wird die zukünftige Leistungsquelle für Performance sein
	- besteht aus 3 Komponenten
		- **Software Performance Engineering**
			- Entfernung von Software-Bloat.
	        - Anpassung an Hardwaremerkmale (z.B. Vektoreinheiten, Parallelität).
		- **Algorithmen**
			- Neue effiziente Verfahren.
	        - Verbesserungen in neuen Domänen (z.B. Machine Learning).
	        - Theoretische Modelle für moderne Hardware.
		- **Hardware Streamlining**
			- Vereinfachung von Prozessorarchitekturen.
			- Domänenspezifische Hardware (z. B. GPUs, TPUs)
	- Die Fortschritte hier werden allerdings unregelmäßig geschehen
    - Zunehmend wichtiger bei heterogenen Systemen.
    - Abhängig von parallelen Änderungen auf mehreren Ebenen.
    - gezielte, kreative Optimierung erforderlich
	
Die Aussage ist also, dass früher Fortschritte im Bottom, also auf Hardwareebene automatisch für Performancegewinne gesorgt haben und früher der Haupttreiber für Fortschritte waren. Heute und in Zukunft liegt dieses Potential in den Ebenen darüber im Top, also in der Softwareoptimierung, den Algorithmen und der Hardwarestruktur. Diese Schichten müssen interdisziplinär zusammenarbeiten, damit der Speedup gebracht wird. Die Leistung des Systems wird heute nicht mehr nur durch bessere Hardware gesteigert, sondern durch intelligenter geschriebene Software. Dabei ist das Ziel die bestehende Hardware möglichst optimal und effizient zu nutzen.

## Das Ganze erreicht man durch

- Entfernen von **Software-Bloat**
- mehr Fokus auf Parallelisierung und Speicherhierarchie
- Abstimmung der Software auf Hardware (SIMD, AVX Instruktionen)
- neue Algorithmische Verfahren
	- weniger Rechenschritte pro Problem (geringerer Energie- und Zeitverbrauch)
	- Anpassung an moderne Hardware (parallelisierung, Cache-freundlichkeit)
	- neue Domänen (Machine Learning, Big Data, Graphverarbeitung)
- neue Hardwarearchitektur
	- Anstatt „immer komplexere CPUs“ zu bauen, wird die Hardware vereinfachter und spezialisiert