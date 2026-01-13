#include <cstdio>
#include "element.h" //offrant le type Elem
#include "listetriee.h"
//#include <cassert> //Si on veut faire des tests de preconditions en mode debug

ListeTriee::ListeTriee()
{
    ad=0; //this->ad=0;
    taille=0;
    sentinelle=new Cellule;
    sentinelle->psuivant = ad;  
}
bool ListeTriee::testVide() const
{
    return taille==0; //this->ad==0;
}

Elem ListeTriee::premierElement() const
{
    return ad->info; //this->ad->info;
}

Cellule * ListeTriee::premiereCellule() const
{
    return ad; //this->ad;
}

Cellule * ListeTriee::celluleSuivante(const Cellule *c) const
{
  return c->psuivant;
}

Elem ListeTriee::elementCellule(const Cellule * c) const
{
  return c->info;
}

void ListeTriee::affichage() const
{
  std::printf("ListeTriee (it) ");
  Cellule *temp=ad; // Cellule *temp=this->ad;
  while(temp!=0)
    {
      affichageElement(temp->info);
      temp=temp->psuivant;
    }
  std::putchar('\n');
}

void ListeTriee::vide()
{
  while(!testVide()) //while(!this->testVide())
    {
      suppressionEnTete(); //this->suppressionEnTete();
    }
}


void ListeTriee::inserer(const Elem & e){
    Cellule * tmp;
    tmp = this->sentinelle;
    while (tmp->psuivant !=nullptr and tmp->psuivant->info<e){
        tmp = tmp->psuivant;
    }
    Cellule * nouv = new Cellule;
    nouv->info = e;
    nouv->psuivant = tmp->psuivant;
    tmp->psuivant = nouv;
    this->taille++;
}










ListeTriee::~ListeTriee()
{
  this->vide();
}