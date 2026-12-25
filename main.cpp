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
 * @brief lance le menu principal et charge depuis les fichier config le reste est donc géré par le menu principal dont le ppal
 * @return 0 si pas d'erreur
 */
int main () {

    // seed pour l'aléatoire
    srand(time(NULL));
    // charger les parametres depuis yaml
    parametres params;

    initParams(params, "build_yaml_files/config.yaml");

    // charger les scores
    vector<score> listeScores;
    listeScores = chargerScores("build_yaml_files/scores.yaml");

   // le ppal est dedans
    menuPrincipal(params,listeScores);

    return 0;
}



