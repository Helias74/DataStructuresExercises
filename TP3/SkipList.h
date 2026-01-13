// LIFAPC - Automne 2023 - R. Chaine

#ifndef _SKIPLIST
#define _SKIPLIST

#include "element.h" //offrant le type Elem
#define NB_MAX_NIVEAUX 15
class SkipList; // declaration

class Cellule
{
    friend class SkipList;

    private :
        Elem info;
        Cellule *p_suiv[NB_MAX_NIVEAUX];
        int nb_niv; // nb de niveaux dans la cellule < NB_MAX_NIVEAUX
        // On peut aussi utiliser un tableau dynamique fait maison
        // ou bien la classe vector<Cellule *> de la STL
};

class SkipList
{
    public :
    //Constructeurs-------------------------------------------------------------
    SkipList(int proba=50);
    //Postcondition : la SkipList *this est  initialisee comme etant vide,
    // proba est un entier <=99 correspondant au pourcentage de chance
    // d'avoir pile lors d'un tirage au sort
    
    SkipList(const SkipList & l);
    //Postcondition :  la SkipList *this est initialisee en copie profonde de l
    //         (mais elles sont totalement independantes l'une de l'autre et leurs
    //          differents niveaux peuvent etre composes d'elements differents)
    
    
    //Destructeur---------------------------------------------------------------
    ~SkipList();
     //Postcondition : l'espace occupe par *this  peut etre restitue
    
    //Affectation---------------------------------------------------------------
    SkipList & operator = (const SkipList & l);
    //Precondition : aucune
    //       (la SkipList *this a affecter et l doivent etre initialisees)
    //Postcondition : la SkipList *this correspond a une copie profonde de l
    //         (mais elles sont totalement independantes l'une de l'autre et leurs
    //          differents niveaux peuvent etre composes d'elements differents)
    
    bool testVide() const;
    //Precondition : aucune (*this initialisee)
    //Resultat : true si *this est vide, false sinon
    
    Elem elementCellule(const Cellule * pc) const;
    //Precondition : pc adresse valide d'une Cellule de la SkipList *this
    //Résultat : valeur de l'Elem contenu dans la Cellule
    
    void affichage() const;
    //Precondition : aucune (*this initialisee)
    //Postcondition : Affichage exhaustif de tous les éléments de *this
    
    void insere(const Elem & e);
    //Precondition : aucune (*this et e initialises)
    //Postcondition : L'Elem e est ajoute a sa place dans la sequence triee
    // contenue dans *this, l'apparition d'un doublon est autorisee
    
    void insereSansDoublon(const Elem & e);
    //Precondition : aucune (*this et e initialises)
    //Postcondition : L'Elem e est ajoute a sa place dans la sequence triee
    // contenue dans *this, sauf s'il est deja present : pas de doublon
    
    
    void suppressionEnTete();
    //Precondition : this->testVide()==false
    //Postcondition : la SkipList *this perd son premier element
    
    void vide();
    //Precondition : aucune (*this initialisee)
    //Postcondition : this->testVide()==true (tous les elements sont retires)

    
    const Cellule * rechercheElement(const Elem & e) const;
    //Precondition : aucune
    //               (*this initialisee)
    //Resultat : Adresse d'une Cellule de *this contenant e, nullptr sinon
    //           Attention : la SkipList *this pourrait ensuite etre modifiee à travers
    //           la connaissance de l'adresse d'une de ses cellules d'ou le const
    
    int nbNiveauxPourNouvelleCellule() const;
    //Precondition : aucune (*this initialisee)
    //Resultat : nombre de fois consecutives ou on obtient pile a un tirage au sort
    
    int nbNiveaux() const;
    //Precondition : aucune (*this initialisee)
    //Resultat : nombre de niveaux de la skiplist
    
    bool testSaturation() const;
    //Precondition : aucune (*this initialisee)
    //Resultat : true si le nombre de niveaux atteint NB_MAX_NIVEAUX
    
    
    private :
    //Donnees membres-----------------------------------------------------------
        Cellule *ad;   // ad contient l'adresse de la Cellule sentinelle
        int taille;    // nb d'elements dans la skiplist
        int probaPile; // donne sous forme d'un pourcentage
};


#endif
