#include "point.h"
#include "polygone.h"
#include "affichage.h"
#include <graphics.h>

int main(int, char **)
{
	initwindow(800, 600);
	cleardevice();

	Polygone P;
	Sommet *s = P.ajouteSommet(Point{400, 500});
	s = P.ajouteSommet(Point{250, 400}, s);
	s = P.ajouteSommet(Point{250, 200}, s);
	s = P.ajouteSommet(Point{550, 150}, s);
	s = P.ajouteSommet(Point{650, 350}, s);

	trace(P);
	getch();

	P.supprimeSommet(s);		// supprime (650,350)
	cleardevice();
	trace(P);
	getch();

	closegraph();
	return 0;
}