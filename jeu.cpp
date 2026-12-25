/**
 * @file jeu.cpp
 * @brief le fonctionnement du jeu (joueur et initialisation)  à l'aide du tp13/10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include "jeu.h"
#include "type.h"
#include "constantes.h"
#include <iostream>
#include "labyrinthe.h"
#include "affichage.h"
#include "predicat.h"
#include "scores.h"
#include "chargement_fichier.h"
#include "objet.h"
#include "menu_principal.h"

using namespace std;

/**
 * @brief permet de gérer les déplacement du joueur haut bas gauche droite
 * @param mat la grille de notre labyrtinthe
 * @param deplacement le caractère appuyer par l'utilisateur
 * @param joueur1 les infos relative au joueur numéro 1 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup marche pour les 2 joueurs c'est un nombre de tour
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1 (très pratique ^^)
 * @param joueur2 les infos relative au joueur numéro 2 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param drapeau1 les infos du drapeau numéro 1 comme sa position de son numéro
 * @param drapeau2 les infos du drapeau numéro 2 comme sa position de son numéro
 */
void bougeJeton (matrice2D & mat, char deplacement, joueur & joueur1,const parametres & params, unsigned & compteurCoup,
                Teleporteurs & mapTp, joueur & joueur2, const drapeau & drapeau1,const drapeau & drapeau2)
{

    // on a 4 cas haut bas gauche droite, et 2 potentiel joueur
    if (deplacement == tolower(params.toucheHaut))
        gestionCollisionEtInteractionObjet(mat, joueur1,0,-1,params,mat.size(),0,compteurCoup,mapTp,joueur1.pos.ordonnee, joueur2,drapeau2);
    else if (deplacement == tolower(params.toucheBas))
        gestionCollisionEtInteractionObjet(mat,joueur1,0,+1,params,mat.size()-1,-1,compteurCoup,mapTp,joueur1.pos.ordonnee,joueur2,drapeau2);
    else if (deplacement == tolower(params.toucheGauche))
        gestionCollisionEtInteractionObjet(mat,joueur1,-1,0,params,mat[0].size(),0,compteurCoup,mapTp,joueur1.pos.abscisse,joueur2,drapeau2);
    else if (deplacement == tolower(params.toucheDroite))
        gestionCollisionEtInteractionObjet(mat,joueur1,1,0,params,mat[0].size()-1,-1,compteurCoup,mapTp, joueur1.pos.abscisse, joueur2,drapeau2);
    // pour le 2eme joueur si jamais on est en solo il est positionné de base en 0 0 un case inacessible dans les autres mode de jeu donc ça devrait être ok (à voir pour les niveaux personnalisable )
    if (!(joueur2.pos.abscisse == 0 && joueur2.pos.ordonnee == 0))
    {
        // on a 4 cas
        if (deplacement == tolower(params.toucheHaut2))
            gestionCollisionEtInteractionObjet(mat,joueur2,0,-1,params,mat.size(),0,compteurCoup,mapTp, joueur2.pos.ordonnee, joueur1,drapeau1);
        else if (deplacement == tolower(params.toucheBas2))
            gestionCollisionEtInteractionObjet(mat,joueur2,0,+1,params,mat.size()-1,-1,compteurCoup,mapTp,joueur2.pos.ordonnee,joueur1,drapeau1);
        else if (deplacement == tolower(params.toucheGauche2))
            gestionCollisionEtInteractionObjet(mat,joueur2,-1,0,params,mat[0].size(),0,compteurCoup,mapTp,joueur2.pos.abscisse,joueur1,drapeau1);
        else if (deplacement == tolower(params.toucheDroite2))
            gestionCollisionEtInteractionObjet(mat,joueur2,1,0,params,mat[0].size()-1,-1,compteurCoup,mapTp,joueur2.pos.abscisse,joueur1,drapeau1);
    }
}

/**
 * @brief permet de modifier la matrice après le déplacement du joueur en rempalcant par le bon élément l'ancienne position
 *  et faire bouger le joueur selon un décalage en abscisse et oronnée
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueurUtil info du joueur que l'on actualise peut être numéro 1 ou 2, ici sa position est surtout utile
 * @param x le décalage du joueur en abscisse pour se prochaine position
 * @param y le décalage du joueur en ordonnée pour se prochaine position
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @return renvoie l'ancienne position pour debug si jamais on doit réafficher de trucs
 */
