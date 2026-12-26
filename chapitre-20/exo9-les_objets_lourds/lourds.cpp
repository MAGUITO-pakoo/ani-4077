#include <iostream>
#include <string>

int main() {
    long long prixDessin = 0, prixTriangle = 0;
    int n = 0;
    std::cin >> prixDessin >> prixTriangle >> n;

    long long sommeSans = 0, sommeAvec = 0;
    for (int i = 0; i < n; i++) {
        std::string nom, forme;
        long long triangles = 0, total = 0, visibles = 0;
        std::cin >> nom >> forme;
        if (forme == "CUBE") {
            triangles = 12;
        } else {
            long long m = 0, p = 0;
            std::cin >> m >> p;
            triangles = 2 * m * p; // une sphère de m méridiens et p parallèles
        }
        std::cin >> total >> visibles;

        long long parDessin = prixDessin + triangles * prixTriangle;
        long long sans = total * parDessin;
        long long avec = visibles * parDessin;
        long long part = (parDessin == 0) ? 0 : triangles * prixTriangle * 100 / parDessin;

        sommeSans += sans;
        sommeAvec += avec;
        std::cout << nom << " TRIANGLES " << triangles << " PAR-DESSIN " << parDessin
                  << " PART-TRIANGLES " << part << " SANS " << sans << " AVEC " << avec
                  << " GAIN " << sans - avec << '\n';
    }
    std::cout << "IMAGE SANS " << sommeSans << " AVEC " << sommeAvec << " GAIN "
              << sommeSans - sommeAvec << '\n';
    return 0;
}
