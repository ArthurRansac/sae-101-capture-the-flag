#ifndef SCORES_H
#define SCORES_H


/**
 * @file scores.h
 * @brief header pour les différentes fonctions qui gère le score persistant avec fichier yaml
 * @author Ransac Arthur
 * @date 2026-12-13
 */

#include "type.h"
#include <vector>
#include <string>


void ajouterScore (std::vector<score> & listeScores, const score & nouveauScore);

bool sauvegarderScores (const std::string & nomFichier, const std::vector<score> & listeScores);

void triListeScore(std::vector<score> & listeScores);

void afficherTop10 (const std::vector<score> & listeScores);

std::string recupStringDepuisScore(const std::string & choixParam, const unsigned index, const std::vector<score> & listeScores);

void afficherLigneDepuisScore(const std::string & choixParam, const std::vector<score> & listeScores);

#endif // SCORES_H
