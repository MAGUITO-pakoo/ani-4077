#include <iostream>
#include <string>

int main() {
    long long a = 0, c = 0, s = 0, m = 0, n = 0;
    std::cin >> a >> c >> s >> m >> n;

    bool passeOmbre = (a == 1 && c == 1 && s == 1);

    long long soumis = 0, refuses = 0, dessinsOmbre = 0, dessinsEcran = 0, inconnus = 0,
              fantomes = 0;

    for (long long i = 0; i < n; i++) {
        std::string espace;
        long long maillage = 0, materiau = 0;
        std::cin >> espace >> maillage >> materiau;

        // Sans maillage ou sans matériau, l'objet n'entre dans aucune passe.
        if (maillage == 0 || materiau == -1) {
            refuses++;
            continue;
        }
        soumis++;

        bool monde = (espace == "MONDE");
        bool dansOmbre = passeOmbre && monde; // le matériau n'est pas lu ici
        bool connu = materiau < m;

        if (dansOmbre) {
            dessinsOmbre++;
        }
        if (connu) {
            dessinsEcran++;
        } else {
            inconnus++;
        }
        if (dansOmbre && !connu) {
            fantomes++;
        }
    }

    // La passe d'écran existe toujours, même sans objet.
    long long passes = 1 + (passeOmbre ? 1 : 0);

    std::cout << "SOUMIS " << soumis << " REFUSES " << refuses << '\n';
    std::cout << "PASSES " << passes << '\n';
    std::cout << "DESSINS OMBRE " << dessinsOmbre << '\n';
    std::cout << "DESSINS ECRAN " << dessinsEcran << " INCONNUS " << inconnus << '\n';
    std::cout << "FANTOMES " << fantomes << '\n';
    return 0;
}
