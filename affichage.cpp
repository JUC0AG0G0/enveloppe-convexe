#include "affichage.h"
#include "point.h"
#include "polygone.h"

#include <graphics.h>   // SDL_bgi

// trace un segment entre deux points a et b
void segment(const Point & a, const Point & b)
{
	int h = getmaxy();
	line(a.x(), h - a.y(), b.x(), h - b.y());
}


// trace le polygone P dans une fenêtre graphique
void trace(const Polygone &P)
{
	Sommet *premier = P.premier();
	if (premier == nullptr)
		return;

	Sommet *s = premier;
	do
	{
		segment(s->coordonnees(), s->suivant()->coordonnees());
		s = s->suivant();
	}
	while (s != premier);
}

