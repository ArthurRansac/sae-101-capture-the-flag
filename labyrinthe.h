#ifndef LABYRINTHE_H
#define LABYRINTHE_H

/**
 * @file labyrinthe.h
 * @brief header des différentes fonction pour générer le labyrinthe
 * @author Alain Casali
 * @date 2026-12-10
 */

#include "type.h"



void genererLabyrinthe(matrice2D & labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & posDrapeau, const parametres & params);

bool placerUnElementDansMat(matrice2D & mat, const position & posElem, const char symbol);

void initMatVide (matrice2D & mat, unsigned nbLigne, unsigned nbColumn );

void initMat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau, const parametres & params);

bool a2VoisinOuPlus(const matrice2D & mat,const position & pos, const parametres & params); // pas dans prédicat car c'est plutôt spécifique au labyrinthe la voir au chemin

void ajouterDesPorteEtCleDansLeLabyrinthe(matrice2D & mat,const parametres & params,const position & posJoueur);

Teleporteurs ajouterDesTeleporteursDansLeLabyrinthe(matrice2D & mat,const parametres & params);

unsigned compterLeNbrDeVideDansLabyrinthe(const matrice2D & mat, const parametres & params);

position choisirUnePositionAleatoireDansLeLabyrinthe(const matrice2D & mat);

std::vector<position> ajouterDesBonusDansLeLabyrinthe(matrice2D & mat, const parametres & params);

double calculerDistanceEntre2Position(const position & p1, const position & p2);

void mettreVideLigneLabyrinthe(matrice2D & mat , const unsigned & lin, const parametres & params);


#endif // LABYRINTHE_H
