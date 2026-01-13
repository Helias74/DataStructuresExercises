#include "arbre_binaire.h"
#include <iostream>

// --- surchagrge d'élément 

Element::Element() : element(0) {}
Element::Element(int e) : element(e) {}

// --- Opérateurs de comparaison ---
bool Element::operator<(const Element& autre) const {
    return element < autre.element;
}

bool Element::operator>(const Element& autre) const {
    return element > autre.element;
}

bool Element::operator==(const Element& autre) const {
    return element == autre.element;
}

bool Element::operator!=(const Element& autre) const {
    return element != autre.element;
}

bool Element::operator<=(const Element& autre) const {
    return element <= autre.element;
}

bool Element::operator>=(const Element& autre) const {
    return element >= autre.element;
}



void Element::printElement (){
    std::cout<<element;
}



// --- Constructeurs / destructeur ---

ArbreBinaire::ArbreBinaire(){
    racine =nullptr;
    plusPetit =nullptr; 
}

bool ArbreBinaire::rechercher(Noeud * n, Element v) const{
    //cas d'arrêt
    if (n == nullptr){
        return false;
    }

    if (v == n->val){
        return true;
    }


    if(v > n->val ){
        ArbreBinaire::rechercher(n->droite,v);
    }
    if(v < n->val ){
        ArbreBinaire::rechercher(n->gauche,v);
    }
    return true;

}

void ArbreBinaire::inserer(Noeud *& n, Element v){
    if (n == nullptr) {
        n = new Noeud(v);
        return;
    }
    if (v < n->val) {
        inserer(n->gauche, v);
    } 
    else if (v > n->val) {
        inserer(n->droite, v);
    }
}


void  ArbreBinaire::afficherPrefixe(Noeud* n) const{
    if (n == nullptr){
        return;
    }
    
    n->val.printElement();
    std::cout<<endl;
    afficherPrefixe(n->gauche);
    afficherPrefixe(n->droite);
}


void  ArbreBinaire::afficherPostfixe(Noeud* n) const{
    if (n == nullptr){
        return;
    }
    afficherPostfixe(n->gauche);
    afficherPostfixe(n->droite);
    n->val.printElement();
    std::cout<<endl;
}


void  ArbreBinaire::afficherInfixe(Noeud* n) const{
    if (n == nullptr){
        return;
    }
    afficherInfixe(n->gauche);
    n->val.printElement();
    std::cout<<endl;
    afficherInfixe(n->droite);
}


ArbreBinaire::~ArbreBinaire() {
    detruire(racine);
}

void ArbreBinaire::detruire(Noeud* n) {
    if (n == nullptr)
        return;

    detruire(n->gauche);
    detruire(n->droite);

    delete n;
}


ArbreBinaire::Noeud* ArbreBinaire::copier(Noeud* autre){
     if (autre == nullptr){
        return nullptr;
    }
    Noeud* n = new Noeud(autre->val);
    
    n->gauche = (autre->gauche);
    n->droite = (autre->droite);

    return n;
}

/*
ArbreBinaire::Noeud * ArbreBinaire::operator= (Noeud* autre){
    
}
*/



void ArbreBinaire::coudreInterne(Noeud* &n, Noeud* succ) {
    if (n == nullptr) return;

    // On descend à gauche (si gauche null -> alors cas d'arrêt) 
    coudreInterne(n->gauche, n);

    // Si rien à droite -> droite change pour prendre la valeur du successeur
    if (n->droite == nullptr) {
        n->droite = succ;         
        n->aSousArbreDroit = false;//car modification faite
    } 
    else {
        // Sinon on descend à droite en gardant le même successeur
        coudreInterne(n->droite, succ);
    }
}

void ArbreBinaire::coudreABR() {
    //Obtention du plus petit élément (parcours full gauche)
    Noeud *tmp = racine;
    while (tmp->gauche != nullptr){
        tmp = tmp->gauche;
    }
    plusPetit = tmp;
    //On vient coudre
    Noeud *succ = nullptr;
    Noeud *n = racine;
    coudreInterne(n,succ);
}

void ArbreBinaire::afficherCousu() const{
    Noeud *tmp = plusPetit;
    bool vert;
    while (tmp->droite!=nullptr){
        vert=false;
        //cas ou on a un vert (faux droite)
        if (tmp->droite->aSousArbreDroit==false){
            tmp=tmp->droite;  
            vert = !tmp->aSousArbreDroit;
            cout<<tmp->val;
        }
        //cas pas de faux droite et déjà allé à gauche
        else if (vert == true and tmp->droite->aSousArbreDroit==true){
            tmp=tmp->droite;  
            vert = !tmp->aSousArbreDroit;
            std::cout<<tmp->val<<std::endl;
        }
        //cas où pas de fils à gauche et pas de faux
        else if (tmp->gauche==nullptr){
            tmp=tmp->droite;
            vert = !tmp->aSousArbreDroit;
            std::cout<<tmp->val<<std::endl;
        }
        else{
            while (tmp->gauche != nullptr){
                tmp = tmp->gauche;
            }
            std::cout<<tmp->val<<std::endl;
        }
    }
}









