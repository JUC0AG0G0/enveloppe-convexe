#include "enveloppe.h"
#include "point.h"
#include "polygone.h"

#include <vector>

using namespace std;


// Construit dans le polygone P l’enveloppe convexe des trois points a,b,c. On suppose P initialement vide.
// La fonction renvoie l’adresse du sommet de coordonnées c.
Sommet* enveloppe(const Point &a, const Point &b, const Point &c, Polygone &P)
{
	// Les sommets doivent être rangés dans le sens trigonométrique.
	Sommet *sa = P.ajouteSommet(a);

	if (c.aGauche(a, b) > 0)
	{
		// c est à gauche de (ab) : a, b, c est déjà dans le sens trigonométrique
		Sommet *sb = P.ajouteSommet(b, sa);
		return P.ajouteSommet(c, sb);
	}
	else
	{
		// c est à droite de (ab) : il faut inverser, l'ordre est a, c, b
		Sommet *sc = P.ajouteSommet(c, sa);
		P.ajouteSommet(b, sc);
		return sc;
	}
}


// Construit dans le polygone P l’enveloppe convexe de l'ensemble de points donné dans T.
// On suppose P initialement vide.
void enveloppe(vector<Point>&T, Polygone &P)
{
}
