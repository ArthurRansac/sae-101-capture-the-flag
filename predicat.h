#ifndef PREDICAT_H
#define PREDICAT_H

/**
 * @file predicat.h
 * @brief header des différents fonction prédicat qui peuvent être utile dans plusieurs fichiés
 * @author Ransac Arthur
 * @date 2026-12-14
 */

#include <string>
#include "type.h"


bool estCorrompu(const std::string strCheck,std::string & ligneCourante);

bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);

bool isStringDigit(const std::string & ligne);

bool operator==(const position & p1, const position & p2);

bool operator<(const position & p1, const position & p2);

bool compare2unsigned(const unsigned u1, const unsigned u2);

bool comparePourTrieNbCoup(score s1, score s2);


#endif // PREDICAT_H
