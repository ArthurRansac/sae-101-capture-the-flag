
/**
 * @file chemin.h
 * @brief le différents fonction de recherche de chemin pour le placement de porte ou ennemi
 * @author Ransac Arthur
 * @date 2026-12-16
 */


#include "chemin.h"
#include <iostream>
#include "type.h"
#include "predicat.h"

using namespace std;

/**
 * @brief permet de vérifier si il existe au moins un chemin entre un point A et B en partant du point Depart sur la grille du labyrinthe et va recusivement
 *  aller dans chaque chemin possible tout en notant par ou elle est passé pour évtier de revenir sur son chemin et être beaucoup trop long
 *  pour de grand taille de labyrinthe @ représente les chemins déjà pris peut s'apparenter à un algortithme DFS déjà existant bien que ce soit 100% de mon oeuvre
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @param matModif une copie de la grille du jeu / labyrinthe pour pouvoir la modifier avec des @ sans avoir de problème après
 * @param posDepart la position de départ de la recherche / le point A
 * @param posFinal la position d'Arrivée de la recherche / le point B
 * @return vrai si on trouve un chemin entre les 2 point et faux sinon
 */
bool chercheSiIlExisteUnCheminEntrePointAetB(const parametres & params,matrice2D & matModif, const position & posDepart, const position & posFinal)
{
    //cout << " entré dans la recherche " << endl;
    // faire en récursif pour le fun ^^ pas nasa compatible donc à vérif si c ok

    // debug affichage
    /*
    char tmp1 = matModif[posDepart.ordonnee][posDepart.abscisse];
    char tmp2 = matModif[posFinal.ordonnee][posFinal.abscisse];
    matModif[posDepart.ordonnee][posDepart.abscisse] = '2';
    matModif[posFinal.ordonnee][posFinal.abscisse] = '8';

    afficheMatrice2D(matModif,params,1000,posDepart);
    matModif[posDepart.ordonnee][posDepart.abscisse] = tmp1;
    matModif[posFinal.ordonnee][posFinal.abscisse] = tmp2;
    */
    if (posDepart == posFinal)
    {
        return true;
    }


    // récupérer les 4 case adjacente à posDepart
    vector<position> listeCaseAdjacenteVide;

    // factoriser un peu ptetre ?
    if (posDepart.abscisse+1 < matModif[0].size() && matModif[posDepart.ordonnee][posDepart.abscisse+1] == params.symboleVide) // case à droite
    {
        listeCaseAdjacenteVide.push_back(position{posDepart.abscisse+1,posDepart.ordonnee});
        matModif[posDepart.ordonnee][posDepart.abscisse+1] = '@';
    }
    if (int(posDepart.abscisse)-1 > 0 && matModif[posDepart.ordonnee][posDepart.abscisse-1] == params.symboleVide) // case à gauche
    {
        listeCaseAdjacenteVide.push_back(position{posDepart.abscisse-1,posDepart.ordonnee});
        matModif[posDepart.ordonnee][posDepart.abscisse-1] = '@';
    }
    if (posDepart.ordonnee+1 < matModif.size() && matModif[posDepart.ordonnee+1][posDepart.abscisse] == params.symboleVide ) // case en bas
    {
        listeCaseAdjacenteVide.push_back(position{posDepart.abscisse,posDepart.ordonnee+1});
        matModif[posDepart.ordonnee+1][posDepart.abscisse] = '@';
    }

    if (int(posDepart.ordonnee)-1 > 0 && matModif[posDepart.ordonnee-1][posDepart.abscisse] == params.symboleVide) // case en haut
    {
        listeCaseAdjacenteVide.push_back(position{posDepart.abscisse,posDepart.ordonnee-1});
        matModif[posDepart.ordonnee-1][posDepart.abscisse] = '@';
    }

    if (listeCaseAdjacenteVide.size() == 0)
        return false;

    vector<bool> listeResultat (listeCaseAdjacenteVide.size());
    for (unsigned i (0); i < listeCaseAdjacenteVide.size(); ++i)
    {
        listeResultat[i] = chercheSiIlExisteUnCheminEntrePointAetB(params, matModif, listeCaseAdjacenteVide[i], posFinal);
    }

    bool resultat = false;
    for (const bool & res : listeResultat)
        if (res)
            resultat = true;
    return resultat;

}