position actualiseJoueur(matrice2D & mat, joueur & joueurUtil, int x, int y, const parametres & params)
{
    position anciennePos = joueurUtil.pos;

    if (mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] == params.symboleJoueur)
        mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] = params.symboleVide;
    joueurUtil.pos.ordonnee += y;
    joueurUtil.pos.abscisse += x;
    if (mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] != params.symboleTeleporteur && mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] != params.symboleDrapeau)
        mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] = params.symboleJoueur;
    return anciennePos;
}

/**
 * @brief permet de modifier la matrice après le déplacement du joueur en rempalcant par le bon élément l'ancienne position
 *  et faire bouger le joueur selon un décalage en abscisse et oronnée
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueurUtil les infos utile du joueur depuis lequel on regarde la collision peut être le numéro 1 ou 2
 * @param x le décalage du joueur en abscisse pour se prochaine position
 * @param y le décalage du joueur en ordonnée pour se prochaine position
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param seuilFin pour pouvoir vérifier si le prochain déplacement ne va pas faire de débordement de tableau positif
 * @param seuilDeb  pour pouvoir vérifier si le prochain déplacement ne va pas faire de débordement de tableau negatif
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param posElemAVerif la position qui va être vérifier avec le seuilFin et seuilDeb car ça peut être ordonnee ou abscisse en fonction d'aller haut bad ou gauche droite
 * @param joueurAutre les info de l'autre joueur dont la position car on peut avoir des interactions avec notamment la superposition
 * @param drapeauCible les infos du drapeau que le joueurUtil veut capturer pour pouvoir gérer les interaction de récupération ou non si on est sur notre drapeau on le récupére pas,
 *      seulement pour le mode caprture & return car dans le reste des mode ça fini le jeu de marcher sur le seul drapeau donc pas besoin de se soucier de cela
 */
void gestionCollisionEtInteractionObjet(matrice2D & mat, joueur & joueurUtil, int x, int y, const parametres & params, const unsigned & seuilFin,
                                        const int & seuilDeb, unsigned & compteurCoup, Teleporteurs & mapTp,const unsigned & posElemAVerif,joueur & joueurAutre, const drapeau & drapeauCible)
{
    if (int(posElemAVerif) > seuilDeb && posElemAVerif < seuilFin && (mat[joueurUtil.pos.ordonnee+y][joueurUtil.pos.abscisse+x] != params.symboleMur) ) // évtite totalement les débordement potentiels lors de mouvement dans le labyrtinthe
    {
        position anciennePos;
        position prochainePos = {joueurUtil.pos.abscisse+x,joueurUtil.pos.ordonnee+y}; // la ou on va marcher
        char prochainSymbole = mat[prochainePos.ordonnee][prochainePos.abscisse]; // le sylmbole de la ou on va marcher


        if (!regarderSiOnDoitOuvrirUnePorte(joueurUtil, prochainSymbole, params)) return; // si faux on est bloqué devant une porte sans clé donc on va pas bouger, on return

        // on avance forcément si on arrive jusque ici on va juste avoir de potentiels comportement différent
        anciennePos = actualiseJoueur(mat, joueurUtil, x, y, params);
         // vu que l'on bouge on augmente le compteur de coup du jeu et nb coup du joueur qui bouge
        ++compteurCoup;
        ++joueurUtil.nbCoup;

        // permetde regarder si on est sur un objet et agir en fonction
        if (regarderSiOnDoitRecupUneCle(joueurUtil, prochainSymbole, params)) {}
        else if (regarderSiOnDoitSeTeleporter(joueurUtil, prochainSymbole, params, mapTp)) {}
        else if (regarderSiOnDoitRecupUnBonus(joueurUtil, prochainSymbole, params)) {}
        // va voir pour ramasser le drapeau si c'est le pas le notre pour le C&R dans tous les autres mode ça arrete le jeu donc bon pas grave
        // si il le récupère dans la course en duo vu que ça coupe
        else if (prochainePos == drapeauCible.pos)
        {
            //  normalement pas besoin de verif que ce soit le bon drapeau car c le cible qui est donné
            joueurUtil.aDrapeauAdverse = true;
            mat[joueurUtil.pos.ordonnee][joueurUtil.pos.abscisse] = params.symboleJoueur;
        }

        // si on vient de s'en aller de la position de l'autre joueur il faut donc le réécrire il y avait superposition des 2 cas spécial
        if (anciennePos == joueurAutre.pos && mat[anciennePos.ordonnee][anciennePos.abscisse] != params.symboleTeleporteur)
            mat[anciennePos.ordonnee][anciennePos.abscisse] = params.symboleJoueur;
    }
}

