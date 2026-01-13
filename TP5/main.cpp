#include "table.h"
#include <iostream>

int fibo (int n){
    if (n<=1){
        return 1;
    }
    int u0=1;
    int u1=1;
    int res;
    for (int i=1;i<n;i++){
        res = u0 + u1;
        u0=u1;
        u1=res;
    }
    return res;
}




int main() {
    Table t; // création d'une table vide

    Cle c1(42);     // clé du produit
    Info i1(3.99);  // prix du produit

    // insertion d’un seul élément
    if (t.inserer(c1, i1)) {
        std::cout << "Insertion réussie !" << std::endl;
    } else {
        std::cout << "Échec de l'insertion." << std::endl;
    }

    // affichage du contenu de la table
    t.afficher();

    return 0;
}