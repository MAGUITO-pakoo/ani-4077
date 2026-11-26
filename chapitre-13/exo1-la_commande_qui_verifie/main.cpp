#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static bool estMot(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

static bool contientNomOpenGL(const std::string& s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (i > 0 && estMot(s[i - 1])) continue;
        if (s.compare(i, 3, "GL_") == 0) return true;
        if (s.compare(i, 2, "gl") == 0 && i + 2 < s.size() &&
            s[i + 2] >= 'A' && s[i + 2] <= 'Z') {
            return true;
        }
    }
    return false;
}

static bool signalee(const std::string& s) {
    return contientNomOpenGL(s) && s.find("//") == std::string::npos;
}

int main() {
    std::string ligne;
    int nb = 0;
    if (std::getline(std::cin, ligne)) {
        std::istringstream(ligne) >> nb;
    }

    std::vector<std::string> noms;
    std::vector<bool> propre;
    for (int v = 0; v < nb; v++) {
        std::getline(std::cin, ligne);
        std::istringstream entete(ligne);
        std::string mot, nom;
        int k = 0;
        entete >> mot >> nom >> k;

        std::vector<int> signalees;
        for (int i = 1; i <= k; i++) {
            std::getline(std::cin, ligne);
            if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
            if (signalee(ligne)) signalees.push_back(i);
        }

        std::cout << nom << ' ';
        if (signalees.empty()) {
            std::cout << "PROPRE\n";
        } else {
            std::cout << "SALE";
            for (int n : signalees) std::cout << ' ' << n;
            std::cout << '\n';
        }
        noms.push_back(nom);
        propre.push_back(signalees.empty());
    }

    std::string premiere = "AUCUNE";
    int rechutes = 0;
    for (size_t i = 0; i < noms.size(); i++) {
        if (propre[i] && premiere == "AUCUNE") premiere = noms[i];
        if (i > 0 && propre[i - 1] && !propre[i]) rechutes++;
    }
    std::cout << "PREMIERE PROPRE " << premiere << '\n';
    std::cout << "RECHUTES " << rechutes << '\n';
    if (nb == 0) {
        std::cout << "SCRIPT AUCUN\n";
    } else {
        std::cout << (propre.back() ? "SCRIPT OK" : "SCRIPT ECHEC") << '\n';
    }
    return 0;
}
