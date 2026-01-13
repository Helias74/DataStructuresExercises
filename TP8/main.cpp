#include <iostream>
#include "arbre_binaire.h"

int main() {
    std::cout << "===== Test d'insertion AVL =====" << std::endl;

    ArbreBinaire avl;

    int valeurs[] = {30, 20, 10, 25, 40, 50, 5, 35, 45};
    int taille = sizeof(valeurs) / sizeof(int);

    for (int i = 0; i < taille; i++) {
        std::cout << "\n----------------------------------------" << std::endl;
        std::cout << "Insertion de : " << valeurs[i] << std::endl;

        avl.inserer(avl.racine, Element(valeurs[i]));

        std::cout << "Structure de l'AVL après insertion :" << std::endl;
        avl.afficherStructure(avl.racine);

        avl.majHauteur(avl.racine);
    }

    std::cout << "\n===== Arbre final =====" << std::endl;
    avl.afficherStructure(avl.racine);

    return 0;
}