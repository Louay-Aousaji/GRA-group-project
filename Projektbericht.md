# Einleitung

In diesem Projekt wird ein Program entwickelt, der Farbbilder im PPM-Format (P6) in Graustufenbilder umwandelt ,danach eine Gammakorrektur anwendet. Die Ausgabe ist in P5-Format (Graustufen), was weniger Speicherplatz benötigt. Die Gammakorrektur verbessert die Bildqualität, indem sie Helligkeit und Details besser sichtbar macht. Durch das Projekt ist die Effizienz durch Optimierungen wie Lookup-Tabellen und Multithreading zu steigern.

# Lösungsansatz

## Grundidee

Die Lösung umfasst zwei Schritte: die Konvertierung von RGB-Werten in Graustufen und die Anpassung der Graustufenwerte durch Gammakorrektur, damit wird die Helligkeitsdarstellung an die menschliche Perzeption angepasst.

## Mathematische Grundlagen

### Graustufenkonvertierung

Die Graustufenberechnung basiert auf einer gewichteten Summe der RGB-Werte:

$$Q = \frac{0.299 \cdot R + 0.587 \cdot G + 0.114 \cdot B}{1.0}$$

Wir nutzen die Gewichtungsfaktoren, denn sie berücksichtigen die Empfindlichkeit des menschlichen Auges für die einzelnen Farben: Rot trägt am stärksten bei, Blau am wenigsten.

### Gammakorrektur

Gammakorrektur Formel:

$$Q' = \left( \frac{Q}{255} \right)^\gamma \cdot 255$$

