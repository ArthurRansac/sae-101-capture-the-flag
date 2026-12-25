#ifndef OBJET_H
#define OBJET_H

#include "type.h"

std::vector<position> ajouterDesBonusDansLeLabyrinthe(matrice2D & mat, const parametres & params);

void ajouterDesPorteEtCleDansLeLabyrinthe(matrice2D & mat,const parametres & params,const position & posJoueur);

Teleporteurs ajouterDesTeleporteursDansLeLabyrinthe(matrice2D & mat,const parametres & params);

bool regarderSiOnDoitRecupUneCle(joueur & joueurUtil, const char & prochainSymbole, const parametres & params);

bool regarderSiOnDoitSeTeleporter(joueur & joueurUtil, const char & prochainSymbole, const parametres & params, Teleporteurs & matTp);

bool regarderSiOnDoitRecupUnBonus(joueur & joueurUtil, const char & prochainSymbole, const parametres & params);

bool regarderSiOnDoitOuvrirUnePorte(joueur & joueurUtil, const char & prochainSymbole, const parametres & params);

#endif // OBJET_H
