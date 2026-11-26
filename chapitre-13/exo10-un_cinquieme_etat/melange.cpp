#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Transparent {
    std::string nom;
    long long z = 0, v = 0, a = 0;
};

static long long facteur(const std::string& f, long long a) {
    if (f == "UN") return 100;
    if (f == "ZERO") return 0;
    if (f == "ALPHA") return a;
    return 100 - a;  // UNMOINSALPHA
}

static long long melanger(const std::vector<Transparent>& ordre, long long depart,
                          long long profondeur, const std::string& src, const std::string& dst) {
    long long pixel = depart;
    for (const Transparent& t : ordre) {
        if (!(t.z < profondeur)) continue;  // caché : ne compte dans aucun mélange
        long long fs = facteur(src, t.a);
        long long fd = facteur(dst, t.a);
        pixel = (t.v * fs + pixel * fd) / 100;
        if (pixel > 255) pixel = 255;
    }
    return pixel;
}

int main() {
    std::string src, dst;
    std::cin >> src >> dst;

    long long n = 0;
    std::cin >> n;
    long long pixel = 0, profondeur = 100;
    for (long long i = 0; i < n; i++) {
        long long z = 0, v = 0;
        std::cin >> z >> v;
        if (z < profondeur) { pixel = v; profondeur = z; }
    }
    std::cout << "OPAQUE " << pixel << ' ' << profondeur << '\n';

    long long m = 0;
    std::cin >> m;
    std::vector<Transparent> frag(static_cast<size_t>(m));
    for (auto& t : frag) std::cin >> t.nom >> t.z >> t.v >> t.a;

    long long caches = 0;
    for (const auto& t : frag) if (!(t.z < profondeur)) caches++;

    std::vector<Transparent> inverse(frag.rbegin(), frag.rend());
    std::vector<Transparent> arriere = frag;
    std::stable_sort(arriere.begin(), arriere.end(),
                     [](const Transparent& a, const Transparent& b) { return a.z > b.z; });

    long long r1 = melanger(frag, pixel, profondeur, src, dst);
    long long r2 = melanger(inverse, pixel, profondeur, src, dst);
    long long r3 = melanger(arriere, pixel, profondeur, src, dst);

    std::cout << "DONNE " << r1 << '\n';
    std::cout << "INVERSE " << r2 << '\n';
    std::cout << "ARRIERE AVANT " << r3 << '\n';
    std::cout << "ORDRE COMPTE " << (r1 != r2 ? "OUI" : "NON") << '\n';
    std::cout << "CACHES " << caches << '\n';
    return 0;
}
