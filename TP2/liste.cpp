// LIFAP6 - Automne 2017 - R. Chaine

#include <cstdio>
#include "element.h" //offrant le type Elem
#include "liste.h"
//#include <cassert> //Si on veut faire des tests de preconditions en mode debug

Liste::Liste()
{
    ad=0; //this->ad=0;
    taille=0;
    sentinelle=new Cellule;
    sentinelle->psuivant = ad;  
}

bool Liste::testVide() const
{
    return taille==0; //this->ad==0;
}

Elem Liste::premierElement() const
{
    return ad->info; //this->ad->info;
}

Cellule * Liste::premiereCellule() const
{
    return ad; //this->ad;
}

Cellule * Liste::celluleSuivante(const Cellule *c) const
{
  return c->psuivant;
}

Elem Liste::elementCellule(const Cellule * c) const
{
  return c->info;
}

#ifndef _RECURSIF 
void Liste::affichage() const
{
  std::printf("Liste (it) ");
  Cellule *temp=ad; // Cellule *temp=this->ad;
  while(temp!=0)
    {
      affichageElement(temp->info);
      temp=temp->psuivant;
    }
  std::putchar('\n');
}
#endif

void Liste::ajoutEnTete(const Elem & e)
{
  //Creation d'une nouvelle Cellule
  Cellule *temp=new Cellule;
  temp->info=e;
  temp->psuivant=this->ad;//... qui pointe sur la premiere Cellule de *this
  ad=temp; // this->ad=temps; *temp devient la premiere Cellule de *this
  taille++; // this->taille++;
  sentinelle->psuivant = ad;
}

void Liste::suppressionEnTete()
{
  //assert(testVide()); //Si on veut faire des tests en mode debug
  Cellule *temp = ad; // temp=this->ad; On memorise l'adresse de la premiere Cellule
  ad=ad->psuivant; //this->ad=this->ad->psuivant; La deuxieme Cellule de *this devient la premiere
  sentinelle->psuivant = ad;
  delete temp;//L'espace occupe par la Cellule abandonnee est restitue
  taille--; // this->taille--;
}

#ifndef _RECURSIF 
void Liste::vide()
{
  while(!testVide()) //while(!this->testVide())
    {
      suppressionEnTete(); //this->suppressionEnTete();
    }
}
#endif

#ifndef _RECURSIF 
void Liste::ajoutEnQueueConnaissantUneCellule(const Elem & e, Cellule *c)
// procedure interne au module : 
// *this NON VIDE et c est l'adresse d'une Cellule de *this
{
  //assert(!testVide()); //Si on veut faire des tests en mode debug
  Cellule *temp=c;
  while(temp->psuivant!=0)
    temp=temp->psuivant;
  //temp pointe sur la derniere cellule
  temp->psuivant=new Cellule;
  temp->psuivant->info=e;
  temp->psuivant->psuivant=0;
  taille++; // this->taille++;
}
#endif

void Liste::ajoutEnQueue(const Elem & e)
{ // Remarque : Si on utilisait une cellule sentinelle, il ne serait
  // plus necessaire de distinguer le cas vide du cas non vide.
  if(this->testVide())
    this->ajoutEnTete(e);
  else
    this->ajoutEnQueueConnaissantUneCellule(e,this->ad);
}


Liste::Liste(const Liste & l)
{ 
  this->ad=0;
  this->taille=0;
  if(!l.testVide())
    {
      Cellule *temp1=l.ad; 
      this->ajoutEnQueue(temp1->info);
      Cellule *temp2=this->ad;
      temp1=temp1->psuivant;
      while(temp1!=0)
      { //Il reste des elements a ajouter
          this->ajoutEnQueueConnaissantUneCellule(temp1->info,temp2);
          temp2=temp2->psuivant; //Ainsi temp2 pointe sur la derniere cellule de *this
          temp1=temp1->psuivant; //tmp1 pointe sur la premiere Cellule de l
                                // dont l'info n'a pas ete ajoutee a *this
      }
    }
}

Liste::~Liste()
{
  this->vide();
}

Liste & Liste::operator=(const Liste & l)
{
  if (this!=&l)
    {
      this->vide();
      if(!l.testVide())
	   {
	     Cellule *temp1=l.ad;
	     this->ajoutEnQueue(temp1->info);
	     Cellule *temp2=this->ad;
	     temp1=temp1->psuivant;
         while(temp1!=0)
	      { //Il reste des elements a ajouter
	        this->ajoutEnQueueConnaissantUneCellule(temp1->info,temp2);
	        temp2=temp2->psuivant; //Ainsi temp2 pointe sur la derniere cellule de *this
	        temp1=temp1->psuivant;
	      }
	   }
     }
  return *this;
}

#ifdef _RECURSIF
// Version recursive de certaines fonctions/procedures
// pour lesquelles on a donne une version iterative plus haut

//Procedure interne au module
void Liste::affichageDepuisCellule(const Cellule * c) const
{
    if(c!=0) //il reste des cellules a afficher
    {
        affichageElement(c->info);
        affichageDepuisCellule(c->psuivant);//this->afficheDepuisCellule(c->psuivant);
    }
}

void Liste::affichage() const
{
    std::printf("Liste (rec) :");
    affichageDepuisCellule(ad); // this->afficheDepuisCellule(this->ad);
    std::putchar('\n');
}

void Liste::vide()
{
    if(!testVide()) //  if(!this->testVide())
    {
        suppressionEnTete(); //this->suppressionEnTete()
        vide(); //this->vide()
    }
}

void Liste::ajoutEnQueueConnaissantUneCellule(const Elem & e, Cellule *c)
//procedure interne au module :
// *this NON VIDE et c est l'adresse d'une Cellule de *this
{
    //assert(!testVide()); //Si on veut faire des tests en mode debug
    if(c->psuivant==0)
    {
        c->psuivant=new Cellule;
        c->psuivant->info=e;
        c->psuivant->psuivant=0;
        taille++; // this->taille++;
    }
    else
        this->ajoutEnQueueConnaissantUneCellule(e,c->psuivant);
}

#endif
