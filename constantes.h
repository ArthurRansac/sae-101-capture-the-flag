#ifndef CONSTANTES_H
#define CONSTANTES_H

/**
 * @file constantes.h
 * @brief header des différentes constantes du projet
 * @author Ransac Arthur
 * @date 2026-12-10
 */


#include <string>
#include <map>
#include <vector>

const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);
const unsigned kBlanc   (97);
const unsigned kCouleurSelection = kJaune;

const char kMur    = '#';
const char kEmpty  = ' ';
const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kCle = 'K';
const char kPorte = 'P';
const char kTeleporteur = 'T';
const char kBonus = 'B';

const char kToucheHautDefaut = 'z';
const char kToucheBasDefaut = 's';
const char kToucheGaucheDefaut = 'q';
const char kToucheDroiteDefaut = 'd';
const char kToucheSelectDefaut = 'e';


const char kToucheGaucheDefaut2 = 'k';
const char kToucheDroiteDefaut2 = 'm';
const char kToucheHautDefaut2 = 'o';
const char kToucheBasDefaut2 = 'l';

const unsigned kNbrLigneDefaut = 11;
const unsigned kNbrColonneDefaut = 11;
const unsigned kNbrPorteMax = 12;
const unsigned kRayonBrouillardDeGuerreJourDefaut = 9;
const unsigned kRayonBrouillardDeGuerreNuitDefaut = 6;

const unsigned kTailleMaxDuPseudo = 13; // ps liée avec l'affichage des pseudo dans le classement aussi ça fait la taille max de l'affichage des scores donc aussi du niveau du nbCoup et tt

const std::vector<std::string> TextsBoutonMenuPrincipale {"selection mode de jeu", "choix taille grille", "consulter top10", "consulter regles"};
const std::vector<std::string> TextsBoutonModeJeu {"aleatoire","charge depuis fichier", "campagne","2 joueur", "revenir au menu pricipal"};
const std::vector<std::string> TextsBoutonModeJeuDuo {"course", "capture & retourner", "revenir au mode de jeu"};

const std::vector<std::string> TextsNomFichiersCampagne {"build_yaml_files/campagne/niveau1.yaml",
                                                        "build_yaml_files/campagne/niveau2.yaml",
                                                        "build_yaml_files/campagne/niveau3.yaml",
                                                        "build_yaml_files/campagne/niveau4.yaml",
                                                        "build_yaml_files/campagne/niveau5.yaml"};

const std::string prefixNameFichierPresonnalisable = "build_yaml_files/niveau_personnalisable/";

const std::string kNomFichierRegle = "build_yaml_files/regle";

const std::map<std::string, char> kConfigDefaut =
{
    {"toucheHaut",     kToucheHautDefaut},
    {"toucheBas",      kToucheBasDefaut},
    {"toucheGauche",   kToucheGaucheDefaut},
    {"toucheDroite",   kToucheDroiteDefaut},
    {"symboleJoueur",  kSymboleJoueur1},
    {"symboleDrapeau", kSymboleArrivee},
    {"toucheSelect",   kToucheSelectDefaut},
    {"symboleCle",     kCle},
    {"symbolePorte",  kPorte}
};



#endif // CONSTANTES_H
