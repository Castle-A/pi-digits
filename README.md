# π, eine Milliarde Stellen

Die erste Milliarde Dezimalstellen von π in kleinen Dateien, aus denen ein Browser jeden Ausschnitt lesen kann. [Pi Finder](https://github.com/Castle-A/pi_finder_cpp) zeichnet damit Porträts aus genau den Ziffern, zwischen denen ein Geburtsdatum steht.

Berechnet mit dem C++-Programm aus Pi Finder (Reihe der Brüder Chudnovsky, GMP).

## Aufbau

| | |
| --- | --- |
| Dateien | `digits/0000.bin` bis `digits/0833.bin`, je 510.500 Bytes |
| Eigene Stellen je Datei | 1.200.000 |
| Zusätzlich davor und danach | 24.000 und 1.200 |
| Packung | 12 Ziffern in 5 Bytes: vier Gruppen zu drei Ziffern, je 10 Bit, das höchste Bit zuerst |

Die Dateien überlappen sich mit Absicht. Für einen Ausschnitt genügt immer eine einzige, auch wenn das Datum am Rand liegt. Der Server erfährt dadurch nur, in welchem Stück von 1,2 Millionen Stellen gesucht wird. Darin stehen Dutzende Geburtsdaten.

Die Stelle `p` (ab 1 gezählt) steht in der Datei `n = floor((p - 1) / 1200000)`, dort an der Ziffer `p - 1 - n * 1200000 + 24000` (ab 0 gezählt). Vor der ersten und nach der milliardsten Stelle stehen Nullen als Füllung.

## Selbst erzeugen

```sh
g++ -O2 -std=c++17 -o pack pack.cpp
./pack pi.txt digits
```

`pi.txt` enthält nur die Dezimalstellen, ohne `3.` davor.
