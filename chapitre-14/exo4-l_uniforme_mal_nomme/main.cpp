#include <iostream>
#include <string>
#include <vector>

int main() {
    long long cx = 0, cy = 0, z = 1;
    int n = 0;
    std::cin >> cx >> cy >> z >> n;

    int justes = 0, oubliees = 0, abimees = 0;
    std::vector<std::string> lignes;
    for (int i = 0; i < n; i++) {
        std::string nom, sens;
        int c = 0;
        std::cin >> nom >> c;
        std::vector<long long> v(static_cast<size_t>(c));
        for (auto& x : v) std::cin >> x;
        std::cin >> sens;

        // Valeurs justes : la scène connaît le sens.
        std::vector<long long> juste = v;
        if (sens == "POSITION" && c >= 2) {
            juste[0] = (v[0] - cx) * z;
            juste[1] = (v[1] - cy) * z;
        } else if (sens == "TAILLE" && c >= 2) {
            juste[0] = v[0] * z;
            juste[1] = v[1] * z;
        }

        // Valeurs du RHI : il ne connaît que le nom.
        std::vector<long long> rhi = v;
        bool applique = false;
        if (nom == "uDecalage" && c == 2) {
            rhi[0] = (v[0] - cx) * z;
            rhi[1] = (v[1] - cy) * z;
            applique = true;
        } else if (nom == "uEchelle" && c == 2) {
            rhi[0] = v[0] * z;
            rhi[1] = v[1] * z;
            applique = true;
        }

        std::string verdict;
        if (rhi == juste) {
            verdict = "JUSTE";
            justes++;
        } else if (!applique) {
            verdict = "OUBLIEE";
            oubliees++;
        } else {
            verdict = "ABIMEE";
            abimees++;
        }
        std::cout << nom;
        for (long long x : rhi) std::cout << ' ' << x;
        std::cout << ' ' << verdict << '\n';
    }
    std::cout << "JUSTES " << justes << '\n';
    std::cout << "OUBLIEES " << oubliees << '\n';
    std::cout << "ABIMEES " << abimees << '\n';
    return 0;
}
