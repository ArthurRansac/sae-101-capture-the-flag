#include "objet.h"
#include "constantes.h"
#include <iostream>
#include "type.h"
#include "labyrinthe.h"
#include <cmath>
#include "chemin.h"
#include "predicat.h"


using namespace std;

/**
 * @brief permet d'ajouter un nombre de couple cle porte avec chaque cle qui peut ourvir une fois n'importe qu'elle porte on gère la vérification du bon fonctionement du labyrinthe,
 *  en vérifiant à chaque fois que aucune porte ne bloque le chemin sans avoir une clé pour l'ouvrir avant
 * @param mat la grille du jeu / labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @param posJoueur la position du joueur sur la grille
 * @bug factoriser tt ça
 */
void ajouterDesPorteEtCleDansLeLabyrinthe(matrice2D & mat,const parametres & params,const position & posJoueur)
{
    // vérifier qu'il y a du vide dans le labyrinthe
    unsigned compteurVide = compterLeNbrDeVideDansLabyrinthe(mat,params);

    if (compteurVide == 0)
        return; // on a pas la place pour mettre des portes potentiels
    // choisir le nombre de porte max en fonction de la taille de la matrice
    unsigned nbrPorte = (int(sqrt(compteurVide)/5+1)); // permet d'avoir un chiffre en fonction de la taille de la matrice
    if (nbrPorte > kNbrPorteMax) nbrPorte = kNbrPorteMax;// recadré pour avoir max 4 porte à générer car sinon c abuseee

    //afficheMatrice2D(mat,params,1000,posJoueur);
    cout << "peut prendre qlq temps à générer les " << nbrPorte << " porte" << compteurVide << endl;
    if (nbrPorte == 0)
        return;
    unsigned nbrPorteDejaAjoute (0);
    // ajouter les portes


    matrice2D matFinal = mat;

    for (; nbrPorteDejaAjoute < nbrPorte;) // nbrPorte
    {
        matrice2D matModif = mat;
        position posCle = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        position posPor = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        if ( matFinal[posCle.ordonnee][posCle.abscisse] == params.symboleVide && matFinal[posPor.ordonnee][posPor.abscisse] == params.symboleVide
            && a2VoisinOuPlus(matFinal, posPor, params)
            ) // &&  chercheSiIlExisteUnCheminEntrePointAetB(params,matModif,posCle, posPor)
        {
            matFinal[posPor.ordonnee][posPor.abscisse] = params.symbolePorte;
            matModif[posPor.ordonnee][posPor.abscisse] = params.symbolePorte;
            if ( chercheSiIlExisteUnCheminEntrePointAetB(params,matModif,posJoueur, posCle))
            {
                matFinal[posCle.ordonnee][posCle.abscisse] = params.symboleCle;
                nbrPorteDejaAjoute += 1;
            }
            else
            {
                matFinal[posPor.ordonnee][posPor.abscisse] = params.symboleVide;
            }
        }
    }
    mat = matFinal;
}

/**
 * @brief permet d'ajouter un nombre de téléporteur liée en fonction de la taille de la matrice et du nbr de vide et d'une distance entre les 2 minimum elle meme en fonction de la tailel de la matrice
 *  en vérifiant à chaque fois que aucune porte ne bloque le chemin sans avoir une clé pour l'ouvrir avant
 * @param mat la grille du jeu / labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 */
Teleporteurs ajouterDesTeleporteursDansLeLabyrinthe(matrice2D & mat,const parametres & params)
{
    Teleporteurs mapTp;

    unsigned compteurVide = compterLeNbrDeVideDansLabyrinthe(mat,params);
    if (compteurVide == 0)
        return mapTp;

    unsigned nbrTp = (int(sqrt(compteurVide)/5+1)); // permet d'avoir un chiffre en fonction de la taille de la matrice
    unsigned distanceMinEntreTp = sqrt(mat.size()+mat[0].size())/4;


    unsigned nbrTpAjoute = 0;
    for (;nbrTpAjoute < nbrTp;)
    {
        position posTp1 = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        position posTp2 = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        if ( !(posTp1 == posTp2) && calculerDistanceEntre2Position(posTp1, posTp2) >= double(distanceMinEntreTp) && mat[posTp1.ordonnee][posTp1.abscisse] == params.symboleVide && mat[posTp2.ordonnee][posTp2.abscisse] == params.symboleVide ) // faudrait check que il y ait 0 tp autours en vrai de vrai aussi des portes  car flemme d'être bloqué entre 2 porte mdr
        {
            placerUnElementDansMat(mat,posTp1,params.symboleTeleporteur);
            placerUnElementDansMat(mat,posTp2,params.symboleTeleporteur);
            mapTp[posTp1] = posTp2;
            mapTp[posTp2] = posTp1;
            ++nbrTpAjoute;
        }
    }
    return mapTp;

}

