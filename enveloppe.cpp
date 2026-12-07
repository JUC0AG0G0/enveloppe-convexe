#include "enveloppe.h"
#include "point.h"
#include "polygone.h"

#include <vector>
#include <algorithm>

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
	if (T.empty())
		return;

	// 1. tri par abscisses croissantes (en cas d'égalité, par ordonnées croissantes)
	sort(T.begin(), T.end(), [](const Point &p, const Point &q)
	{
		return p.x() < q.x() || (p.x() == q.x() && p.y() < q.y());
	});

	// cas dégénérés (hors cours) : 1 ou 2 points, le "polygone" est le point ou le segment
	if (T.size() < 3)
	{
		Sommet *s = nullptr;
		for (const Point &p : T)
			s = P.ajouteSommet(p, s);
		return;
	}

	// 2. enveloppe des trois premiers points ; max = sommet d'abscisse maximale
	Sommet *max = enveloppe(T[0], T[1], T[2], P);

	// 3. ajout des autres points un par un
	for (size_t i = 3; i < T.size(); ++i)
	{
		const Point &p = T[i];

		// fin de la chaîne des côtés à supprimer, en tournant dans le sens trigonométrique
		// (tant que p est à droite du côté [suc, suivant])
		Sommet *suc = max;
		while (p.aGauche(suc->coordonnees(), suc->suivant()->coordonnees()) < 0)
			suc = suc->suivant();

		// début de la chaîne, en tournant dans l'autre sens
		// (tant que p est à droite du côté [précédent, pre])
		Sommet *pre = max;
		while (p.aGauche(pre->precedent()->coordonnees(), pre->coordonnees()) < 0)
			pre = pre->precedent();

		// suppression des sommets strictement entre pre et suc
		Sommet *s = pre->suivant();
		while (s != suc)
		{
			Sommet *suivant = s->suivant();	// à lire AVANT de supprimer s
			P.supprimeSommet(s);
			s = suivant;
		}

		// insertion de p entre pre et suc : p est le nouveau sommet d'abscisse maximale
		max = P.ajouteSommet(p, pre);
	}
}
