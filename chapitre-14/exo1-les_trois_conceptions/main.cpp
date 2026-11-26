#include <iostream>
#include <string>
#include <vector>

struct Objet {
    bool monde = false;
    long long x = 0, y = 0, ex = 0, ey = 0;
};

static const long long MODULO = 1000003;

static Objet appliquer(const Objet& o, long long cx, long long cy, long long z) {
    Objet r = o;
    r.x = (o.x - cx) * z;
    r.y = (o.y - cy) * z;
    r.ex = o.ex * z;
    r.ey = o.ey * z;
    return r;
}

static long long somme(const std::vector<Objet>& objets) {
    long long total = 0;
    for (size_t i = 0; i < objets.size(); i++) {
        const Objet& o = objets[i];
        long long k = static_cast<long long>(i) + 1;
        long long terme = k * (o.x + 3 * o.y + 5 * o.ex + 7 * o.ey);
        total = (total + terme) % MODULO;
    }
    if (total < 0) total += MODULO;
    return total;
}

static bool egaux(const Objet& a, const Objet& b) {
    return a.x == b.x && a.y == b.y && a.ex == b.ex && a.ey == b.ey;
}

int main() {
    long long cx = 0, cy = 0, z = 1;
    long long n = 0;
    std::cin >> cx >> cy >> z >> n;

    std::vector<Objet> origine, scene, rhi, bogue;
    for (long long i = 0; i < n; i++) {
        std::string nature;
        Objet o;
        std::cin >> nature >> o.x >> o.y >> o.ex >> o.ey;
        o.monde = (nature == "MONDE");
        origine.push_back(o);
        Objet a = appliquer(o, cx, cy, z);
        scene.push_back(o.monde ? a : o);
        rhi.push_back(o.monde ? a : o);  // l'exception est posée sur chaque INTERFACE
        bogue.push_back(a);
    }

    long long s1 = somme(scene), s2 = somme(rhi), s3 = somme(bogue);
    long long deplacees = 0;
    for (size_t i = 0; i < scene.size(); i++) {
        if (!egaux(scene[i], bogue[i])) deplacees++;
    }

    std::cout << "SCENE " << s1 << '\n';
    std::cout << "RHI " << s2 << '\n';
    std::cout << "RHI-BOGUE " << s3 << '\n';
    std::cout << "SCENE ET RHI " << (s1 == s2 ? "IDENTIQUES" : "DIFFERENTES") << '\n';
    std::cout << "SCENE ET RHI-BOGUE " << (s1 == s3 ? "IDENTIQUES" : "DIFFERENTES") << '\n';
    std::cout << "DEPLACEES " << deplacees << '\n';
    return 0;
}
