#include <iostream>
#include <string>
#include <stdexcept>

template <typename T>
class Noeud {
public:
    T valeur;
    Noeud<T>* suivant;
    Noeud(T val) : valeur(val), suivant(nullptr) {}
};

template <typename T>
class Pile {
private:
    Noeud<T>* sommetPtr;
    int nbElements;
public:
    Pile();
    ~Pile();
    void empiler(T element);
    T depiler();
    T sommet() const;
    bool estVide() const;
    int taille() const;
    void afficher() const;
    void inverser();
};

template <typename T>
Pile<T>::Pile() : sommetPtr(nullptr), nbElements(0) {}

template <typename T>
Pile<T>::~Pile() {
    while (!estVide()) depiler();
}

template <typename T>
void Pile<T>::empiler(T element) {
    Noeud<T>* nouveau = new Noeud<T>(element);
    nouveau->suivant = sommetPtr;
    sommetPtr = nouveau;
    nbElements++;
}

template <typename T>
T Pile<T>::depiler() {
    if (estVide()) throw std::runtime_error("Pile vide");
    Noeud<T>* temp = sommetPtr;
    T valeur = temp->valeur;
    sommetPtr = sommetPtr->suivant;
    delete temp;
    nbElements--;
    return valeur;
}

template <typename T>
T Pile<T>::sommet() const {
    if (estVide()) throw std::runtime_error("Pile vide");
    return sommetPtr->valeur;
}

template <typename T>
bool Pile<T>::estVide() const {
    return sommetPtr == nullptr;
}

template <typename T>
int Pile<T>::taille() const {
    return nbElements;
}

template <typename T>
void Pile<T>::afficher() const {
    if (estVide()) {
        std::cout << "Pile vide" << std::endl;
        return;
    }
    Noeud<T>* courant = sommetPtr;
    std::cout << "Pile (sommet -> base): ";
    while (courant != nullptr) {
        std::cout << courant->valeur;
        if (courant->suivant != nullptr) std::cout << " | ";
        courant = courant->suivant;
    }
    std::cout << std::endl;
}

template <typename T>
void Pile<T>::inverser() {
    if (estVide() || nbElements == 1) return;
    Noeud<T>* precedent = nullptr;
    Noeud<T>* courant = sommetPtr;
    Noeud<T>* suivant = nullptr;
    while (courant != nullptr) {
        suivant = courant->suivant;
        courant->suivant = precedent;
        precedent = courant;
        courant = suivant;
    }
    sommetPtr = precedent;
}

template <typename T>
void menuInteractif() {
    Pile<T> pile;
    int choix;
    T valeur;
    while (true) {
        std::cout << "\n--- MENU PILE ---" << std::endl;
        std::cout << "1. Empiler\n2. Depiler\n3. Sommet\n4. Afficher\n5. Inverser\n6. Taille\n0. Retour\nChoix: ";
        std::cin >> choix;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrée invalide\n";
            continue;
        }
        try {
            switch (choix) {
                case 1:
                    std::cout << "Valeur: ";
                    std::cin >> valeur;
                    pile.empiler(valeur);
                    break;
                case 2:
                    std::cout << "Depilé: " << pile.depiler() << std::endl;
                    break;
                case 3:
                    std::cout << "Sommet: " << pile.sommet() << std::endl;
                    break;
                case 4:
                    pile.afficher();
                    break;
                case 5:
                    pile.inverser();
                    std::cout << "Pile inversée\n";
                    break;
                case 6:
                    std::cout << "Taille: " << pile.taille() << std::endl;
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Choix invalide\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur: " << e.what() << std::endl;
        }
    }
}

int main() {
    int choixType;
    while (true) {
        std::cout << "\n=== PILE GENERIQUE ===" << std::endl;
        std::cout << "1. Entiers\n2. Strings\n3. Doubles\n0. Quitter\nChoix: ";
        std::cin >> choixType;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Entrée invalide\n";
            continue;
        }
        switch (choixType) {
            case 1:
                menuInteractif<int>();
                break;
            case 2:
                std::cin.ignore();
                menuInteractif<std::string>();
                break;
            case 3:
                menuInteractif<double>();
                break;
            case 0:
                return 0;
            default:
                std::cout << "Choix invalide\n";
        }
    }
}
