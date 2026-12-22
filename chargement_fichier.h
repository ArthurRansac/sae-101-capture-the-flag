#ifndef CHARGEMENT_FICHIER_H
#define CHARGEMENT_FICHIER_H

#include "type.h"

std::map<std::string, char> chargerConfigYAML (const std::string & nomFichier,
                                    const std::map<std::string, char> & configDefaut);
void initParams (parametres & params, const std::string & nomFichierConfig);

bool recupUnePosition(position & pos,std::ifstream & ifs, std::string & ligneCourante);

bool recupUnsignedNbrDepuisLigne(unsigned & n,std::ifstream & ifs, const std::string prefix);

bool rempliMat(const unsigned nbrL, const unsigned nbrC,std::ifstream & ifs, matrice2D & mat, const parametres & params);

bool initJeuFichier (const std::string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    const parametres & params,
                    Teleporteurs & mapTp);

std::vector<score> chargerScores (const std::string & nomFichier);

void lireEtAfficherUnFichier(const std::string & nomFichier);

bool recupInfoTailleGrille(unsigned & nbrL, unsigned & nbrC, std::ifstream & ifs);

bool recupPositionJoueurDrapeau(position & posJoueur, position & posDrapeau, std::ifstream & ifs);

bool recupPositionDesCouplesClePorte(std::vector<position> & vecCle, std::vector<position> & vecPorte, std::ifstream & ifs);

bool recupLesCoupleTeleporteur(Teleporteurs & mapTp, std::ifstream & ifs);

bool recupLaGrille(matrice2D & mat, std::ifstream & ifs, const unsigned & nbrC, const unsigned & nbrL, const parametres & params);

bool recupLesPositionBonus(std::vector<position> & vecBonus, std::ifstream & ifs);


#endif // CHARGEMENT_FICHIER_H
