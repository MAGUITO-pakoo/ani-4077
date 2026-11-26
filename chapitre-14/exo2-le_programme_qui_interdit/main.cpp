#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Motif {
    std::string brut;
    bool debutMot = false;
    std::vector<std::vector<bool>> elems;
};

static bool estMot(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

static Motif compiler(const std::string& p) {
    Motif m;
    m.brut = p;
    size_t i = 0;
    if (p.compare(0, 2, "\\b") == 0) {
        m.debutMot = true;
        i = 2;
    }
    while (i < p.size()) {
        std::vector<bool> ok(256, false);
        if (p[i] == '[') {
            size_t fin = p.find(']', i + 1);
            if (fin == std::string::npos) fin = p.size();
            std::string liste = p.substr(i + 1, fin - i - 1);
            for (size_t j = 0; j < liste.size(); j++) {
                if (j + 2 < liste.size() && liste[j + 1] == '-') {
                    int a = static_cast<unsigned char>(liste[j]);
                    int b = static_cast<unsigned char>(liste[j + 2]);
                    for (int c = a; c <= b; c++) ok[static_cast<size_t>(c)] = true;
                    j += 2;
                } else {
                    ok[static_cast<unsigned char>(liste[j])] = true;
                }
            }
            i = fin + 1;
        } else {
            ok[static_cast<unsigned char>(p[i])] = true;
            i++;
        }
        m.elems.push_back(ok);
    }
    return m;
}

static bool trouve(const Motif& m, const std::string& l) {
    for (size_t pos = 0; pos <= l.size(); pos++) {
        if (m.debutMot && pos > 0 && estMot(l[pos - 1])) continue;
        if (pos + m.elems.size() > l.size()) break;
        bool ok = true;
        for (size_t k = 0; k < m.elems.size(); k++) {
            if (!m.elems[k][static_cast<unsigned char>(l[pos + k])]) { ok = false; break; }
        }
        if (ok) return true;
    }
    return false;
}

static bool lireLigne(std::string& s) {
    if (!std::getline(std::cin, s)) return false;
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return true;
}

static bool lireNonVide(std::string& s) {
    while (lireLigne(s)) {
        if (s.find_first_not_of(" 	") != std::string::npos) return true;
    }
    return false;
}


struct Fichier {
    std::string nom;
    std::vector<std::string> lignes;  // code sans commentaires
};

// Retire les commentaires en gardant les retours à la ligne (donc les numéros).
static void retirerCommentaires(std::vector<std::string>& lignes) {
    bool bloc = false;
    for (auto& l : lignes) {
        std::string sortie;
        size_t i = 0;
        while (i < l.size()) {
            if (bloc) {
                if (l[i] == '*' && i + 1 < l.size() && l[i + 1] == '/') {
                    bloc = false;
                    i += 2;
                } else {
                    i++;
                }
            } else if (l[i] == '/' && i + 1 < l.size() && l[i + 1] == '/') {
                break;
            } else if (l[i] == '/' && i + 1 < l.size() && l[i + 1] == '*') {
                bloc = true;
                i += 2;
            } else {
                sortie += l[i];
                i++;
            }
        }
        l = sortie;
    }
}

struct Regle {
    std::string fichier;
    std::vector<Motif> motifs;
};

int main() {
    std::string ligne;
    int r = 0;
    if (lireNonVide(ligne)) std::istringstream(ligne) >> r;
    std::vector<Regle> regles;
    for (int i = 0; i < r; i++) {
        lireNonVide(ligne);
        std::istringstream flux(ligne);
        Regle rg;
        int k = 0;
        flux >> rg.fichier >> k;
        for (int j = 0; j < k; j++) {
            std::string p;
            flux >> p;
            rg.motifs.push_back(compiler(p));
        }
        regles.push_back(rg);
    }

    int f = 0;
    if (lireNonVide(ligne)) std::istringstream(ligne) >> f;
    std::vector<Fichier> fichiers;
    for (int i = 0; i < f; i++) {
        lireNonVide(ligne);
        std::istringstream flux(ligne);
        std::string mot;
        Fichier fi;
        int l = 0;
        flux >> mot >> fi.nom >> l;
        for (int j = 0; j < l; j++) {
            std::string t;
            lireLigne(t);
            fi.lignes.push_back(t);
        }
        retirerCommentaires(fi.lignes);
        fichiers.push_back(fi);
    }

    long long total = 0;
    for (const Regle& rg : regles) {
        const Fichier* cible = nullptr;
        for (const auto& fi : fichiers) {
            if (fi.nom == rg.fichier) { cible = &fi; break; }
        }
        if (cible == nullptr) {
            std::cout << "ABSENT " << rg.fichier << '\n';
            total++;
            continue;
        }
        std::vector<std::string> fautes;
        long long compte = 0;
        for (size_t n = 0; n < cible->lignes.size(); n++) {
            for (const Motif& m : rg.motifs) {
                if (trouve(m, cible->lignes[n])) {
                    compte++;
                    if (fautes.size() < 5) {
                        fautes.push_back("LIGNE " + std::to_string(n + 1) + " MOTIF " + m.brut);
                    }
                }
            }
        }
        total += compte;
        if (compte == 0) {
            std::cout << "OK " << rg.fichier << '\n';
        } else {
            std::cout << "REFUSE " << rg.fichier << '\n';
            for (const auto& s : fautes) std::cout << s << '\n';
        }
    }
    std::cout << "FAUTES " << total << '\n';
    std::cout << "CODE " << (total == 0 ? 0 : 1) << '\n';
    return total == 0 ? 0 : 1;
}
