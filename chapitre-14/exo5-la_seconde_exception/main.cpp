#include <iostream>
#include <string>
#include <vector>

struct Valeurs {
    long long x, y, ex, ey;
    bool operator==(const Valeurs& o) const {
        return x == o.x && y == o.y && ex == o.ex && ey == o.ey;
    }
};

int main() {
    long long cx = 0, cy = 0, z = 1;
    int f = 0;
    std::cin >> cx >> cy >> z >> f;
    bool camera = false, depl = false, zoom = false;
    for (int i = 0; i < f; i++) {
        std::string d;
        std::cin >> d;
        if (d == "IGNORER_CAMERA") camera = true;
        if (d == "IGNORER_DEPLACEMENT") depl = true;
        if (d == "IGNORER_ZOOM") zoom = true;
    }

    int n = 0;
    std::cin >> n;
    int faux = 0;
    bool besoinTout = false;
    bool besoinRien = false, besoinZoom = false, besoinDepl = false;
    for (int i = 0; i < n; i++) {
        std::string nom, besoin;
        Valeurs o{};
        std::cin >> nom >> besoin >> o.x >> o.y >> o.ex >> o.ey;

        bool veutDepl = (besoin == "TOUT" || besoin == "DEPLACEMENT");
        bool veutZoom = (besoin == "TOUT" || besoin == "ZOOM");
        if (besoin == "TOUT") besoinTout = true;
        if (besoin == "RIEN") besoinRien = true;
        if (besoin == "ZOOM") besoinZoom = true;
        if (besoin == "DEPLACEMENT") besoinDepl = true;

        Valeurs juste = o;
        if (veutDepl) { juste.x -= cx; juste.y -= cy; }
        if (veutZoom) { juste.x *= z; juste.y *= z; juste.ex *= z; juste.ey *= z; }

        // Drapeaux posés par la scène, seulement s'ils sont connus.
        bool pCamera = false, pDepl = false, pZoom = false;
        if (besoin == "RIEN") {
            if (camera) pCamera = true;
            else if (depl && zoom) { pDepl = true; pZoom = true; }
        } else if (besoin == "ZOOM") {
            if (depl) pDepl = true;
        } else if (besoin == "DEPLACEMENT") {
            if (zoom) pZoom = true;
        }

        Valeurs rhi = o;
        if (!(pCamera || pDepl)) { rhi.x -= cx; rhi.y -= cy; }
        if (!(pCamera || pZoom)) { rhi.x *= z; rhi.y *= z; rhi.ex *= z; rhi.ey *= z; }

        bool juteOk = (rhi == juste);
        if (!juteOk) faux++;
        std::cout << nom << ' ' << rhi.x << ' ' << rhi.y << ' ' << rhi.ex << ' ' << rhi.ey
                  << ' ' << (juteOk ? "JUSTE" : "FAUX") << '\n';
    }
    (void)besoinTout;

    // Plus petit sous-ensemble de {CAMERA, DEPLACEMENT, ZOOM} qui exprime tous les besoins présents.
    int meilleur = 3;
    for (int s = 0; s < 8; s++) {
        bool c = s & 1, d = s & 2, zz = s & 4;
        bool ok = true;
        if (besoinRien && !(c || (d && zz))) ok = false;
        if (besoinZoom && !d) ok = false;
        if (besoinDepl && !zz) ok = false;
        if (ok) {
            int taille = (c ? 1 : 0) + (d ? 1 : 0) + (zz ? 1 : 0);
            if (taille < meilleur) meilleur = taille;
        }
    }

    std::cout << "FAUX " << faux << '\n';
    std::cout << "CHAMPS " << f << '\n';
    std::cout << "CHAMPS NECESSAIRES " << meilleur << '\n';
    return 0;
}
