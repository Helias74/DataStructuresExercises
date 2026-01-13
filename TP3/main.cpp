// LIFAPC - Automne 2023- R. Chaine

#include "element.h"
#include "SkipList.h"
#include <cstdio> //printf
#include <cstdlib> // srand, rand
#include <cassert> // assert
#include <ctime> // time
#include <cstddef> //NULL
#include <iostream>
#include <chrono>
#include <thread> 
#include <cstdlib> /*atoi*/
#include <vector>
#include <fstream> // pour std::ofstream



int main() {
  std::srand(time(NULL));
  const int NB_SKIP_LIST = 1000;
  const int tailleListe =10000;
  std::chrono::time_point<std::chrono::system_clock> start, end;
  SkipList tab[NB_SKIP_LIST];
  float tempsInsertion[tailleListe];
  for (int i = 0; i<NB_SKIP_LIST;i++){
    tab[i] = SkipList(1/2);
  }
  int n = 0;
  while (n<tailleListe){

    float total = 0;
    for (int i = 0; i<NB_SKIP_LIST;i++){
      int y = rand() % 100000;
      start = std::chrono::system_clock::now();
      tab[i].insereSansDoublon(y);
      end = std::chrono::system_clock::now();
      total +=  std::chrono::duration_cast<std::chrono::microseconds>(end-start).count();
    }
    tempsInsertion[n] = total/NB_SKIP_LIST;
    n++;
  }

    //Écriture dans un fichier texte
    std::ofstream fichier("temps_insertion.txt");
    for (int n = 0; n < tailleListe; n++) {
        fichier << n << " " << tempsInsertion[n] << "\n";
    }
    fichier.close();

    std::cout << "Données sauvegardées dans temps_insertion.txt\n";
    return 0;
}
  

