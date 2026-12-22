#ifndef CHEMIN_H
#define CHEMIN_H


/**
 * @file chemin.h
 * @brief header des différents fonction de recherche de chemin pour le placement de porte ou ennemi
 * @author Ransac Arthur
 * @date 2026-12-16
 */

#include "type.h"


bool chercheSiIlExisteUnCheminEntrePointAetB(const parametres & params,matrice2D & matModif, const position & posDepart, const position & posFinal);


#endif // CHEMIN_H
