#include "point.h"
#include "polygone.h"
#include "enveloppe.h"
#include "affichage.h"

#include <graphics.h>
#include <iostream>

using namespace std;

// Test de l'exercice 4 : enveloppe convexe de trois points.
// On teste les deux orientations possibles (c à gauche puis c à droite de (ab)).
int main(int, char **)
{
	initwindow(800, 600);
	cleardevice();		// efface le fond (évite les artefacts affichés sous macOS)

	Point a{200, 100}, b{600, 150}, c{400, 500};

	for (int essai = 0; essai < 2; ++essai)
	{
		Polygone P;
		Sommet *sc;
		if (essai == 0)
			sc = enveloppe(a, b, c, P);	// c est à gauche de (ab)
		else
			sc = enveloppe(a, c, b, P);	// le 3e point (b) est à droite de (ac)

		cout << "Essai " << essai << " : sommet renvoye = ("
		     << sc->coordonnees().x() << "," << sc->coordonnees().y() << ")\n";

		// on affiche les sommets dans l'ordre : ils doivent être dans le sens trigonométrique
		Sommet *s = P.premier();
		do
		{
			cout << "  (" << s->coordonnees().x() << "," << s->coordonnees().y() << ")\n";
			s = s->suivant();
		}
		while (s != P.premier());

		cleardevice();
		trace(P);
		getch();
	}

	closegraph();
	return 0;
}
