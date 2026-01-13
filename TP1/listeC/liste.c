#include "liste.h"
#include <cstdio>
//Constructeurs-------------------------------------------------------------
using namespace std;


void initialiseListeDefaut(Liste *pl){
    pl->ad = NULL;
    pl->nb_elem = 0;
}

void testamentListe(Liste *pl);
{
    while(pl->ad != nullptr){
        Cellule *tmp = ad;
        pl->ad = pl->ad->psuivant;
        free (tmp);
    }
}


void ajoutEnTeteListe(Elem e,Liste *pl){
    Cellule * cell = malloc (sizeof(Cellule));
    pl->nb_elem++; 
    cell->info = e;
    cell->psuivant = pl->ad;
    pl->ad = cell;
}


void affichageListe(Liste l){
    Cellule *tmp = l.ad;
    while(tmp != nullptr){
        printf ( tmp->info);
        printf (" ");
        tmp = tmp->psuivant;
    }
    cout << endl << "Taille : " << taille << endl;
}

