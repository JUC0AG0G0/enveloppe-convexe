#include "point.h"

#include <iostream>

using namespace std;

// Test de l'exercice 3 (sans graphique) : compile avec point.cpp seulement
int main()
{
	int erreurs = 0;
	auto verifie = [&](const char *nom, int obtenu, int attendu)
	{
		bool ok = (obtenu == attendu);
		cout << (ok ? "OK    " : "ERREUR ") << nom << " : " << obtenu << " (attendu " << attendu << ")\n";
		if (!ok) ++erreurs;
	};

	Point a{0, 0}, b{10, 0};	// droite horizontale orientée vers la droite
	verifie("(5,5)  vs (ab) horizontale", Point{5, 5}.aGauche(a, b), 1);
	verifie("(5,-5) vs (ab) horizontale", Point{5, -5}.aGauche(a, b), -1);
	verifie("(5,0)  vs (ab) horizontale", Point{5, 0}.aGauche(a, b), 0);
	verifie("(50,0) vs (ab) horizontale", Point{50, 0}.aGauche(a, b), 0);

	Point c{0, 10};			// droite verticale orientée vers le haut
	verifie("(-5,5) vs (ac) verticale", Point{-5, 5}.aGauche(a, c), 1);
	verifie("(5,5)  vs (ac) verticale", Point{5, 5}.aGauche(a, c), -1);

	// inverser l'orientation de la droite inverse le résultat
	verifie("(5,5)  vs (ba)", Point{5, 5}.aGauche(b, a), -1);

	// grandes coordonnées : pas de dépassement d'entier
	verifie("grandes coordonnees", Point{2000000000, 2000000000}.aGauche(Point{0, 0}, Point{2000000000, 0}), 1);

	cout << (erreurs == 0 ? "Tous les tests passent.\n" : "Il y a des erreurs.\n");
	return erreurs;
}
