#include "liste.h"
#include <iostream>
using namespace std;

//Constructeurs-------------------------------------------------------------
Liste::Liste()
{
    ad = nullptr;
    taille = 0;
}

Liste::~Liste()
{
    while(ad != nullptr){
        Cellule *tmp = ad;
        ad = ad->psuivant;
        delete tmp;
    }
}


void Liste::ajoutEnTete(const Elem & e){
    Cellule * cell = new Cellule;
    cell->info = e;
    cell->psuivant = ad;
    ad = cell;
    taille++; 
    for( int i = 0; i< taille;i++){
        cell = cell->psuivant;
    }
    cell->psuivant = ad;


}


void Liste::affichage() const{
    Cellule *tmp = ad;
    while(tmp != nullptr){
        cout << tmp->info << " ";
        tmp = tmp->psuivant;
    }
    cout << endl << "Taille : " << taille << endl;
}