/**
 * @brief Permet de lancer le jeu avec le mode aléatoire qui à besoin d'une taille pour générer aléatoirement un labyrinthe
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeEnFonctionDeChoix(const parametres & params, vector<score> & ListeScores,const string & choix)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    Teleporteurs mapTp;
    matrice2D mat;
    joueur joueur1;
    drapeau drapeau1;

    // initialisation des objet du mode duo à 0,0 pour que ça ignore bien et lance comme du solo si jamais on est en solo
    joueur joueur2;
    joueur2.pos = {0,0};
    joueur2.numJoueur = 2;
    drapeau drapeau2;
    drapeau2.pos = {0,0};
    drapeau2.numDrapeau = 2;

    // choix
    string niveau;
    clearScreen();

    if (choix == TextsBoutonModeJeu[1])
    {
        lancerModeDepuisFichier(mat,joueur1,drapeau1, niveau,params, ListeScores, mapTp, joueur2, drapeau2);
    }
    else if (choix == TextsBoutonModeJeu[2])
    {
        lancerModeCampagne(mat,joueur1,drapeau1, niveau,params, ListeScores, mapTp, joueur2, drapeau2);
    }
    else
    {
    // lancement du jeu en fonction du mode ici le mode 2 joueur course et modification des objet du mode 2 joueur domme joueur2 et drapeau2
    GestionLancementModeAleatoireDuoEtSolo(mat,joueur1,drapeau1, niveau,params, ListeScores, mapTp, joueur2, drapeau2, choix);
    }
}

/**
 * @brief permet de choisir entre les 3 mode aléatoire qui existe solo, course en duo affrontement, et capture & return en duo affrontement
 * @param mat la grille de notre labyrtinthe pour qui va être modifié en fonction des mods et transféré à la fonction lancementJeuGenerique qui gère tous les modes de jeu à la fois
 * @param joueur1 les infos relative au joueur numéro 1 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param drapeau1 les infos du drapeau numéro 1 comme sa position de son numéro
 * @param niveau une string qui va être modifié pour savoir quel mode de jeu est lancé
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores la liste des scores pour être transféré dans lancementJeuGenerique
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param joueur2 les infos relative au joueur numéro 2 comme la position le numéro le nombre de coup, de clé et la position de la basee
 * @param drapeau2 les infos du drapeau numéro 2 comme sa position de son numéro
 * @param choix une string étant le nom du bouton définit dans constantes.h qui permet de savoir quel mode est lancé
 */
