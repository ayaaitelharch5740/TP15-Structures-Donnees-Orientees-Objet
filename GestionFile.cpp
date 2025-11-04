#include <iostream>
#include <stdexcept>

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    
    Noeud(int val) : valeur(val), suivant(nullptr) {}
};

class File {
private:
    Noeud* debut;
    Noeud* fin;
    int nbElements;
    
public:
    File();
    ~File();
    void enfiler(int valeur);
    int defiler();
    bool estVide() const;
    bool estPleine() const;
    void afficher() const;
    int taille() const;
};

File::File() : debut(nullptr), fin(nullptr), nbElements(0) {}

File::~File() {
    while (debut != nullptr) {
        Noeud* temp = debut;
        debut = debut->suivant;
        delete temp;
    }
}

void File::enfiler(int valeur) {
    Noeud* nouveau = new Noeud(valeur);
    
    if (fin == nullptr) {
        debut = fin = nouveau;
    } else {
        fin->suivant = nouveau;
        fin = nouveau;
    }
    nbElements++;
}

int File::defiler() {
    if (estVide()) {
        throw std::runtime_error("Erreur: Impossible de defiler, la file est vide!");
    }
    
    Noeud* temp = debut;
    int valeur = temp->valeur;
    debut = debut->suivant;
    
    if (debut == nullptr) {
        fin = nullptr;
    }
    
    delete temp;
    nbElements--;
    return valeur;
}

bool File::estVide() const {
    return debut == nullptr;
}

bool File::estPleine() const {
    return false;
}

void File::afficher() const {
    if (estVide()) {
        std::cout << "File vide" << std::endl;
        return;
    }
    
    std::cout << "File: ";
    Noeud* temp = debut;
    while (temp != nullptr) {
        std::cout << temp->valeur;
        if (temp->suivant != nullptr) {
            std::cout << " <- ";
        }
        temp = temp->suivant;
    }
    std::cout << std::endl;
}

int File::taille() const {
    return nbElements;
}

void afficherMenu() {
    std::cout << "\n=== MENU FILE D'ATTENTE ===" << std::endl;
    std::cout << "1. Enfiler un element" << std::endl;
    std::cout << "2. Defiler un element" << std::endl;
    std::cout << "3. Afficher la file" << std::endl;
    std::cout << "4. Verifier si vide" << std::endl;
    std::cout << "5. Taille de la file" << std::endl;
    std::cout << "0. Quitter" << std::endl;
    std::cout << "Choix: ";
}

int main() {
    File file;
    int choix, valeur;
    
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
                    std::cout << "Entrez la valeur a enfiler: ";
                    std::cin >> valeur;
                    file.enfiler(valeur);
                    std::cout << "Element " << valeur << " enfile avec succes!" << std::endl;
                    break;
                    
                case 2:
                    valeur = file.defiler();
                    std::cout << "Element defile: " << valeur << std::endl;
                    break;
                    
                case 3:
                    file.afficher();
                    break;
                    
                case 4:
                    if (file.estVide()) {
                        std::cout << "La file est vide" << std::endl;
                    } else {
                        std::cout << "La file n'est pas vide" << std::endl;
                    }
                    break;
                    
                case 5:
                    std::cout << "Taille de la file: " << file.taille() << std::endl;
                    break;
                    
                case 0:
                    std::cout << "Au revoir!" << std::endl;
                    return 0;
                    
                default:
                    std::cout << "Choix invalide!" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
    
    return 0;
}