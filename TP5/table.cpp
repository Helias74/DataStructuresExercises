#include "table.h"


Table::Table() {
    for (size_t i = 0; i < M; ++i)
        occupe[i] = false;
}


void Table::afficher() const{
    std::cout<<"Affichage liste achage : "<<std::endl;
    for (int i=0;i<M;i++){
        if (occupe[i]==true){
            std::cout<<"cle place numéro i : "<<cles[i].valeur<<std::endl;
            std::cout<<"info place numéro i : "<<infos[i].prix<<std::endl;
        }
        std::cout<<std::endl<<std::endl;
    }
}


unsigned int fonctionHachage(const Cle& c) {
    return c.valeur % M;
}


bool Table::inserer(const Cle& c, const Info& i){
    unsigned int indiceInsertion = fonctionHachage(c);
    unsigned int i = indiceInsertion;
    while (occupe[i]==true){
        i++;
    }
}


