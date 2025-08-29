## Caches Matter
der erste Abschnitt, den ich besonders Interessant fand war "1.5- CACHES MATTER" Hierbei wurde aufgezeigt, wie wichtig es ist sich mit der Zeit der Datenverschiebung, die im System stattfindet zu beschäftigen. Es wurde deutlich, warum sich L1 - L3 Caches lohnen um Zugriffe für Programme zu beschleunigen. Der Einfluss der Hardwarearchitektur hat also einen großen Einfluss auf die Tatsächliche Laufzeit des Algorithmus. Somit können sich 2 Algorithmen mit gleicher Komplexität um Faktoren wie 10x Unterscheiden, je nachdem wie Cache-freundlich sie implementiert sind.

Abbildung 1.6 zeigt, wie ein Programm (hier: hello) vom sekundären Speicher (Festplatte) in den Hauptspeicher (Main Memory) geladen wird.
Dabei liegt das ausführbare Programm zunächst auf der Disk und wird über den folgenden Weg in den Arbeitsspeicher übertragen:

Disk → Disk Controller → I/O-Bus → I/O-Bridge → Memory Bus → Hauptspeicher

Diese Datenbewegung ist sehr langsam, weil Festplatten deutlich höhere Latenzen haben als RAM oder Caches. Außerdem führt der Weg über mehrere Busse und Controller und der Transfer läuft über DMA (Direct Memory Access), der durch I/O Limits begrenzt ist.

Da das Programm zum ersten Mal geladen wird, können hier keine Caches helfen – es handelt sich um einen sogenannten Kaltstart (cold start). Erst nach dem Laden in den RAM können Caches aktiv werden: Wenn der Prozessor beginnt, den Programmcode auszuführen, werden oft Codeblöcke automatisch in den L1- oder L2-Cache vorgeladen.

In Abbildung 1.7 ist der nächste Schritt dargestellt. Es befindet sich der String "hello world" im Hauptspeicher. Die CPU lädt die Daten via Memory Bus in ein Register und gibt diese über ein Systembus & I/O-Bridge an den Graphics Adapter und an das Display weiter. Dadurch erscheint der Text auf dem Bildschirm. Hierbei wird deutlich: Wenn der "hello world"- String im Cache liegt, kann die CPU ihn viel schneller an die Grafik- Hardware weitergeben. Wenn der String nicht gecached ist, muss die CPU erst auf den RAM oder auf die Festplatte warten. Dies ist viel langsamer und bremst alles aus. Deshalb versuchen moderne CPUs möglichst viel vorauszuladen und lokal zu arbeiten.

Insgesamt zeigt sich, dass ein Großteil der Zeit nicht für das Rechnen, sondern für das Datenverschieben benötigt wird. Es wird deutlich, dass Ladeoperationen (Abbildung 1.6) langsam sind und sobald diese Daten mehrfach verwendet werden, sind Caches entscheident für die Performance. Eine Effiziente Speicherhierarchie-Nutzung ist ein zentrales Thema im hardwarenahen Programmieren und Algorithm Engineering.

## Speicher als Hierarchie – Abschnitt 1.6
Der nächste für mich besonders Interessante Abschnitt war: "1.6. STORAGE DEVICES FORM A HIERARCHY", der aufzeigt, dass Speicher in Ebenen also hierarchisch organisiert ist. Dabei macht das entsprechende Schaubild diese Speicherpyramide besonders anschaulich. Diese Hierarchie ist so organisiert, dass nach oben hin der Speicher schneller , kleiner und teurer pro Byte wird. nach unten hin wird es günstiger, aber deutlich langsamer.Die Obere Ebene (L0) ist das Register. Diese sitzen direkt in der CPU und sind somit extrem schnell zugänglich.Es folgen die L1-L3 Caches, die zwar immer größer, aber auch immer langsamer werden. Danach folgt der DRAM (Hauptspeicher), der bereits ein vielfaches langsamer ist als Caches und am größten, bzw. am langsamsten sind die Lokale Festplatte(z.B. SSD/HDD) und dannach der Netzwerkspeicher (Server, Cloud). Dabei wird die Cache-Funktion zwischen den Ebenen deutlich: Jede Stufe dient als schneller Zwischenspeicher (Cache) für die darunterliegende. Zum Beispiel speichert der RAM Daten aus der Festplatte zwischen, während Caches Daten aus dem RAM vorhalten, und die Register wiederum Daten aus den Caches. 

## praktische Relevanz
Mit diesem Wissen können Entwickler durch Cache-bewusstes Programmieren sowohl die Performance stark verbessern, als auch Speicher- und Kosteneffiziente (Energie -und Ressourceneffizienz) Programme erstellen. 

