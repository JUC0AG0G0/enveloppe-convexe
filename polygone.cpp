#include "polygone.h"
#include "point.h"

using namespace std;

// Implémentation des méthodes de la classe Polygone

// destructeur
Polygone::~Polygone()
{
}

// Ajoute un nouveau sommet au polygone. Les coordonnées du sommet à ajouter sont celles du point p.
// sommetPrecedent est soit un pointeur sur l’un des sommets déjà présents dans le polygone, 
// soit un pointeur nul si le polygone est vide.
// Dans le premier cas, le nouveau sommet devient le successeur du sommet d’adresse sommetPrecedent.
// Dans le deuxième cas, le nouveau sommet devient l’unique sommet du polygone.
// Dans tous les cas, la méthode renvoie l’adresse du nouveau sommet.
Sommet* Polygone::ajouteSommet(const Point &p, Sommet* sommetPrecedent)
{
	return nullptr;
}


// Supprime le sommet d’adresse s du polygone.
// On suppose que s est effectivement présent dans le polygone.
void Polygone::supprimeSommet(Sommet* s)
{
}





