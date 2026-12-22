/**
 * @file main.cpp
 * @brief Point d'entrée principal de l'application.  aide du tp13/10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include <iostream>
#include <vector>
#include "type.h"
#include <string>
#include "menu_principal.h"
#include "chargement_fichier.h"

using namespace std;




/**
 * @brief La boucle principale du jeu qui lance le menu principal et charge depuis les fichier config le reste est donc géré par le menu principal
 * @return 0 si pas d'erreur
 */
int main () {

    // charger les parametres depuis yaml
    parametres params;

    initParams(params, "build_yaml_files/config.yaml");



    /*
    // debug chemin
    bool initJeuFichier (const string & nomFichier,
                        matrice2D & mat,
                        position & posJoueur,
                        position & posDrapeau,
                        const parametres & params);
    matrice2D mat;
    initMatVide(mat,9,7);
    position joueur;
    position drapeau;
    initJeuFichier("debugChemin.yaml", mat, joueur, drapeau, params);

    position chercher {7,2};
    char tmp = mat[chercher.ordonnee][chercher.abscisse];
    mat[chercher.ordonnee][chercher.abscisse] = 'W';
    afficheMatrice2D(mat,params,1000,joueur);
    mat[chercher.ordonnee][chercher.abscisse] = tmp;

    cout << chercheSiIlExisteUnCheminEntrePointAetB(params,mat,joueur, chercher) << endl;
    */


    // chager les scores
    vector<score> listeScores;
    listeScores = chargerScores("build_yaml_files/scores.yaml");
    // le ppal en gros
    for (;;)
    {
        string choixMenu = menuPrincipal(params);
        gestionMenuPrincipal(choixMenu, params,listeScores);
    }

    return 0;
}



