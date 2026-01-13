#ifndef TABLE_H
#define TABLE_H

#include "cle.h"
#include "info.h"
#include <iostream>

const size_t M = 1000; // Taille maximale de la table

class Table {
public:
    //Données membres

    Cle cles[M];//contient les clés
    Info infos[M];//contient les infos
    bool occupe[M]; // indique si la case est utilisée

    //constructeur
    Table();

    //fonctions membres (pour le moment rien implémenté)
    
    bool inserer(const Cle& c, const Info& i);
    bool rechercher(const Cle& c, Info& resultat) const;
    bool supprimer(const Cle& c);
    void afficher() const;//affiche l'ensembe des éléments (clé // info // numéro dans la table )
    unsigned int fonctionAchage (const Cle& c); //fonction de achage mettant les éléments dans le tableau modulo M
};

#endif