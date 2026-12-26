#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Un temps "16.47" se lit en centièmes : aucun flottant, aucun arrondi.
static long long centiemes(const std::string& s) {
    size_t p = s.find('.');
    std::string entier = (p == std::string::npos) ? s : s.substr(0, p);
    std::string frac = (p == std::string::npos) ? "" : s.substr(p + 1);
    while (frac.size() < 2) frac += '0';
    frac = frac.substr(0, 2);
    return std::stoll(entier) * 100 + std::stoll(frac);
}

static std::string formater(long long v, int decimales) {
    // v est en centièmes si decimales = 2, en millièmes si decimales = 3.
    long long base = (decimales == 2) ? 100 : 1000;
    std::string frac = std::to_string(v % base);
    while (static_cast<int>(frac.size()) < decimales) frac = "0" + frac;
    return std::to_string(v / base) + "." + frac;
}

int main() {
    long long A, K;
    int R = 0;
    std::cin >> A >> K >> R;

    if (R == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    bool aMediane = false;
    long long plusGrande = 0, plusPetite = 0;

    for (int k = 1; k <= R; k++) {
        int n = 0;
        std::cin >> n;
        std::vector<long long> temps(static_cast<size_t>(n));
        for (auto& t : temps) {
            std::string s;
            std::cin >> s;
            t = centiemes(s);
        }

        // On écarte les A premiers, puis on garde les K derniers de ce qui reste.
        long long reste = n - A;
        if (reste <= 0 || K <= 0) {
            std::cout << "SERIE " << k << " AUCUNE\n";
            continue;
        }
        long long garde = std::min(reste, K);
        std::vector<long long> gardees(temps.end() - garde, temps.end());
        std::sort(gardees.begin(), gardees.end());

        // Médiane en millièmes : pas besoin de flottant.
        size_t g = gardees.size();
        long long mediane;
        if (g % 2 == 1) {
            mediane = gardees[g / 2] * 10;
        } else {
            mediane = (gardees[g / 2 - 1] + gardees[g / 2]) * 5;
        }

        if (!aMediane) {
            plusGrande = plusPetite = mediane;
            aMediane = true;
        } else {
            plusGrande = std::max(plusGrande, mediane);
            plusPetite = std::min(plusPetite, mediane);
        }

        std::cout << "SERIE " << k << " GARDEES " << g << " MEDIANE " << formater(mediane, 3)
                  << " MIN " << formater(gardees.front(), 2) << " MAX "
                  << formater(gardees.back(), 2) << " DERNIERE " << formater(temps.back(), 2)
                  << '\n';
    }

    if (!aMediane) {
        std::cout << "ECART AUCUN\n";
    } else {
        long long ecart = plusGrande - plusPetite;
        std::cout << "ECART " << formater(ecart, 3) << " STABLE "
                  << (ecart * 20 <= plusPetite ? "OUI" : "NON") << '\n';
    }
    return 0;
}
