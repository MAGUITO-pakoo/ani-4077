#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

static void fraction(long long a, long long b) {
    long long g = std::gcd(a, b);
    if (g == 0) g = 1;
    a /= g;
    b /= g;
    std::cout << a;
    if (b != 1) {
        std::cout << '/' << b;
    }
}

static long long puissanceDeux(long long v) {
    long long p = 1;
    while (p < v) p *= 2;
    return p;
}

int main() {
    long long C, cw, ch, m;
    int g = 0;
    std::cin >> C >> cw >> ch >> m >> g;

    std::map<char, int> indice;
    std::map<char, long long> pixels;
    for (int i = 0; i < g; i++) {
        std::string c;
        long long p;
        std::cin >> c >> p;
        if (indice.find(c[0]) == indice.end()) {
            indice[c[0]] = i;
            pixels[c[0]] = p;
        }
    }

    int l = 0;
    std::cin >> l;
    std::string reste;
    std::getline(std::cin, reste);
    std::vector<std::string> lignes;
    for (int i = 0; i < l; i++) {
        std::string s;
        std::getline(std::cin, s);
        if (!s.empty() && s.back() == '\r') s.pop_back();
        lignes.push_back(s);
    }
    int q = 0;
    std::cin >> q;
    std::vector<std::string> demandes(static_cast<size_t>(q));
    for (auto& s : demandes) std::cin >> s;

    // Les côtés de l'atlas sont des puissances de deux.
    long long R = (g + C - 1) / C;
    long long W = puissanceDeux(C * (cw + m));
    long long H = puissanceDeux(R * (ch + m));
    long long octets = W * H * 4;
    long long utile = 100LL * g * cw * ch / (W * H);

    std::cout << "ATLAS " << W << ' ' << H << " OCTETS " << octets << " UTILE " << utile << '\n';

    long long parPixel = 0, parCaractere = 0, parLigne = 0;
    for (int k = 0; k < l; k++) {
        long long n = 0, p = 0;
        for (char c : lignes[static_cast<size_t>(k)]) {
            auto it = pixels.find(c);
            if (c != ' ' && it != pixels.end()) {
                n++;
                p += it->second;
            }
        }
        parCaractere += n;
        parPixel += p;
        if (n > 0) parLigne++;
        std::cout << "LIGNE " << k + 1 << " CARACTERES " << n << " PIXELS " << p << '\n';
    }
    std::cout << "DESSINS PAR PIXEL " << parPixel << " PAR CARACTERE " << parCaractere
              << " PAR LIGNE " << parLigne << '\n';

    for (const std::string& s : demandes) {
        auto it = indice.find(s[0]);
        if (it == indice.end()) {
            std::cout << "UV " << s[0] << " ABSENT\n";
            continue;
        }
        long long i = it->second;
        long long x0 = (i % C) * (cw + m);
        long long y0 = (i / C) * (ch + m);
        std::cout << "UV " << s[0] << ' ';
        fraction(x0, W);
        std::cout << ' ';
        fraction(y0, H);
        std::cout << ' ';
        fraction(x0 + cw, W);
        std::cout << ' ';
        fraction(y0 + ch, H);
        std::cout << '\n';
    }
    return 0;
}