void GestionLancementModeAleatoireDuoEtSolo(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, string niveau, const parametres & params, vector<score> & ListeScores,
                                            Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2, const string & choix)
{

    initMat(mat, params.nbrL, params.nbrC, joueur1.pos, drapeau1.pos, params);
    cout << mat.size() << endl;
    niveau = to_string(params.nbrC) + 'x' + to_string(params.nbrL); // utilisation de to_string pour la concaténation https://en.cppreference.com/cpp/string/basic_string/to_string

    ajouterDesPorteEtCleDansLeLabyrinthe(mat,params, joueur1.pos); // si on part du joueur 1 pour rajouter les porte ça marchera aussi pour le joueur 2 si jamais on est en duo grâce à la ligne de départ faite
    mapTp = ajouterDesTeleporteursDansLeLabyrinthe(mat,params);
    ajouterDesBonusDansLeLabyrinthe(mat,params);

    if (choix == TextsBoutonModeJeuDuo[0])
    {
        joueur2.pos.abscisse = 1;
        niveau = "DuoRun" + niveau;
        // il faut cut la ligne du haut du labyrinth pour relier les 2 joueur et donc moins inégalité et une sorte de ligne de départ
        mettreVideLigneLabyrinthe(mat, 1, params);
    }
    else if (choix == TextsBoutonModeJeuDuo[1])
    {
        cout << "C&R" << endl;
        joueur2.pos.abscisse = 1;
        // faut initialiser la position du drapeau
        drapeau2.pos.ordonnee = drapeau1.pos.ordonnee;
        drapeau2.pos.abscisse = (params.nbrC-1)-drapeau1.pos.abscisse;

        niveau = "DuoC&R" + niveau;
        // il faut cut la ligne du haut du labyrinth pour relier les 2 joueur et donc moins inégalité et une sorte de ligne de départ
        mettreVideLigneLabyrinthe(mat, 1, params);
    }
    else
    {
        // on est donc en mode solo aléatoire
        niveau = "Solo" + niveau;
    }
    lancementJeuGenerique(mat,joueur1,drapeau1, niveau,params, ListeScores, mapTp, joueur2, drapeau2);
}

/**
 * @brief permet de lancer le mode campagne qui va enchainer plusieur niveau jusqua ce que l'on gagne la campagne
 *          (on peut pas vrm perdre un niveau car si on prends des dégats au pire on revient au début et on perd de nbCoup donc chill)
 *           stocké dans build_yaml_files/campagne
 * @param mat la grille de notre labyrtinthe pour qui va être modifié en fonction des mods et transféré à la fonction lancementJeuGenerique qui gère tous les modes de jeu à la fois
 * @param joueur1 les infos relative au joueur numéro 1 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param drapeau1 les infos du drapeau numéro 1 comme sa position de son numéro
 * @param niveau une string qui va être modifié pour savoir quel mode de jeu est lancé
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores la liste des scores pour être transféré dans lancementJeuGenerique
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param joueur2 les infos relative au joueur numéro 2 comme la position le numéro le nombre de coup, de clé et la position de la basee
 * @param drapeau2 les infos du drapeau numéro 2 comme sa position de son numéro
 */
void lancerModeCampagne(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, string niveau, const parametres & params, vector<score> & ListeScores,
                        Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2)
{

    for (const string & nomFichier : TextsNomFichiersCampagne)
    {
        joueur1.nbCoup = 0;
        // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
        if (!initJeuFichier(nomFichier, mat, joueur1.pos, drapeau1.pos, params, mapTp))
        {
            cout << "le fichier " << nomFichier << " est corrompu" << " on passe au prochaine niveau de la campagne" ;
            continue;
        }
        niveau = nomFichier;
        lancementJeuGenerique(mat,joueur1,drapeau1, niveau,params, ListeScores,mapTp, joueur2, drapeau2);
        clearScreen();
    }
    cout << "bien joueur vous avez réussi la campagne" << endl;
}

/**
 * @brief permet lancer le mode de jeu ou on donne le nom d'un fichier yaml pour charger le niveau il sont stocké dans build_yaml_files/niveau_personnalisable
 * @param mat la grille de notre labyrtinthe pour qui va être modifié en fonction des mods et transféré à la fonction lancementJeuGenerique qui gère tous les modes de jeu à la fois
 * @param joueur1 les infos relative au joueur numéro 1 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param drapeau1 les infos du drapeau numéro 1 comme sa position de son numéro
 * @param niveau une string qui va être modifié pour savoir quel mode de jeu est lancé
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores la liste des scores pour être transféré dans lancementJeuGenerique
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param joueur2 les infos relative au joueur numéro 2 comme la position le numéro le nombre de coup, de clé et la position de la basee
 * @param drapeau2 les infos du drapeau numéro 2 comme sa position de son numéro
 */
