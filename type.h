#ifndef TYPE_H
#define TYPE_H

/**
 * @file type.h
 * @brief header des différentes type custom du projet
 * @author Ransac Arthur
 * @date 2026-12-10
 */

#include <vector>
#include "constantes.h"

struct position
{
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille

// pour pouvoir délimiter les joueurs en duo et leurs drapeau respectif et autre information
struct joueur
{
    position pos;
    ushort nbCoup = 0;
    unsigned nbCle = 0;
    // pour le mode 2 joueur notamment capture & return
    unsigned numJoueur = 1;
    position basePos;
    bool aDrapeauAdverse = false;
};

struct drapeau
{
    position pos;
    unsigned numDrapeau = 1; // utile pour le mode Capture & Return
};

typedef std::vector <char> ligne; // un type représentant une ligne de la grille
typedef std::vector <ligne> matrice2D; // un type représentant la grille
typedef std::map<position,position> Teleporteurs;

// courskToucheSelectDefaut
struct parametres {
    char toucheHaut   = kToucheHautDefaut;   // ex: 'z'
    char toucheBas    = kToucheBasDefaut;    // ex: 's'
    char toucheGauche = kToucheGaucheDefaut; // ex: 'a'
    char toucheDroite = kToucheDroiteDefaut; // ex: 'e'
    char toucheSelect = kToucheSelectDefaut;

    char symboleCle     = kCle;
    char symbolePorte   = kPorte;
    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kEmpty;
    char symboleTeleporteur = kTeleporteur;
    char symboleBonus   = kBonus;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
    unsigned couleurPorte   = kNoir;
    unsigned couleurCle     = kVert;

    unsigned nbrL = kNbrLigneDefaut;
    unsigned nbrC = kNbrColonneDefaut;

    char toucheHaut2   = kToucheHautDefaut2;   // ex: 'o'
    char toucheBas2    = kToucheBasDefaut2;    // ex: 'l'
    char toucheGauche2 = kToucheGaucheDefaut2; // ex: 'k'
    char toucheDroite2 = kToucheDroiteDefaut2; // ex: 'm'

};

struct score
{
    std::string pseudo;
    unsigned nbCoups;
    std::string niveau; // ex: "niveau1.yaml" ou "modeDup11x11"
};



#endif // TYPE_H
