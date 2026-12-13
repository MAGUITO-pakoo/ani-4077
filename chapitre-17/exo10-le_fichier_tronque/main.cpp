#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

// Un nombre : signe facultatif, des chiffres, au plus un point, sans exposant.
static bool nombreValide(const std::string& s) {
    size_t i = 0;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) {
        i++;
    }
    int chiffres = 0;
    int points = 0;
    for (; i < s.size(); i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            chiffres++;
        } else if (s[i] == '.') {
            points++;
        } else {
            return false;
        }
    }
    return chiffres > 0 && points <= 1;
}

// Un entier : signe moins facultatif, au moins un chiffre.
static bool entierValide(const std::string& s) {
    size_t i = 0;
    if (i < s.size() && s[i] == '-') {
        i++;
    }
    if (i >= s.size()) {
        return false;
    }
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

struct Coin {
    std::string p, t, n;  // texte de chaque partie, vide si absente
};

// Reconnaît p, p/t, p//n et p/t/n.
static bool lireCoin(const std::string& mot, Coin& coin) {
    std::vector<std::string> parties;
    std::string courant;
    for (char c : mot) {
        if (c == '/') {
            parties.push_back(courant);
            courant.clear();
        } else {
            courant += c;
        }
    }
    parties.push_back(courant);

    if (parties.size() == 1) {
        if (!entierValide(parties[0])) {
            return false;
        }
        coin = {parties[0], "", ""};
        return true;
    }
    if (parties.size() == 2) {
        if (!entierValide(parties[0]) || !entierValide(parties[1])) {
            return false;
        }
        coin = {parties[0], parties[1], ""};
        return true;
    }
    if (parties.size() == 3) {
        if (!entierValide(parties[0]) || !entierValide(parties[2])) {
            return false;
        }
        if (!parties[1].empty() && !entierValide(parties[1])) {
            return false;
        }
        coin = {parties[0], parties[1], parties[2]};
        return true;
    }
    return false;
}

// Résout un index sur une liste de taille donnée. Rend 0 si l'index sort de la liste.
static long long resoudre(const std::string& texte, long long taille) {
    long long x = std::stoll(texte);
    if (x > 0 && x <= taille) {
        return x;
    }
    if (x < 0 && -x <= taille) {
        return taille + x + 1;
    }
    return 0;
}

int main() {
    std::vector<std::string> defauts;
    long long positions = 0, uv = 0, normales = 0;
    long long triangles = 0;
    std::set<std::tuple<long long, long long, long long>> sommets;

    std::string ligne;
    long long numero = 0;
    while (std::getline(std::cin, ligne)) {
        numero++;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        std::istringstream flux(ligne);
        std::vector<std::string> mots;
        std::string mot;
        while (flux >> mot) {
            mots.push_back(mot);
        }
        if (mots.empty()) {
            continue;
        }

        const std::string& genre = mots[0];

        if (genre == "v" || genre == "vt" || genre == "vn") {
            size_t requis = (genre == "vt") ? 2 : 3;
            bool ok = mots.size() - 1 >= requis;
            for (size_t i = 1; ok && i <= requis; i++) {
                if (!nombreValide(mots[i])) {
                    ok = false;
                }
            }
            if (!ok) {
                defauts.push_back("LIGNE " + std::to_string(numero) + " DONNEE INCOMPLETE");
                continue;
            }
            if (genre == "v") {
                positions++;
            } else if (genre == "vt") {
                uv++;
            } else {
                normales++;
            }
        } else if (genre == "f") {
            std::vector<Coin> coins(mots.size() - 1);
            bool malForme = false;
            for (size_t i = 1; i < mots.size(); i++) {
                if (!lireCoin(mots[i], coins[i - 1])) {
                    malForme = true;
                    break;
                }
            }
            std::string debut = "LIGNE " + std::to_string(numero) + " ";
            if (malForme) {
                defauts.push_back(debut + "COIN MAL FORME");
                continue;
            }
            if (coins.size() < 3) {
                defauts.push_back(debut + "FACE INCOMPLETE");
                continue;
            }
            if (coins.size() > 4) {
                defauts.push_back(debut + "FACE TROP GRANDE");
                continue;
            }

            // Chaque index se résout sur la liste lue jusque-là.
            std::vector<std::tuple<long long, long long, long long>> triplets;
            bool horsListe = false;
            for (const auto& c : coins) {
                long long p = resoudre(c.p, positions);
                long long t = 0;
                long long n = 0;
                if (p == 0) {
                    horsListe = true;
                    break;
                }
                if (!c.t.empty()) {
                    t = resoudre(c.t, uv);
                    if (t == 0) {
                        horsListe = true;
                        break;
                    }
                }
                if (!c.n.empty()) {
                    n = resoudre(c.n, normales);
                    if (n == 0) {
                        horsListe = true;
                        break;
                    }
                }
                triplets.emplace_back(p, t, n);
            }
            if (horsListe) {
                defauts.push_back(debut + "INDEX HORS LISTE");
                continue;
            }

            // Une face acceptée ajoute ses triangles et ses sommets.
            triangles += (coins.size() == 3) ? 1 : 2;
            for (const auto& t : triplets) {
                sommets.insert(t);
            }
        }
    }

    for (const auto& d : defauts) {
        std::cout << d << '\n';
    }
    std::cout << "POSITIONS " << positions << " UV " << uv << " NORMALES " << normales << '\n';
    std::cout << "SOMMETS " << sommets.size() << " TRIANGLES " << triangles << '\n';

    long long rapport = 0;
    if (positions > 0) {
        rapport = static_cast<long long>(sommets.size()) * 100 / positions;
    }
    std::cout << "RAPPORT " << rapport << '\n';

    if (defauts.empty()) {
        std::cout << "ETAT COMPLET\n";
    } else {
        std::cout << "ETAT DEFAUTS " << defauts.size() << '\n';
    }
    return 0;
}