void lancerModeDepuisFichier(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, string niveau, const parametres & params, vector<score> & ListeScores,
                             Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2)
{

    bool loadSucces = false;
    for (;!loadSucces;)
    {
        string nomFichier;
        cout << "donner le nom du fichier pour le load:" << endl;
        cin >> nomFichier;
        nomFichier = prefixNameFichierPresonnalisable + nomFichier;
        loadSucces = initJeuFichier(nomFichier, mat, joueur1.pos, drapeau1.pos, params, mapTp);
        niveau = nomFichier;
    }

    // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
    lancementJeuGenerique(mat,joueur1,drapeau1, niveau,params, ListeScores,mapTp, joueur2, drapeau2);
}

/**
 * @brief permet de gérer le cycle jour nuit qui change tout les 10 coup et modifier la bouillard de guerre en conséquence
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup
 * @param estJour permet de savoir si il fait jour ou pas vrai si oui faux sinon
 * @param rayonBrouillardDeGuerre la taille de vision autours du joueur qui change ici en fonction de jour nuit
 */
void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour, unsigned & rayonBrouillardDeGuerre)
{
    if (compteurCoup%10 == 0)
    {
        estJour = estJour == false;
    }
    if (estJour)
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    else
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreNuitDefaut;
}


/**
 * @brief lance le jeu de base en fonction de plusieurs paramêtre, est une fonction générique permettant à la fois le lancement de tout les mode solo (campagne, aléatoire, chargementFichier)
 *           et les mode duo(course). On départage le mode solo ou duo en fonction de la position du joueur2 de départ si {0,0} c'est une case inatégnable dans les mode 2 joueur on (code pour cela)
 *            donc c'est du solo sinon duo. Et permet aussi de savoir si quel gameplay utilisé en fonction des modes duo (capture & return, course).
 *            Cette façon de faire permet de facilement rajouter un second joueur dans n'importe quel mode car il est déjà la à attendre caché enft ^^, pareil pour le mode Capture & return
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur1 les infos relative au joueur numéro 1 comme la position le numéro le nombre de coup, de clé et la position de la base
 * @param drapeau1 les infos du drapeau numéro 1 comme sa position de son numéro
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans gestionScoreFinPartie
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param joueur2 les infos relative au joueur numéro 2 comme la position le numéro le nombre de coup, de clé et la position de la basee, comme dit si en 0,0 de base on ignore ça veut dire que c'est le mode solo
 * @param drapeau2 les infos du drapeau numéro 2 comme sa position de son numéroe, si jamais on est en mode duo (donc la position du second joueur différente de 0,0) alors on peut être en mode capture & return
 *       si la position du second drapeau est différente de 0,0
 * @bug l'un des 2 joueurs peut rester appuyer alors que l'autre nn si il est le premier à rester appuyer jcrois
 */
