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


static bool trouveePar(const Motif& m, const std::string& l) { return trouve(m, l); }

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
        faute.push_back(ligne.substr(0, e) == "FAUTE");
        codes.push_back(e == std::string::npos ? "" : ligne.substr(e + 1));
    }

    // trouve[i][j] : le motif j trouve la ligne i.
    std::vector<std::vector<bool>> t(codes.size(), std::vector<bool>(motifs.size(), false));
    long long fautes = 0, fautesTrouvees = 0, sains = 0, sainsAcceptes = 0;
    for (size_t i = 0; i < codes.size(); i++) {
        bool une = false;
        for (size_t j = 0; j < motifs.size(); j++) {
            t[i][j] = trouveePar(motifs[j], codes[i]);
            if (t[i][j]) une = true;
        }
        if (faute[i]) {
            fautes++;
            if (une) fautesTrouvees++;
        } else {
            sains++;
            if (!une) sainsAcceptes++;
        }
    }
    std::cout << "BANC FAUTES TROUVEES " << fautesTrouvees << " SUR " << fautes << '\n';
    std::cout << "BANC SAINS ACCEPTES " << sainsAcceptes << " SUR " << sains << '\n';
    std::cout << "BANC " << ((fautesTrouvees == fautes && sainsAcceptes == sains) ? "PASSE" : "ECHOUE") << '\n';

    long long nonEprouves = 0;
    for (size_t j = 0; j < motifs.size(); j++) {
        long long perd = 0;
        for (size_t i = 0; i < codes.size(); i++) {
            if (!faute[i] || !t[i][j]) continue;
            bool autre = false;
            for (size_t k = 0; k < motifs.size(); k++) {
                if (k != j && t[i][k]) autre = true;
            }
            if (!autre) perd++;
        }
        std::cout << "SANS " << motifs[j].brut << " PERD " << perd << '\n';
        if (perd == 0) nonEprouves++;
    }
    std::cout << "NON EPROUVES " << nonEprouves << '\n';
    return 0;
}
