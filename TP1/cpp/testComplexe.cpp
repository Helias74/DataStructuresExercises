// LIFAP6 - Automne 2017 - R. Chaine
#include <iostream>
#include "reel.h"
#include "nombreComplexe.h"

int main()
{
    Reel r(5.0);
    Complexe c1,c2(PI,r),c3(c2);
    c2.affiche();
    std::cout << c3 << std::endl;
    c2=c1;
    c2=c3+c3;
    std::cout << nbComplexesVivants() << std::endl;
    testPassageParValeur(c2);
    std::cout << nbComplexesVivants() << std::endl;
    std::cout << "Entrez la partie reelle puis la partie imaginaire d'un Complexe" << std::endl;
    std::cin >> c3;
    c3.affiche();
    return 0;
}

