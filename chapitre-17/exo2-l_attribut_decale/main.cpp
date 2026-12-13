#include <iostream>
#include <string>
#include <vector>

struct Champ {
    std::string nom;
    int flottants;
    int debut;  // numéro du premier flottant du champ dans le sommet
};

struct Appel {
    int emplacement;
    int taille;
    std::string champ;
};

struct Entree {
    int emplacement;
    std::string nom;
    int composantes;
};

int main() {
    int nombreChamps = 0;
    std::cin >> nombreChamps;

    std::vector<Champ> champs(static_cast<size_t>(nombreChamps));
    int total = 0;
    for (auto& c : champs) {
        std::cin >> c.nom >> c.flottants;
        c.debut = total;
        total += c.flottants;
    }

    int nombreAppels = 0;
    std::cin >> nombreAppels;
    std::vector<Appel> appels(static_cast<size_t>(nombreAppels));
    for (auto& a : appels) {
        std::cin >> a.emplacement >> a.taille >> a.champ;
    }

    int nombreEntrees = 0;
    std::cin >> nombreEntrees;
    std::vector<Entree> entrees(static_cast<size_t>(nombreEntrees));
    for (auto& e : entrees) {
        std::cin >> e.emplacement >> e.nom >> e.composantes;
    }

    // Un flottant pèse 4 octets, sans remplissage.
    std::cout << "PAS " << 4 * total << '\n';
    for (const auto& c : champs) {
        std::cout << c.nom << " DECALAGE " << 4 * c.debut << '\n';
    }

    auto trouverChamp = [&](const std::string& nom) -> const Champ* {
        for (const auto& c : champs) {
            if (c.nom == nom) {
                return &c;
            }
        }
        return nullptr;
    };

    int justes = 0;
    int fautes = 0;

    for (const auto& e : entrees) {
        // Si plusieurs appels portent le même emplacement, seul le dernier compte.
        const Appel* appel = nullptr;
        for (const auto& a : appels) {
            if (a.emplacement == e.emplacement) {
                appel = &a;
            }
        }

        if (appel == nullptr) {
            std::cout << e.nom << " LIT CONSTANTE\n";
            fautes++;
            continue;
        }

        const Champ* champ = trouverChamp(appel->champ);
        int debut = (champ != nullptr) ? champ->debut : 0;

        std::cout << e.nom << " LIT";
        for (int k = 0; k < e.composantes; k++) {
            if (k < appel->taille) {
                int numero = debut + k;
                if (numero >= total) {
                    std::cout << " SUIVANT";
                } else {
                    // Le flottant numero appartient au champ qui le contient.
                    for (const auto& c : champs) {
                        if (numero >= c.debut && numero < c.debut + c.flottants) {
                            std::cout << ' ' << c.nom << '.' << (numero - c.debut);
                        }
                    }
                }
            } else {
                // Composante que l'appel ne fournit pas : 0, sauf la quatrième qui vaut 1.
                std::cout << ' ' << (k == 3 ? 1 : 0);
            }
        }
        std::cout << '\n';

        bool juste = (appel->taille == e.composantes) && champ != nullptr &&
                     (champ->flottants == e.composantes);
        if (juste) {
            justes++;
        } else {
            fautes++;
        }
    }

    std::cout << "JUSTES " << justes << " FAUTES " << fautes << '\n';
    return 0;
}
