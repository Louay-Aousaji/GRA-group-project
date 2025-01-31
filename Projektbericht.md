# Einleitung
In diesem Projekt wird ein Program entwickelt, der Farbbilder im PPM-Format (P6) in Graustufenbilder umwandelt ,danach eine Gammakorrektur anwendet. Die Ausgabe ist in P5-Format (Graustufen), was weniger Speicherplatz benötigt. Die Gammakorrektur verbessert die Bildqualität, indem sie Helligkeit und Details besser sichtbar macht. Durch das Projekt ist die Effizienz durch Optimierungen wie Lookup-Tabellen und Multithreading zu steigern.

# Lösungsansatz

## Grundidee

Die Lösung umfasst zwei Schritte: die Konvertierung von RGB-Werten in Graustufen und die Anpassung der Graustufenwerte durch Gammakorrektur, damit wird die Helligkeitsdarstellung an die menschliche Perzeption angepasst.
## Einlesen von P6 files:
Die Funktion `read_ppm` öffnet eine PPM-Datei und liest die Bilddaten ein. Zuerst wird das Dateiformat überprüft (nur "P6" wird unterstützt), dann werden Breite, Höhe und der maximale Pixelwert eingelesen. Kommentare und Leerzeichen werden übersprungen. Anschließend wird Speicher für die RGB-Daten allokiert und die Bilddaten in eingelesen. Die Funktion überprüft, ob die erwartete Datenmenge gelesen wurde, und gibt bei Fehlern `NULL` zurück. Bei Erfolg wird ein Pointer auf die Bilddaten zurückgegeben, die Datei geschlossen und die Bildinformationen ausgegeben.
Die Funktion ist darauf ausgelegt, nur das erste Bild in einer PPM-Datei zu lesen, auch wenn die Datei mehrere Bilder enthält.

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

#### Natürlicher Logarithmus $\ln(x)$ durch Taylor-Reihe

$$
\ln(1 + x) = x - \frac{x^2}{2} + \frac{x^3}{3} - \frac{x^4}{4} + \dots
$$

#### Exponentialfunktion $exp(x)$ durch Taylor-Reihe


$$
\exp(x) = 1 + x + \frac{x^2}{2!} + \frac{x^3}{3!} + \dots
$$

#### Potenzfunktion $x^y$ als Kombination von $ln$ und $exp$

$$
x^y = \exp(y \cdot  \ln(x))
$$

# Beschreibung der Versionen

void gamma_correct(const uint8_t* img, size_t width, size_t height,
                   float a, float b, float c, float gamma, uint8_t* result);
| Version | Optimierungsstufe    | Methode |
|---------|---------------------|--------------------------------------------------|
| **V0**  | Grundlegend        | Direkte Berechnung der Gamma-Korrektur pro Pixel |
| **V1**  | Verbesserte        | Verwendet eine **Lookup-Tabelle (LUT)** zur Beschleunigung der Gamma-Korrektur |
| **V2**  | Hoch optimiert     | Nutzt **Multithreading** mit LUT für parallele Verarbeitung |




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

---

### Version 2 (V2): Multithreading

- **Arbeitsweise:** Das Bild wird in Abschnitte aufgeteilt, die parallel von mehreren Threads verarbeitet werden. Jeder Thread führt die Graustufenkonvertierung und Gammakorrektur mit LUT für seinen Abschnitt unabhängig durch. Am Ende werden die Ergebnisse zusammengeführt.
- **Vorteile:**
  - Sehr schnelle Verarbeitung großer Bilder.
  - Optimale Nutzung moderner Mehrkernprozessoren.

# Performanzanalyse

## Performanz in Abhängigkeit von Gamma

Die Laufzeit der drei Implementierungen wurde auf einem i7-PC mit 12 Threads gemessen. Dabei wurden Gamma-Werte von 0 bis 100 getestet. Die Ergebnisse zeigen, dass V1 und V2 deutlich schneller sind als V0. Bei kleinen Bildern ist V1 oft effizienter, da Multithreading bei geringem Datenvolumen zusätzlichen Overhead erzeugt. Bei größeren Bildern profitiert V2 jedoch deutlich von der Parallelisierung.

## Performanz in Abhängigkeit von der Pixelanzahl

### Analyse der PPM-Bildverarbeitung

Zur Analyse wurden PPM-Bilder mit Pixelzahlen von **10.000 bis 60.000** in Schritten von **1.000** erstellt (*ppm_creator.py*) und getestet (*pixels_curve.c*).  

- **V0** zeigte die **schlechteste Leistung**, da alle Berechnungen **sequentiell** erfolgen.  
- **V1** war am **effizientesten**, da die **LUT-Zugriffe** sehr schnell sind (*Curve in Vortrag durch draw_pixels_curve.py*).  
- Bei **sehr großen Bildern** mit Millionen von Pixeln (*Curve in Vortrag*) übertraf **V2 schließlich V1**, da **Multithreading** für große Datenmengen am besten geeignet ist.  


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
- Implementierung Version V0
- Performanzanalyse: Testbilder generiert und Performanzkurven erstellt.
- Mathematische Berechnung von Potenzen
- Benchmarking
- Berichtserstellung

  

**Mohamed Guitouni**

  
  

**Karim Shaaban**
- Theoretischer Teil
- Korrektes Bildausgabeformat
- Debugging und Optimierungen
- Vortragsfolien
