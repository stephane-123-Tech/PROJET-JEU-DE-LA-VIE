#include <iostream>
#include <string>
#include <cctype>

using namespace std;

class IChiffrement {
public:
    virtual string Chiffrer(const string& message) = 0;
    virtual string Dechiffrer(const string& messageChiffre) = 0;
    virtual ~IChiffrement() {}
};

class ChiffrementCesar : public IChiffrement {
private:
    int decalage; // Attribut privé (Encapsulation)

public:
    ChiffrementCesar(int d) {
        SetDecalage(d);
    }

    // Accesseur (Setter) pour contrôler et valider le décalage (modulo 26)
    void SetDecalage(int d) {
        decalage = (d % 26 + 26) % 26;
    }

    // Accesseur (Getter)
    int GetDecalage() const {
        return decalage;
    }

    string Chiffrer(const string& message) override {
        string resultat = message;
        for (size_t i = 0; i < message.length(); i++) {
            char c = message[i];
            if (isalpha(c)) {
                char base = isupper(c) ? 'A' : 'a';
                resultat[i] = static_cast<char>(((c - base + decalage) % 26) + base);
            }
        }
        return resultat;
    }

    string Dechiffrer(const string& messageChiffre) override {
        int decalageOriginal = decalage;
        decalage = (26 - decalage) % 26;
        string resultat = Chiffrer(messageChiffre);
        decalage = decalageOriginal; // Restauration de l'état
        return resultat;
    }
};

class ChiffrementXor : public IChiffrement {
private:
    char cle; // Attribut privé (Encapsulation)

public:
    ChiffrementXor(char c) : cle(c) {}

    void SetCle(char c) { cle = c; }
    char GetCle() const { return cle; }

    string Chiffrer(const string& message) override {
        string resultat = message;
        for (size_t i = 0; i < message.length(); i++) {
            resultat[i] = message[i] ^ cle; // Opération logique binaire XOR
        }
        return resultat;
    }

    string Dechiffrer(const string& messageChiffre) override {
        return Chiffrer(messageChiffre);
    }
};

class ChiffrementVigenere : public IChiffrement {
private:
    string cleMot; // Attribut privé (Encapsulation)

public:
    ChiffrementVigenere(const string& cle) {
        SetCleMot(cle);
    }

    void SetCleMot(const string& cle) {
        cleMot = "";
        for (char c : cle) {
            if (isalpha(c)) {
                cleMot += toupper(c);
            }
        }
        if (cleMot.empty()) {
            cleMot = "A";
        }
    }

    string GetCleMot() const {
        return cleMot;
    }

    string Chiffrer(const string& message) override {
        string resultat = message;
        size_t cleIndex = 0;
        size_t cleLength = cleMot.length();

        for (size_t i = 0; i < message.length(); i++) {
            char c = message[i];
            if (isalpha(c)) {
                char base = isupper(c) ? 'A' : 'a';
                int shift = cleMot[cleIndex % cleLength] - 'A';
                resultat[i] = static_cast<char>(((c - base + shift) % 26) + base);
                cleIndex++;
            }
        }
        return resultat;
    }

    string Dechiffrer(const string& messageChiffre) override {
        string resultat = messageChiffre;
        size_t cleIndex = 0;
        size_t cleLength = cleMot.length();

        for (size_t i = 0; i < messageChiffre.length(); i++) {
            char c = messageChiffre[i];
            if (isalpha(c)) {
                char base = isupper(c) ? 'A' : 'a';
                int shift = cleMot[cleIndex % cleLength] - 'A';
                resultat[i] = static_cast<char>(((c - base - shift + 26) % 26) + base);
                cleIndex++;
            }
        }
        return resultat;
    }
};

int main() {
    int choix;
    string texte;

    cout << "=== PROGRAMME DE CHIFFREMENT / DECHIFFREMENT (POO) ===" << endl;
    cout << "Entrez le texte a traiter : ";
    getline(cin, texte);

    cout << "\nChoisissez la methode :" << endl;
    cout << "1. Chiffrement de César" << endl;
    cout << "2. Chiffrement XOR" << endl;
    cout << "3. Chiffrement de Vigenère" << endl;
    cout << "Votre choix (1-3) : ";
    cin >> choix;

    IChiffrement* algofiltre = nullptr;

    if (choix == 1) {
        int decalage;
        cout << "Entrez le decalage (ex: 3) : ";
        cin >> decalage;
        algofiltre = new ChiffrementCesar(decalage);
    } 
    else if (choix == 2) {
        char cleXor;
        cout << "Entrez le caractere cle XOR (ex: K) : ";
        cin >> cleXor;
        algofiltre = new ChiffrementXor(cleXor);
    } 
    else if (choix == 3) {
        string cleVig;
        cout << "Entrez le mot cle Vigenere (ex: PROSIT) : ";
        cin >> cleVig;
        algofiltre = new ChiffrementVigenere(cleVig);
    } 
    else {
        cout << "Choix invalide." << endl;
        return 1;
    }

    string texteChiffre = algofiltre->Chiffrer(texte);
    string texteDechiffre = algofiltre->Dechiffrer(texteChiffre);

    cout << "\n----------------------------------------" << endl;
    cout << "Texte original  : " << texte << endl;
    cout << "Texte chiffre   : " << texteChiffre << endl;
    cout << "Texte dechiffre : " << texteDechiffre << endl;
    cout << "----------------------------------------" << endl;

    delete algofiltre; 
    return 0;
}