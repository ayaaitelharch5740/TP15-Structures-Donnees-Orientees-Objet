#include <iostream>

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    
    Noeud(int val) : valeur(val), suivant(nullptr) {}
};

class ListeChainee {
private:
    Noeud* tete;
    
public:
    class Iterateur {
    private:
        Noeud* courant;
        
    public:
        Iterateur(Noeud* noeud);
        int& operator*();
        Iterateur& operator++();
        bool operator!=(const Iterateur& autre) const;
    };
    
    ListeChainee();
    ~ListeChainee();
    void ajouterDebut(int valeur);
    void ajouterFin(int valeur);
    void supprimer(int valeur);
    void afficher() const;
    int taille() const;
    Iterateur begin();
    Iterateur end();
};

ListeChainee::Iterateur::Iterateur(Noeud* noeud) : courant(noeud) {}

int& ListeChainee::Iterateur::operator*() {
    return courant->valeur;
}

ListeChainee::Iterateur& ListeChainee::Iterateur::operator++() {
    if (courant) {
        courant = courant->suivant;
    }
    return *this;
}

bool ListeChainee::Iterateur::operator!=(const Iterateur& autre) const {
    return courant != autre.courant;
}

ListeChainee::ListeChainee() : tete(nullptr) {}

ListeChainee::~ListeChainee() {
    while (tete != nullptr) {
        Noeud* temp = tete;
        tete = tete->suivant;
        delete temp;
    }
}

void ListeChainee::ajouterDebut(int valeur) {
    Noeud* nouveau = new Noeud(valeur);
    nouveau->suivant = tete;
    tete = nouveau;
}

void ListeChainee::ajouterFin(int valeur) {
    Noeud* nouveau = new Noeud(valeur);
    
    if (tete == nullptr) {
        tete = nouveau;
        return;
    }
    
    Noeud* temp = tete;
    while (temp->suivant != nullptr) {
        temp = temp->suivant;
    }
    temp->suivant = nouveau;
}

void ListeChainee::supprimer(int valeur) {
    if (tete == nullptr) return;
    
    if (tete->valeur == valeur) {
        Noeud* temp = tete;
        tete = tete->suivant;
        delete temp;
        return;
    }
    
    Noeud* temp = tete;
    while (temp->suivant != nullptr && temp->suivant->valeur != valeur) {
        temp = temp->suivant;
    }
    
    if (temp->suivant != nullptr) {
        Noeud* aSupprimer = temp->suivant;
        temp->suivant = temp->suivant->suivant;
        delete aSupprimer;
    }
}

void ListeChainee::afficher() const {
    Noeud* temp = tete;
    while (temp != nullptr) {
        std::cout << temp->valeur << " -> ";
        temp = temp->suivant;
    }
    std::cout << "NULL" << std::endl;
}

int ListeChainee::taille() const {
    int compte = 0;
    Noeud* temp = tete;
    while (temp != nullptr) {
        compte++;
        temp = temp->suivant;
    }
    return compte;
}

ListeChainee::Iterateur ListeChainee::begin() {
    return Iterateur(tete);
}

ListeChainee::Iterateur ListeChainee::end() {
    return Iterateur(nullptr);
}

int main() {
    ListeChainee liste;
    
    liste.ajouterFin(10);
    liste.ajouterFin(20);
    liste.ajouterFin(30);
    liste.ajouterDebut(5);
    
    std::cout << "Liste: ";
    liste.afficher();
    
    std::cout << "Taille: " << liste.taille() << std::endl;
    
    liste.supprimer(20);
    std::cout << "Apres suppression de 20: ";
    liste.afficher();
    
    std::cout << "Parcours avec iterateur: ";
    for (auto it = liste.begin(); it != liste.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    return 0;
}