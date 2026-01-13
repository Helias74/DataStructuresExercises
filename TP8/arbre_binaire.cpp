#include "arbre_binaire.h"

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
    
}*/

void ArbreBinaire::afficherStructure(Noeud* n, int profondeur) const {
    if (n == nullptr)
        return;

    // On affiche d'abord le sous-arbre droit (pour que l’arbre apparaisse à l’endroit)
    afficherStructure(n->droite, profondeur + 1);

    // Indentation selon la profondeur
    for (int i = 0; i < profondeur; ++i)
        std::cout << "   ";

    // Affiche la valeur du nœud
    n->val.printElement();
    std::cout << std::endl;

    // Puis le sous-arbre gauche
    afficherStructure(n->gauche, profondeur + 1);
}

int ArbreBinaire::max (int a,int b){
    if (a<b){
        return b;
    }
    else{
        return a;
    }
}

int ArbreBinaire::majHauteur(Noeud * n){
    if (n==nullptr){
        return 0;
    }
    
    int hGauche = majHauteur(n->gauche);
    int hDroite = majHauteur(n->droite);

    n->hauteur = 1 + max(hGauche, hDroite);
    majDiff (n);
    return n->hauteur;
}

void ArbreBinaire::majDiff (Noeud * n){
    int hG,hD;
    if (n->gauche != nullptr){
        hG = n->gauche->hauteur;
    }else{
        hG = 0;
    }
    if (n->droite != nullptr){
        hD = n->droite->hauteur;
    }else{
        hD = 0;
    }
    n->diff = hG - hD;
}




void ArbreBinaire::rotationDroite (Noeud *& pN){
        Noeud * pG = pN->gauche;
        pN->gauche = pG->droite;
        pG->droite = pN;
        pN = pG;

        majHauteur(pN);
}


void ArbreBinaire::rotationGauche(Noeud*& pN) {
    Noeud* pD = pN->droite;
    if (pD == nullptr) return; // sécurité : pas de sous-arbre droit

    pN->droite = pD->gauche;
    pD->gauche = pN;
    pN = pD;

    majHauteur(pN);
}


void ArbreBinaire::rotationDoubleDroite (Noeud *& pN){
    //rotation gauche sur fg
    rotationGauche(pN->gauche);
    //rotation droite sur tête
    rotationDroite(pN);
}


void ArbreBinaire::rotationDoubleGauche (Noeud *& pN){
    //rotation droite sur fd
    rotationDroite(pN->droite);
    //rotation gauche sur tête
    rotationGauche(pN);
}

//Insertion avec matiens de l'AVL
void ArbreBinaire::inserer(Noeud *& n, Element v){
    //Insertion basique dans ABR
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
    
    //Calcul sur la remontée
    majHauteur(n);
    majDiff (n);
    //Maintenance d'un AVL
    if ((n->diff == 2) and (n->gauche->diff >= 0 )){
        rotationDroite (n);
    }
    if ((n->diff == 2) and (n->gauche->diff < 0 )){
        rotationDoubleDroite (n);
    }
    if ((n->diff == -2) and (n->droite->diff <= 0 )){
        rotationGauche (n);
    }
    if ((n->diff == -2) and (n->droite->diff > 0 )){
        rotationDoubleGauche (n);
    }
    //Si aucun if vérifier situation d'équilibre -> pas de modif 
}












