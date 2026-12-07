#include "affichage.h"
#include "point.h"
#include "polygone.h"

#include <graphics.h>   // SDL_bgi (équivalent de winbgi)

// trace un segment entre deux points a et b
void segment(const Point & a, const Point & b)
{
	// Dans graphics.h l'axe y pointe vers le BAS (origine en haut à gauche).
	// On retourne l'axe pour retrouver un repère mathématique (y vers le haut) :
	// ainsi "à gauche" et "sens trigonométrique" ont le même sens à l'écran que dans le cours.
	int h = getmaxy();
	line(a.x(), h - a.y(), b.x(), h - b.y());
}


// trace le polygone P dans une fenêtre graphique
void trace(const Polygone &P)
{
	Sommet *premier = P.premier();
	if (premier == nullptr)		// polygone vide : rien à tracer
		return;

	// la liste est circulaire : on la parcourt jusqu'à revenir au premier sommet
	Sommet *s = premier;
	do
	{
		segment(s->coordonnees(), s->suivant()->coordonnees());
		s = s->suivant();
	}
	while (s != premier);
}
