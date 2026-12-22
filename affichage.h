#ifndef AFFICHAGE_H
#define AFFICHAGE_H

/**
 * @file affichage.h
 * @brief header de l'affichage
 * @author Ransac Arthur
 * @date 2026-12-10
 */

#include "type.h"

char getch();

void clearScreen ();

void couleurPolice (const unsigned & coul) ;

void couleurFond (const unsigned & coul);

void afficheMatrice2D (const matrice2D & mat, const parametres & params,const unsigned rayonBrouillardDeGuerre, const position & posJoueur, const position & posJoueur2 = {0,0});

void afficherDansUneBox(const std::string Ktext, const unsigned KbordureW,const unsigned KbordureH, const unsigned KcoulPolice, const unsigned KcoulFond);

void afficherPlusieursBoxCoteACote(const std::vector<std::string> VecKtext,  std::vector<unsigned> VecKbordureW, std::vector<unsigned> VecKbordureH,
                                    const std::vector<unsigned> VecKcoulPolice, const std::vector<unsigned> VecKcoulFond,const std::string decalageAdroite = "");

void afficherLigneSymbole(const unsigned nbrCar,char car,std::string decalageAdroite, std::string prefix,std::string suffix);

void afficherUiEtLabyrinthe(const matrice2D & mat,const position & joueur,const ushort & nbCoups, const std::string niveau,
                            const parametres & params, const unsigned rayonBrouillardDeGuerre, const bool & estJour,
                            const unsigned & nbrCle, const position & posJoueur2 = {0,0},const ushort & nbCoups2 = 0, const unsigned & nbrCle2 = 0);

#endif // AFFICHAGE_H
