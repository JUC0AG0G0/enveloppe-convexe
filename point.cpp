#include "point.h"

// renvoie 1, -1 ou 0 selon que le point auquel la méthode est appliquée est
// à gauche de, à droite de, ou sur la droite (ab) orientée de a vers b.
int Point::aGauche(const Point &a, const Point &b) const
{
	// déterminant (xb - xa)(yc - ya) - (xc - xa)(yb - ya) avec c = *this
	// long long : évite un dépassement d'entier avec des coordonnées un peu grandes
	long long det = (long long)(b.x() - a.x()) * (d_y - a.y())
	              - (long long)(d_x - a.x()) * (b.y() - a.y());

	if (det > 0) return 1;
	if (det < 0) return -1;
	return 0;
}