/**
 * @brief permet d'ajouter un nombre de bonus liée en fonction de la taille de la matrice et du nbr de vide en vérifiant qu'il y a bien rien à cette endroit
 * @param mat la grille du jeu / labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 */
vector<position> ajouterDesBonusDansLeLabyrinthe(matrice2D & mat, const parametres & params)
{
    vector<position> vecPosBonus;

    unsigned compteurVide = compterLeNbrDeVideDansLabyrinthe(mat,params);
    if (compteurVide == 0)
        return vecPosBonus;

    unsigned nbrBonus = (int(sqrt(compteurVide)/5+1)); // permet d'avoir un chiffre en fonction de la taille de la matrice

    unsigned nbrBonusAjoute = 0;
    for (;nbrBonusAjoute < nbrBonus;)
    {
        position posBonus = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        if (mat[posBonus.ordonnee][posBonus.abscisse] == params.symboleVide)
        {
            placerUnElementDansMat(mat,posBonus,params.symboleBonus);
            ++nbrBonusAjoute;
        }
    }
    return vecPosBonus;
}

/**
 * @brief permet d'ajouter un nombre de bonus liée en fonction de la taille de la matrice et du nbr de vide en vérifiant qu'il y a bien rien à cette endroit
 * @param joueurUtil les infos utile du joueur depuis lequel on regarde la collision peut être le numéro 1 ou 2
 * @param prochainSymbole le caractère de la case sur laquelle le joueur va se deplacer
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @return vrai si la condition est réussi et faux sinon
 */
bool regarderSiOnDoitRecupUneCle(joueur & joueurUtil, const char & prochainSymbole, const parametres & params)
{
    // verif si on va sur une cle
    if (prochainSymbole == params.symboleCle)
    {
        // rajoute 1 cle au joueur qui la recup
        ++joueurUtil.nbCle;
        return true;
    }
    return false;
}

/**
 * @brief permet d'ajouter un nombre de bonus liée en fonction de la taille de la matrice et du nbr de vide en vérifiant qu'il y a bien rien à cette endroit
 * @param joueurUtil les infos utile du joueur depuis lequel on regarde la collision peut être le numéro 1 ou 2
 * @param prochainSymbole le caractère de la case sur laquelle le joueur va se deplacer
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @return vrai si la condition est réussi et faux sinon
 */
bool regarderSiOnDoitSeTeleporter(joueur & joueurUtil, const char & prochainSymbole, const parametres & params, Teleporteurs & mapTp)

{
    if (prochainSymbole == params.symboleTeleporteur)
    {
        joueurUtil.pos = mapTp[joueurUtil.pos];
        return true;
    }
    return false;
}

/**
 * @brief permet d'ajouter un nombre de bonus liée en fonction de la taille de la matrice et du nbr de vide en vérifiant qu'il y a bien rien à cette endroit
 * @param joueurUtil les infos utile du joueur depuis lequel on regarde la collision peut être le numéro 1 ou 2
 * @param prochainSymbole le caractère de la case sur laquelle le joueur va se deplacer
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @return vrai si la condition est réussi et faux sinon
 */
bool regarderSiOnDoitRecupUnBonus(joueur & joueurUtil, const char & prochainSymbole, const parametres & params)
{
    if (prochainSymbole == params.symboleBonus)
    {
        //anciennePos = actualiseJoueur(mat, joueurUtil, x, y, params );
        if (joueurUtil.nbCoup >= 5 ) joueurUtil.nbCoup -= 5;
        else
            joueurUtil.nbCoup = 0;
        return true;
    }
    return false;
}

/**
 * @brief permet d'ajouter un nombre de bonus liée en fonction de la taille de la matrice et du nbr de vide en vérifiant qu'il y a bien rien à cette endroit
 * @param joueurUtil les infos utile du joueur depuis lequel on regarde la collision peut être le numéro 1 ou 2
 * @param prochainSymbole le caractère de la case sur laquelle le joueur va se deplacer
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @return vrai si la condition est réussi et faux sinon
 */
bool regarderSiOnDoitOuvrirUnePorte(joueur & joueurUtil, const char & prochainSymbole, const parametres & params)
{
    if ( prochainSymbole == params.symbolePorte ) // permet d'ouvrir ou non la porte c'est en utilisant une clé, le seul cas ou on avancera pas avec le mur qui est
    // déjà pris en compe dans le if général
    {
        if (joueurUtil.nbCle > 0)
        {
            --joueurUtil.nbCle;
            return true;
        }
        else
            return false;
    }
    return true;
}

