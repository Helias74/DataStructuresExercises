#ifndef ARBRE_BINAIRE_H
#define ARBRE_BINAIRE_H

#include <iostream>
using namespace std;

class Element{
    private:
        int element;
    public:
        Element();
        Element(int e);
        bool operator<(const Element& autre) const;
        bool operator>(const Element& autre) const;
        bool operator==(const Element& autre) const;
        bool operator!=(const Element& autre) const;
        bool operator<=(const Element& autre) const;
        bool operator>=(const Element& autre) const;
        void printElement ();
};

class ArbreBinaire {
public:
    struct Noeud {
        Element val;
        Noeud* gauche;
        Noeud* droite;
        bool aSousArbreDroit; //true si sous arbre sinon false

        Noeud(Element v) : val(v), gauche(nullptr), droite(nullptr),aSousArbreDroit(true) {}
    };
    //donnée membre
    Noeud* racine; 
    Noeud* plusPetit;

    // --- Constructeurs / destructeur
    ArbreBinaire();                           // (1)
    //ArbreBinaire(const ArbreBinaire& autre);  // (6)
    ~ArbreBinaire();                          // (5)

    // --- Opérateur d’affectation
    //ArbreBinaire& operator=(const ArbreBinaire& autre); // (7)

    
    
    // --- Méthodes Elementernes publiques (simplifiées)
    Noeud* copier(Noeud* autre);
    void detruire(Noeud* n);
    void inserer(Noeud*& n, Element v);
    bool rechercher(Noeud* n, Element v) const;
    void afficherPrefixe(Noeud* n) const;
    void afficherInfixe(Noeud* n) const;
    void afficherPostfixe(Noeud* n) const;
    Noeud * operator= (Noeud* autre);
    //void afficherStructure(Noeud* n, Element profondeur) const;
    void coudreInterne(Noeud* &n, Noeud* succ);

    void coudreABR();
    void afficherCousu() const;
};

#endif