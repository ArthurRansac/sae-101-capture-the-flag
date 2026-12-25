#ifndef JEU_H
#define JEU_H

/**
 * @file jeu.h
 * @brief header des fonctions qui gère le jeu
 * @author Ransac Arthur
 * @date 2026-12-10
 */

#include "type.h"
#include <iostream>




void bougeJeton (matrice2D & mat, char deplacement, joueur & joueur1,const parametres & params, unsigned & compteurCoup,
                Teleporteurs & mapTp, joueur & joueur2, const drapeau & drapeau1,const drapeau & drapeau2);

position actualiseJoueur(matrice2D & mat, position & pos, int x, int y, const parametres & params);

void gestionCollisionEtInteractionObjet(matrice2D & mat, joueur & joueur1, int x, int y, const parametres & params, const unsigned & seuilFin,
                                        const int & seuilDeb, unsigned & compteurCoup, Teleporteurs & mapTp,const unsigned & posElemAVerif,
                                        joueur & joueurAutre, const drapeau & drapeauCible);

void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour);

void lancerModeCampagne(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, std::string niveau, const parametres & params, std::vector<score> & ListeScores,
                        Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2);

void lancementJeuGenerique(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, const std::string niveau, const parametres & params, std::vector<score> & ListeScores,
                          Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2);

void lancerModeEnFonctionDeChoix(const parametres & params, std::vector<score> & ListeScores,const std::string & choix = "");

void GestionLancementModeAleatoireDuoEtSolo(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, std::string niveau, const parametres & params, std::vector<score> & ListeScores,
                                            Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2, const std::string & choix);

void lancerModeDepuisFichier(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, std::string niveau, const parametres & params, std::vector<score> & ListeScores,
                             Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2);

void gestionScoreFinPartie(std::vector<score> & ListeScores,const ushort & nbCoups,const std::string & niveau, const parametres & params);

#endif // JEU_H
