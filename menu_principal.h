#ifndef MENU_PRINCIPAL_H
#define MENU_PRINCIPAL_H

/**
 * @file menu_principal.h
 * @brief header des différents fonction du menu principal
 * @author Ransac Arthur
 * @date 2026-12-14
 */


#include "type.h"



void pause(double duree);

void menuPrincipal(parametres & params, std::vector<score> & listeScores );

void gestionMenuPrincipal(const std::string choix,parametres & params, std::vector<score> & listeScores);

void sousMenuInfoDeplacement(const parametres & params);

void menuTop10(const std::vector<score> & listeScores);

void menuSelectionModeDeJeu(const parametres & params, std::vector<score> & listeScores);

void sousMenuRevenirAuMenuPrincipal();

void GestionCuseur(unsigned & posCurseur,const char c, const parametres & params, const size_t positionMax);

bool GestionMenuChoixMode(const std::string choix,const parametres & params, std::vector<score> & listeScores);

unsigned recupererUnUnsignedImpaireDeUtilisateur(const std::string & kTextDemande, const unsigned & seuil = 300);

void menuChoixModificationTailleGrillePourModeAleatoire(parametres & params);

void menuRegle();

void menuSelectionModeDeJeuDuo(const parametres & params, std::vector<score> & listeScores);

bool GestionMenuChoixModeDuo(const std::string choix,const parametres & params, std::vector<score> & listeScores);

#endif // MENU_PRINCIPAL_H
