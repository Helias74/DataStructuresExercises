#include <iostream>
#include "arbre_binaire.h"

int main() {
    std::cout << "===== Test d'Arbre Binaire de Recherche =====" << std::endl;

    // Création d'un arbre vide
    ArbreBinaire arbre;

    // Insertion de quelques éléments
    Element e1(50);
    Element e2(30);
    Element e3(70);
    Element e4(20);
    Element e5(40);
    Element e6(60);
    Element e7(80);

    arbre.inserer(arbre.racine, e1);
    arbre.inserer(arbre.racine, e2);
    arbre.inserer(arbre.racine, e3);
    arbre.inserer(arbre.racine, e4);
    arbre.inserer(arbre.racine, e5);
    arbre.inserer(arbre.racine, e6);
    arbre.inserer(arbre.racine, e7);

    // Affichage des parcours
    std::cout << "\n--- Parcours prefixe (R, G, D) ---" << std::endl;
    arbre.afficherPrefixe(arbre.racine);

    std::cout << "\n--- Parcours infixe (G, R, D) ---" << std::endl;
    arbre.afficherInfixe(arbre.racine);

    std::cout << "\n--- Parcours postfixe (G, D, R) ---" << std::endl;
    arbre.afficherPostfixe(arbre.racine);

    std::cout << "\n===== Fin des tests =====" << std::endl;
    return 0;
}