// LIFAPC - Automne 2023 - R. Chaine

#include <cstdio>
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

bool SkipList::testVide() const
{
    return taille==0; //this->taille==0;
                      //this->ad->p_suiv[0]=nullptr;
}


Elem SkipList::elementCellule(const Cellule * c) const
{
  assert(c!=nullptr); // une autre precondition est que
                      // c pointe sur une cellule de *this
  return c->info;
}

void SkipList::affichage() const
{
    std::printf("Affichage SkipList : \n");
  for(int i=0; i<ad->nb_niv; i++) // Le nb de niveaux de la skiplist est le nb
                                  // de niveaux de la cellule sentinelle
  {
   Cellule *temp=ad->p_suiv[i]; // Pointe sur 1ere cellule du niveau i car
                                // la cellule sentinelle contient l'adresse de la
                                // premiere Cellule de chaque niveau
   while(temp!=nullptr)
    {
      affichageElement(temp->info);
      temp=temp->p_suiv[i];
    }
   std::putchar('\n');
  }
}


void SkipList::insere(const Elem & e)
{
  //Creation d'une nouvelle Cellule
  Cellule *pnew=new Cellule;
  pnew->info=e;
  int nb = this->nbNiveauxPourNouvelleCellule();
    //std::printf("Nb de niveaux de la nouvelle cellule : %d \n", nb);
  if ((nb>ad->nb_niv) && (ad->nb_niv+1 <= NB_MAX_NIVEAUX))
  { // Augmentation du nb de niveaux de la skiplist
    // avec une petite adaptation ou on empeche que la skiplist
    // augmente de plus d'un niveau lors d'une insertion
      ad->nb_niv++;
      ad->p_suiv[ad->nb_niv-1]=nullptr; //ajout d'un niveau dans la skip_list
      nb=ad->nb_niv; // plafonnement du nombre de niveaux pour la nouvelle cellule
  }
  pnew->nb_niv=nb;
  Cellule *ptr=ad; //this->ad
  for (int niv=ad->nb_niv-1; niv>=0; niv--)// pour chaque niveau
  { // on localise la cellule precedent celle de l'element insere
      while ((ptr->p_suiv[niv]!=nullptr)&&(ptr->p_suiv[niv]->info<e))
          ptr=ptr->p_suiv[niv];
      assert((ptr->p_suiv[niv]==nullptr)||(ptr->p_suiv[niv]->info>=e));
      //printf("Localisation effectuee dans le niveau %d\n", niv);
      if (niv<nb) // chainage de la nouvelle cellule dans le niveau niv
      {
          pnew->p_suiv[niv]=ptr->p_suiv[niv];
          ptr->p_suiv[niv]=pnew;
      }
      // attention, quand niv est decremente on ne repart pas du debut du niveau au dessous,
      // on repart de la Cellule pointee par ptr sur laquelle on s'est arrete
  }
  taille++; // this->taille++;
}

