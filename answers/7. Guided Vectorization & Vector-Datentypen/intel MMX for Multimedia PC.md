## 1. MMX-Technologie als SIMD-Erweiterung für Multimedia
- Allgemein fand ich die Architektur und das Design von MMX (Multimedia Extensions) interessant, weil es als SIMD-Erweiterung für Intel-Prozessoren Dient. Das Ganze ist besonders interessant, um kleine Daten gut parallel verarbeiten zu können (z.B.: 8 Bit Pixel und 16 Bit Audiosamples) Das Ganze kann sich als Effizienzsteigerung herausstellen, da 32‑ oder 64‑Bit-CPUs beim Umgang mit solchen Daten unterfordert waren.
- MMX erlaubt eine "Packed Data Verarbeitung", also mehrere Datenwerte werden in einem 64‑Bit‑Register gespeichert und parallel beeinflusst. Dabei gibt es 4 Datentypen
	- Packed Byte (8 × 8 Bit)
	- Packed Word (4 × 16 Bit)
	- Packed Doubleword (2 × 32 Bit)
	- Quadword (1 × 64 Bit)
- Das Ganze ist vollständig abwärtskompatibel zu bestehenden Betriebssystemen und Software, da keine neuen Register eingeführt wurden, sondern es werden die unteren 64 Bit der bestehenden FPU-Register für MMX genutzt (MM0–MM7). Dabei haben die Entwickler darauf geachtet, dass sich MMX-Daten in FPU-Registern wie ungültige Floating-Point-Zahlen verhalten. Somit wurden Fehlinterpretationen und Fehler ausgeschlossen
- Gleichzeitig ist MMX 100-300% schneller auf Kernalgorithmen und es könnte 50–100 % Performance-Gewinn auf Anwendungsebene bringen

## 2. Parallele Bild- und Grafikverarbeitung mit MMX

- eine konkrete Anwendung von MMX gibt es in der Bild- und Grafikverarbeitung. Dabei werden besonders Operationen wie Alpha Blending, Image Compositing, Fade-In/Fade-Out, Sprite Overlay, Farbreduktion mit saturierender Arithmetik, Matrix-Transposition optimiert.
- Bildverarbeitungstechniken profitieren besonders stark von MMX, weil sie:
	- datenparallel sind,
	- kleine Datentypen nutzen (Pixel, Farbkanäle),
	- und engschleifige Rechenkerne haben – perfekt für SIMD.

- Image Compositing
	- Es werden 2 Bilder miteinander kombiniert, zum Beispiel bei einem Fade-Effekt
	- Die Gleichung A * fade + B * (1 - fade)  wird durch MMX-Instruktionen wie psubw, pmulhw, paddw, packuswb effizient auf mehreren Pixeln gleichzeitig ausgeführt
	- Es werden 8-Bit-Pixelwerte zunächst auf 16 Bit erweitert (unpacking), verarbeitet, und dann wieder auf 8 Bit reduziert (packing)
- Ein anderer Anwendungsfall ist die Matrix-Transposition, weil sie für JPEG-Dekompression erforderlich ist. Es wird `punpcklwd` und `punpckldq` genutzt um Zeilen und Spalten im Speicher umzudrehen, was ohne SIMD sehr Speicherintensiv wäre

