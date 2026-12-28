#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

/**
 * Teilt eine Datei mit Dezimalstellen von π (ohne "3." davor) in kleine Stücke für den Browser.
 *   pack PI.TXT digits
 * Stück n deckt die Stellen n·CORE + 1 bis (n + 1)·CORE ab, dazu BEFORE Stellen davor und AFTER danach.
 * So reicht für jeden Ausschnitt eine einzige Datei. Vor der ersten und nach der letzten Stelle stehen Nullen.
 * Je zwölf Ziffern werden zu fünf Bytes: vier Gruppen zu drei Ziffern, jede 10 Bit, das höchste Bit zuerst.
 */
constexpr std::int64_t CORE = 1'200'000, BEFORE = 24'000, AFTER = 1'200, SIZE = BEFORE + CORE + AFTER;

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "pack PI.TXT ORDNER\n";
        return 2;
    }
    std::ifstream in(argv[1], std::ios::binary | std::ios::ate);
    const std::int64_t total = in.tellg();
    std::int64_t pieces = 0;
    for (; pieces * CORE < total; ++pieces) {
        const std::int64_t first = pieces * CORE - BEFORE;
        const std::int64_t from = std::max<std::int64_t>(first, 0), to = std::min(first + SIZE, total);
        std::string text(SIZE, '0');
        in.seekg(from);
        if (!in.read(&text[from - first], to - from)) {
            std::cerr << "Lesefehler\n";
            return 1;
        }
        std::vector<char> packed;
        packed.reserve(SIZE / 12 * 5);
        for (std::int64_t i = 0; i < SIZE; i += 12) {
            std::uint64_t bits = 0;
            for (int k = 0; k < 12; k += 3)
                bits = bits << 10 | static_cast<std::uint64_t>((text[i + k] - '0') * 100 + (text[i + k + 1] - '0') * 10 + text[i + k + 2] - '0');
            for (int shift = 32; shift >= 0; shift -= 8) packed.push_back(static_cast<char>(bits >> shift));
        }
        char name[32];
        std::snprintf(name, sizeof name, "/%04lld.bin", static_cast<long long>(pieces));
        std::ofstream(argv[2] + std::string(name), std::ios::binary).write(packed.data(), static_cast<std::streamsize>(packed.size()));
    }
    std::cout << total << " Stellen in " << pieces << " Dateien\n";
}
