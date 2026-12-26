#include <iostream>
#include <string>
#include <vector>

struct Plan {
    double a, b, c, d;
};

struct Noeud {
    int parent;
    std::string type;
    double x, y, z, r;
};

int main() {
    int p = 0;
    std::cin >> p;
    std::vector<Plan> plans(static_cast<size_t>(p));
    for (auto& pl : plans) {
        std::cin >> pl.a >> pl.b >> pl.c >> pl.d;
    }
    int n = 0;
    std::cin >> n;
    std::vector<Noeud> noeuds(static_cast<size_t>(n));
    for (auto& nd : noeuds) {
        std::cin >> nd.parent >> nd.type >> nd.x >> nd.y >> nd.z >> nd.r;
    }

    auto dehors = [&](const Noeud& nd) {
        for (const Plan& pl : plans) {
            if (pl.a * nd.x + pl.b * nd.y + pl.c * nd.z + pl.d < -nd.r) {
                return true;
            }
        }
        return false;
    };

    // À plat : chaque objet est testé, les groupes sont ignorés.
    long long testsPlat = 0, visiblesPlat = 0;
    for (const Noeud& nd : noeuds) {
        if (nd.type == "OBJET") {
            testsPlat++;
            if (!dehors(nd)) visiblesPlat++;
        }
    }

    // Hiérarchique : un nœud dont le parent est coupé est coupé, sans test.
    long long tests = 0, visibles = 0, epargnes = 0;
    std::vector<bool> coupe(noeuds.size(), false);
    for (size_t i = 0; i < noeuds.size(); i++) {
        const Noeud& nd = noeuds[i];
        if (nd.parent >= 0 && coupe[static_cast<size_t>(nd.parent)]) {
            coupe[i] = true;
            if (nd.type == "OBJET") epargnes++;
            continue;
        }
        if (nd.type == "GROUPE") {
            tests++;
            coupe[i] = dehors(nd);
        } else if (nd.type == "OBJET") {
            tests++;
            if (dehors(nd)) {
                coupe[i] = true;
            } else {
                visibles++;
            }
        }
        // Un pivot n'a pas de sphère : aucun test, il transmet la coupe à ses enfants.
    }

    std::cout << "PLAT TESTS " << testsPlat << " VISIBLES " << visiblesPlat << '\n';
    std::cout << "HIERARCHIQUE TESTS " << tests << " VISIBLES " << visibles << " EPARGNES "
              << epargnes << '\n';
    std::cout << "ECONOMIE " << testsPlat - tests << '\n';
    return 0;
}
