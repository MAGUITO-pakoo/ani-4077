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


static std::string renommer(const std::string& s, const std::string& ancien,
                            const std::string& nouveau) {
    std::string sortie;
    size_t i = 0;
    while (i < s.size()) {
        if (estMot(s[i])) {
            size_t j = i;
            while (j < s.size() && estMot(s[j])) j++;
            std::string id = s.substr(i, j - i);
            sortie += (id == ancien) ? nouveau : id;
            i = j;
        } else {
            sortie += s[i];
            i++;
        }
    }
    return sortie;
}

static bool trouveeParUn(const std::vector<Motif>& motifs, const std::string& l) {
    for (const Motif& m : motifs) {
        if (trouve(m, l)) return true;
    }
    return false;
}

int main() {
    std::string ligne;
    lireNonVide(ligne);
    std::istringstream flux(ligne);
    int m = 0;
    flux >> m;
    std::vector<Motif> motifs;
    for (int i = 0; i < m; i++) {
        std::string p;
        flux >> p;
        motifs.push_back(compiler(p));
    }

    int n = 0;
    if (lireNonVide(ligne)) std::istringstream(ligne) >> n;
    std::vector<bool> faute;
    std::vector<std::string> codes;
    for (int i = 0; i < n; i++) {
        lireNonVide(ligne);
        size_t e = ligne.find(' ');
        std::string genre = ligne.substr(0, e);
        std::string code = (e == std::string::npos) ? "" : ligne.substr(e + 1);
        faute.push_back(genre == "FAUTE");
        codes.push_back(code);
    }

    int r = 0;
    if (lireNonVide(ligne)) std::istringstream(ligne) >> r;
    std::vector<std::string> apres = codes;
    for (int i = 0; i < r; i++) {
        lireNonVide(ligne);
        std::istringstream fl(ligne);
        std::string ancien, nouveau;
        fl >> ancien >> nouveau;
        for (auto& c : apres) c = renommer(c, ancien, nouveau);
    }

    long long fautesTotal = 0, avantT = 0, avantA = 0, apresT = 0, apresA = 0, passees = 0;
    for (size_t i = 0; i < codes.size(); i++) {
        bool av = trouveeParUn(motifs, codes[i]);
        bool ap = trouveeParUn(motifs, apres[i]);
        std::cout << "LIGNE " << i + 1 << ' ';
        if (faute[i]) {
            fautesTotal++;
            std::cout << "FAUTE " << (av ? "TROUVEE" : "PASSEE") << '\n';
            if (av) avantT++;
            if (ap) apresT++;
            if (av && !ap) passees++;
        } else {
            std::cout << "SAIN " << (av ? "ALERTE" : "OK") << '\n';
            if (av) avantA++;
            if (ap) apresA++;
        }
    }
    std::cout << "AVANT TROUVEES " << avantT << " SUR " << fautesTotal << " ALERTES " << avantA << '\n';
    std::cout << "APRES TROUVEES " << apresT << " SUR " << fautesTotal << " ALERTES " << apresA << '\n';
    std::cout << "PASSEES PAR RENOMMAGE " << passees << '\n';
    return 0;
}
