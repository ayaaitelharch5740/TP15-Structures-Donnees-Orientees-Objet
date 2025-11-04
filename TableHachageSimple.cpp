#include <iostream>
#include <string>
#include <stdexcept>

class Entree {
public:
    int cle;
    std::string valeur;
    Entree* suivant;
    
    Entree(int c, std::string v) : cle(c), valeur(v), suivant(nullptr) {}
};

class TableHachage {
private:
    Entree** table;
    int taille;
    int nbElements;
    
    int fonctionHachage(int cle) const;
    void redimensionner();
    
public:
    TableHachage(int tailleInitiale = 10);
    ~TableHachage();
    void inserer(int cle, std::string valeur);
    std::string rechercher(int cle) const;
    void supprimer(int cle);
    void afficher() const;
    int getTaille() const;
    int getNbElements() const;
    float facteurCharge() const;
};

TableHachage::TableHachage(int tailleInitiale) : taille(tailleInitiale), nbElements(0) {
    table = new Entree*[taille];
    for (int i = 0; i < taille; i++) {
        table[i] = nullptr;
    }
}

TableHachage::~TableHachage() {
    for (int i = 0; i < taille; i++) {
        Entree* courant = table[i];
        while (courant != nullptr) {
            Entree* temp = courant;
            courant = courant->suivant;
            delete temp;
        }
    }
    delete[] table;
}

int TableHachage::fonctionHachage(int cle) const {
    return cle % taille;
}

void TableHachage::inserer(int cle, std::string valeur) {
    int index = fonctionHachage(cle);
    
    Entree* courant = table[index];
    while (courant != nullptr) {
        if (courant->cle == cle) {
            courant->valeur = valeur;
            return;
        }
        courant = courant->suivant;
    }
    
    Entree* nouvelle = new Entree(cle, valeur);
    nouvelle->suivant = table[index];
    table[index] = nouvelle;
    nbElements++;
    
    if (facteurCharge() > 0.75) {
        redimensionner();
    }
}

std::string TableHachage::rechercher(int cle) const {
    int index = fonctionHachage(cle);
    Entree* courant = table[index];
    
    while (courant != nullptr) {
        if (courant->cle == cle) {
            return courant->valeur;
        }
        courant = courant->suivant;
    }
    
    throw std::runtime_error("Cle non trouvee");
}

void TableHachage::supprimer(int cle) {
    int index = fonctionHachage(cle);
    Entree* courant = table[index];
    Entree* precedent = nullptr;
    
    while (courant != nullptr) {
        if (courant->cle == cle) {
            if (precedent == nullptr) {
                table[index] = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            delete courant;
            nbElements--;
            return;
        }
        precedent = courant;
        courant = courant->suivant;
    }
    
    throw std::runtime_error("Cle non trouvee pour suppression");
}

void TableHachage::afficher() const {
    std::cout << "\n=== TABLE DE HACHAGE ===" << std::endl;
    std::cout << "Taille: " << taille << " | Elements: " << nbElements;
    std::cout << " | Facteur de charge: " << facteurCharge() << std::endl;
    std::cout << "========================\n" << std::endl;
    
    for (int i = 0; i < taille; i++) {
        std::cout << "Case [" << i << "]: ";
        
        if (table[i] == nullptr) {
            std::cout << "vide" << std::endl;
        } else {
            Entree* courant = table[i];
            while (courant != nullptr) {
                std::cout << "(" << courant->cle << ", \"" << courant->valeur << "\")";
                if (courant->suivant != nullptr) {
                    std::cout << " -> ";
                }
                courant = courant->suivant;
            }
            std::cout << std::endl;
        }
    }
}

int TableHachage::getTaille() const {
    return taille;
}

int TableHachage::getNbElements() const {
    return nbElements;
}

float TableHachage::facteurCharge() const {
    return static_cast<float>(nbElements) / taille;
}

void TableHachage::redimensionner() {
    int ancienneTaille = taille;
    taille *= 2;
    
    Entree** ancienneTable = table;
    table = new Entree*[taille];
    
    for (int i = 0; i < taille; i++) {
        table[i] = nullptr;
    }
    
    nbElements = 0;
    
    for (int i = 0; i < ancienneTaille; i++) {
        Entree* courant = ancienneTable[i];
        while (courant != nullptr) {
            inserer(courant->cle, courant->valeur);
            Entree* temp = courant;
            courant = courant->suivant;
            delete temp;
        }
    }
    
    delete[] ancienneTable;
    std::cout << "\n[INFO] Table redimensionnee a " << taille << " cases\n" << std::endl;
}

void afficherMenu() {
    std::cout << "\n=== MENU TABLE DE HACHAGE ===" << std::endl;
    std::cout << "1. Inserer une entree" << std::endl;
    std::cout << "2. Rechercher une valeur" << std::endl;
    std::cout << "3. Supprimer une entree" << std::endl;
    std::cout << "4. Afficher la table" << std::endl;
    std::cout << "5. Statistiques" << std::endl;
    std::cout << "0. Quitter" << std::endl;
    std::cout << "Choix: ";
}

int main() {
    TableHachage table;
    int choix, cle;
    std::string valeur;
    
    while (true) {
        afficherMenu();
        std::cin >> choix;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entree invalide!" << std::endl;
            continue;
        }
        
        try {
            switch (choix) {
                case 1:
                    std::cout << "Entrez la cle (entier): ";
                    std::cin >> cle;
                    std::cout << "Entrez la valeur (string): ";
                    std::cin.ignore();
                    std::getline(std::cin, valeur);
                    table.inserer(cle, valeur);
                    std::cout << "Entree inseree avec succes!" << std::endl;
                    break;
                    
                case 2:
                    std::cout << "Entrez la cle a rechercher: ";
                    std::cin >> cle;
                    valeur = table.rechercher(cle);
                    std::cout << "Valeur trouvee: \"" << valeur << "\"" << std::endl;
                    break;
                    
                case 3:
                    std::cout << "Entrez la cle a supprimer: ";
                    std::cin >> cle;
                    table.supprimer(cle);
                    std::cout << "Entree supprimee avec succes!" << std::endl;
                    break;
                    
                case 4:
                    table.afficher();
                    break;
                    
                case 5:
                    std::cout << "\n=== STATISTIQUES ===" << std::endl;
                    std::cout << "Taille de la table: " << table.getTaille() << std::endl;
                    std::cout << "Nombre d'elements: " << table.getNbElements() << std::endl;
                    std::cout << "Facteur de charge: " << table.facteurCharge() << std::endl;
                    break;
                    
                case 0:
                    std::cout << "Au revoir!" << std::endl;
                    return 0;
                    
                default:
                    std::cout << "Choix invalide!" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur: " << e.what() << std::endl;
        }
    }
    
    return 0;
}