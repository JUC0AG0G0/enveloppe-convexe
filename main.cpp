#include "point.h"
#include "polygone.h"
#include "enveloppe.h"
#include "affichage.h"

#include <graphics.h>
#include <vector>
#include <random>
#include <cstdlib>

using namespace std;

// Test de l'exercice 5 : enveloppe convexe d'un ensemble de points.
//   ./enveloppe        -> jeu de points fixe
//   ./enveloppe 30     -> 30 points aléatoires
int main(int argc, char **argv)
{
	vector<Point> T;

	if (argc > 1)
	{
		int n = atoi(argv[1]);
		mt19937 gen{random_device{}()};
		uniform_int_distribution<int> dx(50, 750), dy(50, 550);
		for (int i = 0; i < n; ++i)
			T.push_back(Point{dx(gen), dy(gen)});
	}
	else
	{
		T = { {100,300}, {200,150}, {250,450}, {300,250}, {350,100}, {400,350},
		      {450,500}, {500,200}, {600,400}, {650,150}, {700,300}, {550,320} };
	}

	initwindow(800, 600);
	cleardevice();		// efface le fond (évite les artefacts affichés sous macOS)

	// on dessine les points (en retournant l'axe y comme dans segment())
	for (const Point &p : T)
		circle(p.x(), getmaxy() - p.y(), 3);

	Polygone P;
	enveloppe(T, P);	// attention : T est trié par la fonction
	trace(P);

	getch();
	closegraph();
	return 0;
}
