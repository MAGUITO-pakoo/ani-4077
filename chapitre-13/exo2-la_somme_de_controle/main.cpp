#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Image {
    int largeur = 0;
    int hauteur = 0;
    std::vector<int> octets;
};

static Image lireImage() {
    Image img;
    std::string mot;
    std::cin >> mot >> img.largeur >> img.hauteur;
    size_t total = static_cast<size_t>(img.largeur) * static_cast<size_t>(img.hauteur) * 3;
    img.octets.resize(total);
    for (size_t i = 0; i < total; i++) std::cin >> img.octets[i];
    return img;
}

static std::string enTete(const Image& img) {
    return "P6\n" + std::to_string(img.largeur) + " " + std::to_string(img.hauteur) + "\n255\n";
}

static unsigned long long adler(const Image& img, unsigned long long& nb) {
    unsigned long long a = 1, b = 0;
    nb = 0;
    const std::string h = enTete(img);
    for (char c : h) {
        a = (a + static_cast<unsigned char>(c)) % 65521ULL;
        b = (b + a) % 65521ULL;
        nb++;
    }
    for (int o : img.octets) {
        a = (a + static_cast<unsigned long long>(o)) % 65521ULL;
        b = (b + a) % 65521ULL;
        nb++;
    }
    return b * 65536ULL + a;
}

int main() {
    Image a = lireImage();
    Image b = lireImage();
    unsigned long long na = 0, nb = 0;
    unsigned long long sa = adler(a, na);
    unsigned long long sb = adler(b, nb);

    std::printf("A TAILLE %d %d OCTETS %llu SOMME %08llx\n", a.largeur, a.hauteur, na, sa);
    std::printf("B TAILLE %d %d OCTETS %llu SOMME %08llx\n", b.largeur, b.hauteur, nb, sb);
    std::printf("IDENTIQUES %s\n", sa == sb ? "OUI" : "NON");

    if (a.largeur != b.largeur || a.hauteur != b.hauteur) {
        std::printf("DIFFERENCES TAILLE\n");
        std::printf("PREMIERE AUCUNE\n");
        return 0;
    }

    int diff = 0;
    int px = -1, py = -1;
    for (int y = 0; y < a.hauteur; y++) {
        for (int x = 0; x < a.largeur; x++) {
            size_t i = (static_cast<size_t>(y) * static_cast<size_t>(a.largeur) + static_cast<size_t>(x)) * 3;
            if (a.octets[i] != b.octets[i] || a.octets[i + 1] != b.octets[i + 1] ||
                a.octets[i + 2] != b.octets[i + 2]) {
                if (diff == 0) { px = x; py = y; }
                diff++;
            }
        }
    }
    std::printf("DIFFERENCES %d\n", diff);
    if (diff == 0) std::printf("PREMIERE AUCUNE\n");
    else std::printf("PREMIERE %d %d\n", px, py);
    return 0;
}