void lancementJeuGenerique(matrice2D & mat,joueur & joueur1, drapeau & drapeau1, const string niveau, const parametres & params, vector<score> & ListeScores,
                          Teleporteurs & mapTp, joueur & joueur2, drapeau & drapeau2)
{
    // pour tous les modes de jeu
    unsigned rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    bool estJour = true;
    unsigned compteurCoup (0); // car le nbCoups va être réduit ou modifié en fonction de pénalités donc il faut un autre compteur et il ya 2 nbCoup si lancé en mode 2 joueur*

    // pour le mode duo en général
    bool EstEnModeDuo = (joueur2.pos.abscisse != 0 || joueur2.pos.ordonnee != 0);

    // pour le mode capture & return
    bool EstEnmodeCaptureEtRetourner = (drapeau2.pos.abscisse != 0 || drapeau2.pos.ordonnee != 0);

    // regarde si c'est un lancement en mode duo
    if (EstEnModeDuo)
    {
        // rajoute le deuxieme joueur si oui
        mat[joueur2.pos.ordonnee][joueur2.pos.abscisse] = params.symboleJoueur;
        // et regarde si le mode capture & return est aussi lancé (que en duo donc il est imbriqué
        // même si on devrait jamais placer le second drapeau autre part qu'en 0,0 si jamais c'est pas du duo)
        if (EstEnmodeCaptureEtRetourner)
        {
            // rajoute le 2eme drapeau si oui
            mat[drapeau2.pos.ordonnee][drapeau2.pos.abscisse] = params.symboleDrapeau;
        }
    }
    // on affiche une première fois pour avoir un affichage avant le premier mouvement (getch)
    afficherUiEtLabyrinthe(mat, joueur1, niveau, params, rayonBrouillardDeGuerre,estJour,joueur2);

    // on initialise les bases ou on doit ramener le drapeau, c'est la position de départ des 2 joueur, utile notamment pour le mode capture & return
    joueur1.basePos = joueur1.pos;
    joueur2.basePos = joueur2.pos;

    for (;(
             // condition de fin de tout les modes de base et course
             ( !(joueur1.pos == drapeau1.pos) && !(joueur2.pos == drapeau1.pos) && !EstEnmodeCaptureEtRetourner )
             // condition de fin du mode capture and return si jamais lancé
             || ( EstEnmodeCaptureEtRetourner && !( (joueur1.aDrapeauAdverse && (joueur1.pos == joueur1.basePos)) || (joueur2.aDrapeauAdverse && (joueur2.pos == joueur2.basePos))  ) )
             );)
    {
        // permet de récupérer les touches le système ne fait pas un joueur puis l'autre en duo il suffit de spam et c'est équitable
        char c =getch();

        // variable pour savoir si il ya eu un mouvement ou non après
        unsigned CompteurCoupAvantPotentielMouvement = compteurCoup;

        bougeJeton(mat,c ,joueur1, params, compteurCoup,mapTp,joueur2,drapeau1,drapeau2);

        // donc le temps avance on actualise le cycle jour nuit
        if (CompteurCoupAvantPotentielMouvement != compteurCoup)
            gestionCycleJourNuit(compteurCoup, estJour, rayonBrouillardDeGuerre);

        clearScreen();
        afficherUiEtLabyrinthe(mat, joueur1, niveau, params,rayonBrouillardDeGuerre,estJour, joueur2);
    }
    clearScreen();

    if ( (joueur1.pos == drapeau1.pos && !EstEnmodeCaptureEtRetourner) || (EstEnmodeCaptureEtRetourner && (joueur1.aDrapeauAdverse && joueur1.pos == joueur1.basePos)))
    {
        cout << "gagné joueur 1 " << endl;
        gestionScoreFinPartie(ListeScores,joueur1.nbCoup,niveau,params);
    }
    else if ( (joueur2.pos == drapeau1.pos && !EstEnmodeCaptureEtRetourner) || (EstEnmodeCaptureEtRetourner && (joueur2.aDrapeauAdverse && joueur2.pos == joueur2.basePos)))
    {
        cout << "gagné joueur 2 " << endl;
        gestionScoreFinPartie(ListeScores,joueur2.nbCoup,niveau,params);
    }
}

/**
 * @brief gère l'ajout de notre score à la fin d'une partie
 * @param ListeScores pour être donné au différentes fonction nécéssaire à l'ajout de notre score en fin de partie, notamment ajouterScore,triListeScore,sauvegarderScores
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 */
void gestionScoreFinPartie(vector<score> & ListeScores,const ushort & nbCoups,const string & niveau, const parametres & params)
{
    string pseudo;
    // gestion du pseudo pour éviter aussi une taille trop grande en vrai on gère tt ça dans l'affichage mais bon faut quand même limiter
    for (;pseudo.size() > kTailleMaxDuPseudo || pseudo.size() <= 2;)
    {
        cout << "donner un pseudo(sans espace, taille >2 et <15 lettres):" << endl;
        cin >> pseudo;
    }

    // ajouter le nouveau score
    ajouterScore(ListeScores, score{pseudo, nbCoups, niveau});
    // trier la listeScores et la resize à 10

    triListeScore(ListeScores);

    sauvegarderScores("build_yaml_files/scores.yaml" ,ListeScores);
    string tmp1 = "regarder le classement (" ;
    string tmp2 = " / ?)";
    string textDemandeSiRegarderClassementTmp = tmp1 + params.toucheSelect + tmp2;
    afficherDansUneBox(textDemandeSiRegarderClassementTmp, 2,4,kMagenta,kCyan);
    char c =getch();
    if (c == params.toucheSelect)
        menuTop10(ListeScores);
}



