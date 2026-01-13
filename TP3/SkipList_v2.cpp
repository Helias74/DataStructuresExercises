#include <cstdio>
#include <iostream>
#include "element.h" //offrant le type Elem
#include "SkipList.h"
#include <cassert> //Si on veut faire des tests de preconditions en mode debug
#include <cstddef> //nullptr
#include <ctime>     // pour time()
#include <iostream>
#include <chrono>
#include <thread> 
#include <cstdlib> /*atoi*/
#include <vector>



SkipList::SkipList(int proba)
{
    ad=new Cellule; //this->ad
    ad->nb_niv=1;
    ad->p_suiv[0]=nullptr;
    taille=0; //this->taille
    probaPile=proba; //this->probaPile
    std::printf("SkipList initialisee avec stockage d'une probabilite\n");
}

bool SkipList::testVide() const{
    return this->ad->p_suiv[0]== nullptr; //return taille==0;
}

Elem SkipList::elementCellule(const Cellule * pc) const{
    return pc->info;
}

void SkipList::affichage() const{
    Cellule * tmp;
    tmp = ad;//tmp = sentinelle
    for (int i=0;i<this->ad->nb_niv;i++){
        while (tmp->p_suiv[i]!=nullptr){
            std::cout<<tmp->p_suiv[i]->info<<"  ";
            tmp = tmp->p_suiv[i];
        }
        tmp = ad;
        std::cout<<std::endl;
    }
}

void SkipList::insere(const Elem & e){
    Cellule * tmp;
    tmp = ad;
    for (int i=ad->nb_niv-1;i>=0;i--){
        while (tmp->p_suiv[i]!=nullptr and tmp->p_suiv[i]->info<e){
            tmp = tmp->p_suiv[i];
        }
    }
    if (tmp->p_suiv[0]==nullptr){
        //cas où on doit insérer en bout de liste 
        Cellule * nouv = new Cellule;
        nouv->info = e;
        int nouv_niv = 1;
        while (nouv_niv < ad->nb_niv && rand() % 2 == 0) {
            nouv_niv++;
        }
        for (int i = 0 ; i<tmp->nb_niv and i<nouv_niv ;i++){
            tmp->p_suiv[i] = nouv->p_suiv[i];
        }
        for (int i = 0 ; i<nouv_niv ;i++){
            nouv->p_suiv[i] = nullptr;
        }

    }
    else{
        //cas où on doit insérer dans la liste
        Cellule * nouv = new Cellule;
        nouv->info = e;
        int nouv_niv = 1;
        while (nouv_niv < ad->nb_niv && rand() % 2 == 0) {
            nouv_niv++;
        }
        for (int i = 0 ; i<tmp->nb_niv and i<nouv_niv ;i++){
            nouv->p_suiv[i] =  tmp->p_suiv[i];
        }
        for (int i = 0 ; i<nouv_niv ;i++){
            tmp->p_suiv[i] = nouv->p_suiv[i];
        }
    }
    this->taille++;
}