#include <cstdio>
#include "element.h" //offrant le type Elem
#include "liste.h"
#include <iostream>
//#include <cassert> //Si on veut faire des tests de preconditions en mode debug

Liste::Liste()
{
    ad=0; //this->ad=0;
    taille=0;
    sentinelle=new Cellule;
    sentinelle->psuivant = ad;  
}


bool Liste::testVide() const{
    return this->taille == 0;
}


Elem Liste::premierElement() const{
    return this->ad->info;
}

Cellule * Liste::premiereCellule() const{
    return this->ad;
}

Cellule * Liste::celluleSuivante(const Cellule *pc) const{
    return pc->psuivant;
}


Elem Liste::elementCellule(const Cellule * pc) const{
    pc->info;
}


void Liste::affichage() const{
    Cellule * tmp;
    tmp = this->ad;
    while (tmp->psuivant !=nullptr){
        affichageElement(tmp->info);
        tmp = tmp->psuivant;
    }
}


void Liste::ajoutEnTete(const Elem & e){
    Cellule * nouv = new Cellule;
    nouv->info = e;
    nouv->psuivant = this->ad;
    this->ad = nouv;
    this->taille++;
    sentinelle->psuivant = this->ad; //pour actualiser vers quoi pointe la sentinelle
}


void Liste::suppressionEnTete(){
    Cellule * tmp = ad;
    if (this->taille == 0){
        //rien
    }
    else{
        this->ad = this->ad->psuivant;
        sentinelle->psuivant = ad;  
        delete tmp;
        this->taille--;
    }
}

void Liste::ajoutEnQueue(const Elem & e){
    Cellule * tmp = this->sentinelle->psuivant;//cible le première élément
    if (tmp == nullptr){
        this->sentinelle->psuivant = new Cellule;
        this->sentinelle->psuivant->info = e;
        this->sentinelle->psuivant->psuivant = nullptr;
    }
    else{
        while (tmp->psuivant!=nullptr){
            tmp = tmp->psuivant;
        }
        tmp->psuivant = new Cellule;
        tmp->psuivant->info = e;
        tmp->psuivant->psuivant = nullptr;
    }
    this->taille++;
}


Liste::~Liste()
{
  this->vide();
}
