#include <iostream>
#include <string>

enum class Etat { Repos, Image, Scene };

struct Moteur {
    Etat etat = Etat::Repos;
    long long soumis = 0, dessines = 0, refuses = 0, file = 0;
    long long refusTotal = 0;
    int numero = 0;

    void refuser() {
        refuses++;
        refusTotal++;
    }

    void finir() {
        numero++;
        std::cout << "IMAGE " << numero << " SOUMIS " << soumis << " DESSINES " << dessines
                  << " REFUSES " << refuses << " PERDUS " << (soumis - dessines) << '\n';
        etat = Etat::Repos;
    }

    void nouvelle() {
        if (etat != Etat::Repos) finir();
        soumis = dessines = refuses = file = 0;
        etat = Etat::Image;
    }

    void scene() {
        if (etat != Etat::Image) { refuser(); return; }
        etat = Etat::Scene;
    }

    void soumettre(bool valide) {
        if (etat != Etat::Scene || !valide) { refuser(); return; }
        file++;
        soumis++;
    }

    void vider() {
        if (etat != Etat::Scene) { refuser(); return; }
        dessines += file;
        file = 0;
    }

    void terminer() {
        if (etat == Etat::Repos) { refuser(); return; }
        finir();
    }
};

int main() {
    int k = 0;
    std::cin >> k;
    Moteur m;
    for (int i = 0; i < k; i++) {
        std::string appel;
        std::cin >> appel;
        if (appel == "NOUVELLE") {
            m.nouvelle();
        } else if (appel == "SCENE") {
            m.scene();
        } else if (appel == "SOUMETTRE") {
            std::string nom, poignee;
            std::cin >> nom >> poignee;
            m.soumettre(poignee == "OK");
        } else if (appel == "VIDER") {
            m.vider();
        } else if (appel == "FINIR") {
            m.terminer();
        }
    }
    std::cout << "RAPPORT SOUMIS " << m.soumis << " DESSINES " << m.dessines << " REFUSES "
              << m.refuses << '\n';
    const char* noms[3] = {"REPOS", "IMAGE", "SCENE"};
    std::cout << "ETAT " << noms[static_cast<int>(m.etat)] << '\n';
    std::cout << "REFUS TOTAL " << m.refusTotal << '\n';
    return 0;
}