void SkipList::insereSansDoublon(const Elem & e)
{
    //Creation d'un tableau d'adresse pour memoriser l'adresse des cellules precedentes
    // dans chaque niveau
    Cellule *memo[NB_MAX_NIVEAUX];
    Cellule *ptr=ad; //this->ad
    // Localisation par niveau decroissant
    for (int niv=ad->nb_niv-1; niv>=0; niv--)// pour chaque niveau de la SkipList
    { // on localise la cellule precedant e
        while ((ptr->p_suiv[niv]!=nullptr)&&(ptr->p_suiv[niv]->info<e))
            ptr=ptr->p_suiv[niv];
        assert((ptr->p_suiv[niv]==nullptr)||(ptr->p_suiv[niv]->info>=e));
        memo[niv]=ptr;
        // attention, quand niv est decremente on ne repart pas du debut du niveau au dessous,
        // on repart de la Cellule pointee par ptr sur laquelle on s'est arrete
    }
    if ((ptr->p_suiv[0]==nullptr)||(ptr->p_suiv[0]->info!=e))// e non present dans la SkipList
    { // on cree une nouvelle cellule pour e et on l'insere dans des niveaux croissants
      // tant qu'un tirage donne pile
      Cellule *pnew=new Cellule;
      pnew->info=e;
      int nb = this->nbNiveauxPourNouvelleCellule(); // faisons tous les tirages d'un coup
      //printf("Nb de niveaux de la nouvelle cellule : %d \n", nb);
      if ((nb>ad->nb_niv) && (ad->nb_niv+1 <= NB_MAX_NIVEAUX))
        { // Augmentation du nb de niveaux de la skiplist
            // avec une petite adaptation ou on empeche que la skiplist
            // augmente de plus d'un niveau lors d'une insertion
            ad->nb_niv++;
            ad->p_suiv[ad->nb_niv-1]=nullptr; // ouverture d'un nouveau niveau dans la sentinelle
            nb=ad->nb_niv; // plafonnement de nb
            //printf("Ramené à : %d \n", nb);
            memo[nb-1]=ad; // la sentinelle precedera la nouvelle cellule dans ce nouveau niveau
        }
        pnew->nb_niv=nb;
        for (int niv=0; niv<nb; niv++) // pour tous les niveaux de la nouvelle cellule
        { // chainage de la nouvelle cellule dans le niveau niv
            pnew->p_suiv[niv]=memo[niv]->p_suiv[niv];
            memo[niv]->p_suiv[niv]=pnew;
        }
      taille++; // this->taille++;
    }
    else
    {
     assert(ptr->p_suiv[0]->info==e); // e est deja dans la SkipList
    }
}

void SkipList::suppressionEnTete()
{
  assert(!testVide());
  Cellule *temp = ad->p_suiv[0]; // On memorise l'adresse de la premiere Cellule
  int nb=ad->p_suiv[0]->nb_niv;
  for (int niv=0;niv<nb;niv++)// et on la retire de tous les niveaux dans lesquels elle intervient
      ad->p_suiv[niv]=ad->p_suiv[niv]->p_suiv[niv]; //La deuxieme Cellule du niveau devient la premiere
  delete temp;//L'espace occupe par la Cellule abandonnee est restitue
  taille--; // this->taille--;
}

void SkipList::vide()
{
  while(!testVide()) //while(!this->testVide())
    {
      suppressionEnTete(); //this->suppressionEnTete();
    }
}

SkipList::SkipList(const SkipList & l)
{
  ad=new Cellule; //this->ad
  ad->nb_niv=1;
  ad->p_suiv[0]=nullptr;
  taille=0;
  probaPile=l.probaPile;
  if(!l.testVide())
    {
      Cellule *ptrl=l.ad->p_suiv[0];
      while(ptrl!=nullptr)
      { //Il reste des elements a ajouter
          this->insere(ptrl->info);
          ptrl=ptrl->p_suiv[0];
      }
    }
  std::printf("SkipList initialisee par copie de la sequence d'une autre SkipList, mais l'organisation interne peut etre differente\n");
}

SkipList::~SkipList()
{
  this->vide();
  delete ad;
  std::printf("Juste avant la disparition de la SkipList \n");
}

SkipList & SkipList::operator=(const SkipList & l)
{
  if (this!=&l)
    {
      this->vide();
      ad->nb_niv=1;
      assert(taille==0);
      if(!l.testVide())
        {
            Cellule *ptrl=l.ad->p_suiv[0];
            while(ptrl!=nullptr)
            { //Il reste des elements a ajouter
                this->insere(ptrl->info);
                ptrl=ptrl->p_suiv[0];
            }
        }
     }
    std::printf("Sequence de la SkipList copiee, mais l'organisation interne peut etre differente\n");
  return *this;
}

int SkipList::nbNiveaux() const
{
    return ad->nb_niv; // nb niveaux de la sentinelle
}


bool SkipList::testSaturation() const
{
    return (ad->nb_niv==NB_MAX_NIVEAUX);
}
//Precondition : aucune (*this initialisee)
//Resultat : true si le nombre de niveaux atteint NB_MAX_NIVEAUX, false sinon


int SkipList::nbNiveauxPourNouvelleCellule() const
{
    int h = 1;
    while (rand() < this->probaPile/100.0*RAND_MAX)
        h++;
    return h;
}

