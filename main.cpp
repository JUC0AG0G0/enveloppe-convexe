#include "point.h"
#include "affichage.h"
#include <graphics.h>

int main(int, char **)
{
	initwindow(800, 600);
	cleardevice();
	segment(Point{100, 100}, Point{700, 500});
	segment(Point{100, 500}, Point{700, 100});
	getch();
	closegraph();
	return 0;
}
