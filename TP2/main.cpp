// LIFAP6 - Automne 2017 - R. Chaine

#include "element.h"
#include "liste.h"
#include "listetriee.h"
#include <cstdio>

ListeTriee fusion(ListeTriee & l1,ListeTriee & l2){
  ListeTriee nouv;
  for (int i = 0;i<l2.taille;i++){
    Cellule * tmp;
    tmp = l2.ad;
    l1.inserer(l2.ad->info);
    l2.ad = l2.ad->psuivant;
    delete tmp;
  }
  l2.taille=0;
  for (int i = 0;i<l1.taille;i++){
    Cellule * tmp;
    tmp = l1.ad;
    nouv.inserer(l1.ad->info);
    l1.ad=l1.ad->psuivant;
    delete tmp;
  }
  l1.taille=0;
  return nouv;
}

int main()
{
  /*Liste lili;
  std::printf("Lili\n");
  lili.affichage();
  for(int i=1;i<5;i++)
    lili.ajoutEnTete(i);
  std::printf("Lili\n");
  lili.affichage();
  for(int i=10;i<15;i++)
    lili.ajoutEnQueue(i);
  std::printf("Lili\n");
  lili.affichage();
  Liste lolo(lili);
  std::printf("Lolo\n");
  lolo.affichage();
  lili.vide();
  std::printf("Lolo\n");
  lolo.affichage();
  lolo=lili;
  printf("Lolo\n");
  lolo.affichage();
  printf("Affichage trie de liste\n");
  lolo.affichage();
  */
   Liste L;
   

    // insertion décroissante en tête
    L.ajoutEnTete(5);
    L.ajoutEnTete(4);
    L.ajoutEnTete(3);
    L.ajoutEnTete(2);
    L.ajoutEnTete(1);
    L.affichage();

    

    

  return 0;
}