Hierbei ist \(Q\) der ursprüngliche Graustufenwert, \(Q'\) der korrigierte Wert und $gamma$ ein Parameter, der die Anpassung steuert. Für gamma < 1werden dunkle Details hervorgehoben, während bei gamma > 1 helle Bereiche betont werden. Um die Berechnung effizienter zu gestalten, wird die Potenzfunktion durch Approximationsmethoden ersetzt, die Grundrechenarten nutzen.
### Ersetzung der Potenzfunktion

Da die Berechnung von $\left( \frac{Q}{255} \right)^\gamma$ direkt mittels Potenzfunktionen in C nicht erlaubt ist, wird eine Approximation, die nur Grundrechenarten nutzt implementiert.

#### Natürlicher Logarithmus $\ln(x)$ als Approximation

$$
\ln(1 + x) = x - \frac{x^2}{2} + \frac{x^3}{3} - \frac{x^4}{4} + \dots
$$

#### Exponentialfunktion $exp(x)$ als Approximation


$$
\exp(x) = 1 + x + \frac{x^2}{2!} + \frac{x^3}{3!} + \dots
$$

#### Potenzfunktion $x^y$ als Kombination von $ln$ und $exp$

$$
x^y = \exp(y \cdot  \ln(x))
$$

# Beschreibung der Versionen

### Version 0 (V0): Basisimplementierung

- **Arbeitsweise:** Jeder Pixel wird einzeln verarbeitet. Die RGB-Werte werden zu Graustufen konvertiert, und die Gammakorrektur wird mit einer approximierten Potenzfunktion berechnet.
- **Vorteile:** Einfache Implementierung.
- **Nachteile:** Langsame Verarbeitung, da alle Berechnungen sequentiell erfolgen.

---

### Version 1 (V1): Lookup-Tabelle (LUT)
Eine Lookup-Tabelle für die Gammakorrektur wird erstellt:

$$
\text{LUT}[i] = \left( \frac{i}{255} \right)^\gamma  \cdot  255  \quad  \text{für } i = 0, \dots, 255
$$
- **Arbeitsweise:** Eine Lookup-Tabelle speichert die Gammakorrekturwerte für alle möglichen Eingabewerte (0–255). Während der Verarbeitung wird der korrigierte Wert direkt aus der Tabelle abgerufen, anstatt ihn zu berechnen.
- **Vorteile:**
  - Deutliche Reduzierung der Laufzeit durch Wegfall der aufwendigen Berechnung.
  - Speicherbedarf der LUT beträgt nur 256 Byte.
- **Nachteile:**
  - Die LUT muss bei jedem neuen gamma-Wert neu berechnet werden.

---

### Version 2 (V2): Multithreading

- **Arbeitsweise:** Das Bild wird in Abschnitte aufgeteilt, die parallel von mehreren Threads verarbeitet werden. Jeder Thread führt die Graustufenkonvertierung und Gammakorrektur mit LUT für seinen Abschnitt unabhängig durch. Am Ende werden die Ergebnisse zusammengeführt.
- **Vorteile:**
  - Sehr schnelle Verarbeitung großer Bilder.
  - Optimale Nutzung moderner Mehrkernprozessoren.
- **Nachteile:**
  - Zusätzlicher Verwaltungsaufwand durch die Synchronisation und Verwaltung von Threads.

# Performanzanalyse

## Performanz in Abhängigkeit von Gamma

Die Laufzeit der drei Implementierungen wurde auf einem i7-PC mit 12 Threads gemessen. Dabei wurden Gamma-Werte von 0 bis 100 getestet. Die Ergebnisse zeigen, dass V1 und V2 deutlich schneller sind als V0. Bei kleinen Bildern ist V1 oft effizienter, da Multithreading bei geringem Datenvolumen zusätzlichen Overhead erzeugt. Bei größeren Bildern profitiert V2 jedoch deutlich von der Parallelisierung.

## Performanz in Abhängigkeit von der Pixelanzahl

Zur Analyse wurden PPM-Bilder mit Pixelzahlen von 10.000 bis 60.000 in Schritten von 1.000 herstellt und getestet. V0 zeigte die schlechteste Leistung, da alle Berechnungen sequentiell erfolgen. V1 war am effizientesten, da die LUT-Zugriffe sehr schnell sind(Curve in vortrag). Bei sehr großen Bildern mit Millionen von Pixel (Curve in vortrag) übertraf V2 schließlich V1(Multithreading ist am Besten für großen Datenmengen).

### Beispiel: Performanz bei großen Bildern
- Für ein Bild mit **6.450.000 Pixeln**:
  - V0: **0.377 Sekunden**
  - V1: **0.0082 Sekunden**
  - V2: **0.0046 Sekunden**

# Genauigkeit

Wir analysieren die Genauigkeit der Implementierungen durch Vergleich von Gammakorrekturwerte zwischen V0 und V1. V1 rundet die Graustufenwerte vor der Korrektur auf ganze Zahlen, wodurch minimale Unterschiede entstehen(V2 nutzt die selbe LUT Idee wie V1). Tests zeigen, dass der maximale Unterschied zwischen V0 und V1 ($gamma$ = 2.2\) bei höchstens 1 liegt, was in realen Bildern nicht bemerkbar ist.(Genauigkeit Curve in Vortrag)

| **$Q(x, y)$ (vor Runden)** | **$Q'(x, y)$ (V0)** | **$Q'(x, y)$ (V1)** | **Unterschied** |
|----------------------------|---------------------|---------------------|-----------------|
| 22.95                     | 1.00               | 1.00               | 0.00            |
| 94.35                     | 29.00              | 28.00              | 1.00            |
| 193.80                    | 139.00             | 140.00             | 1.00            |

# Zusammenfassung
Nach die Tests ist es deutlich, dass V1 bei kleineren Bildgrößen effizient bleibt, während V2 bei großen Bildern durch parallele Verarbeitung signifikant schneller ist. Diese Ergebnisse verdeutlichen die Vorteile von Optimierungen wie Lookup-Tabellen und Multithreading in der Bildverarbeitung.

## Arbeit der Teilnehmenden

**Louay Aousaji**
- Implementierung der Version V0
- Performanzanalyse: Testbilder generiert und Performanzkurven mit Python erstellt.
- Mathematische Berechnung von Potenzen
- Benchmarking
- Berichtserstellung

  

**Mohamed Guitouni**

  
  

**Karim Chaaban**