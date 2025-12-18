//zufallsGenerator.cpp
#include <random>

#include "zufallsGenerator.h"

int zufallsGenerator(int min, int max) {

	std::random_device rd;
	// 1. Entropiequelle: Versucht, auf eine nicht-deterministische
	//Hardware- oder OS-Quelle zuzugreifen.
	std::uniform_int_distribution<int> distrib(min, max);
	// 2. Verteilung: Definiert den gew�nschten Bereich [min_val, max_val].
	//    Verwendet wird eine uniforme Ganzzahl-Verteilung.
	return distrib(rd);
	// 3. Generierung: ruft die Verteilung mit der Entropiequelle auf.
	//    Der Aufruf von rd() liefert die nicht-deterministische Zahl.

}
