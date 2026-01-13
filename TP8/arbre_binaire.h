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
        int hauteur;
        int diff; 

        Noeud(Element v) : val(v), gauche(nullptr), droite(nullptr),hauteur (1),diff(0) {}
    };

    Noeud* racine; //donnée membre

    // --- Constructeurs / destructeur
    ArbreBinaire();                           // (1)
    //ArbreBinaire(const ArbreBinaire& autre);  // (6)
    ~ArbreBinaire();                          // (5)

    // --- Opérateur d’affectation
    //ArbreBinaire& operator=(const ArbreBinaire& autre); // (7)

    
    
    // --- Méthodes Elementernes publiques (simplifiées)
    Noeud* copier(Noeud* autre);
    void detruire(Noeud* n);
    //On insère dans un AVL (Pas simple ABR)
    void inserer(Noeud*& n, Element v);
    bool rechercher(Noeud* n, Element v) const;
    void afficherPrefixe(Noeud* n) const;
    void afficherInfixe(Noeud* n) const;
    void afficherPostfixe(Noeud* n) const;
    Noeud * operator= (Noeud* autre);
    void afficherStructure(Noeud* n, int profondeur = 0) const;
    int majHauteur(Noeud * n);
    int max (int a,int b);
    void majDiff (Noeud * n);//appelé dans Maj hauteur
    void rotationDroite (Noeud *& pN);
    void rotationGauche (Noeud *& pN);
    void rotationDoubleDroite (Noeud *& pN);
    void rotationDoubleGauche (Noeud *& pN);
};

#endif