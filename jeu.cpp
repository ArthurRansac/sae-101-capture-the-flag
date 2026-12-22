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

using namespace std;


/**
 * @brief permet de gérer les déplacement du joueur haut bas gauche droite
 * @param mat la grille de notre labyrtinthe
 * @param deplacement le caractère appuyer par l'utilisateur
 * @param posJoueur position du joueur
 * @param nbCoup nombre de coup joueur peut être actualisé selon les pénalité donc son nom est plutot le score final en vrai
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup marche pour les 2 joueurs c'est un nombre de tour
 * @param nbrCle le nombre de cle posséder par le joueur pour pouvoir savoir si on peut passer la porte est transférer à actualiseJoueur
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1 (très pratique ^^)
 * @param posJoueur2 la position de du joueur numéro 2 qui va être nécessaire pour gestionCollisionEtInteractionObjet et éviter les bugs quand ils rentrent en collisions
 * @param nbCoup2 nombre de coup du second joueur peut être actualisé selon les pénalité donc son nom est plutot le score final en vrai
 * @param nbrCle le nombre de cle posséder par le second joueur pour pouvoir savoir si on peut passer la porte est transférer à actualiseJoueur
 */
void bougeJeton (matrice2D & mat, char deplacement, position & posJoueur, ushort & nbCoup,const parametres & params, unsigned & compteurCoup,unsigned & nbrCle,
                Teleporteurs & mapTp, position & posJoueur2, ushort & nbCoup2, unsigned & nbrCle2)
{
    char toucheHaut = tolower(params.toucheHaut);
    char toucheBas = tolower(params.toucheBas);
    char toucheGauche = tolower(params.toucheGauche);
    char toucheDroite = tolower(params.toucheDroite);

    char toucheHaut2 = tolower(params.toucheHaut2);
    char toucheBas2 = tolower(params.toucheBas2);
    char toucheGauche2 = tolower(params.toucheGauche2);
    char toucheDroite2 = tolower(params.toucheDroite2);


    // on a 4 cas
    if (deplacement == toucheHaut)
    {
        gestionCollisionEtInteractionObjet(mat,posJoueur,0,-1,params,nbrCle,mat.size(),0,nbCoup,compteurCoup,mapTp, posJoueur.ordonnee, posJoueur2);
    }
    else if (deplacement == toucheBas)
    {
        gestionCollisionEtInteractionObjet(mat,posJoueur,0,+1,params,nbrCle,mat.size()-1,-1,nbCoup,compteurCoup,mapTp,posJoueur.ordonnee,posJoueur2);
    }
    else if (deplacement == toucheGauche)
    {
        gestionCollisionEtInteractionObjet(mat,posJoueur,-1,0,params,nbrCle,mat[0].size(),0,nbCoup,compteurCoup,mapTp,posJoueur.abscisse,posJoueur2);
    }
    else if (deplacement == toucheDroite)
    {
        gestionCollisionEtInteractionObjet(mat,posJoueur,1,0,params,nbrCle,mat[0].size()-1,-1,nbCoup,compteurCoup,mapTp,posJoueur.abscisse,posJoueur2);
    }
    // pour le 2eme joueur si jamais on est en solo il est positionné de base en 0 0 un case inacessible dans les autres mode de jeu donc ça devrait être ok (à voir pour les niveaux personnalisable )
    if (!(posJoueur2.abscisse == 0 && posJoueur2.ordonnee == 0))
    {
        // on a 4 cas
        if (deplacement == toucheHaut2)
        {
            gestionCollisionEtInteractionObjet(mat,posJoueur2,0,-1,params,nbrCle2,mat.size(),0,nbCoup2,compteurCoup,mapTp, posJoueur2.ordonnee, posJoueur);
        }
        else if (deplacement == toucheBas2)
        {
            gestionCollisionEtInteractionObjet(mat,posJoueur2,0,+1,params,nbrCle2,mat.size()-1,-1,nbCoup2,compteurCoup,mapTp,posJoueur2.ordonnee,posJoueur);
        }
        else if (deplacement == toucheGauche2)
        {
            gestionCollisionEtInteractionObjet(mat,posJoueur2,-1,0,params,nbrCle2,mat[0].size(),0,nbCoup2,compteurCoup,mapTp,posJoueur2.abscisse,posJoueur);
        }
        else if (deplacement == toucheDroite2)
        {
            gestionCollisionEtInteractionObjet(mat,posJoueur2,1,0,params,nbrCle2,mat[0].size()-1,-1,nbCoup2,compteurCoup,mapTp,posJoueur2.abscisse,posJoueur);
        }
    }
}

/**
 * @brief permet de modifier la matrice après le déplacement du joueur en rempalcant par le bon élément l'ancienne position
 *  et faire bouger le joueur selon un décalage en abscisse et oronnée
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param posJoueur position du joueur sur la grille
 * @param x le décalage du joueur en abscisse pour se prochaine position
 * @param y le décalage du joueur en ordonnée pour se prochaine position
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param nbrCle incrémenter de 1 si jamais on marche sur une cle et avance et fait disparaitre la cle
 * @return renvoie l'ancienne position pour debug si jamais on doit réafficher de trucs
 */
position actualiseJoueur(matrice2D & mat, position & posJoueur, int x, int y, const parametres & params, unsigned & nbrCle)
{
    position anciennePos = posJoueur;
    // verif si on est sur une cle
    if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symboleCle)
    {
        // rajoute 1 cle
        ++nbrCle;
    }
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] == params.symboleJoueur)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleVide;
    posJoueur.ordonnee += y;
    posJoueur.abscisse += x;
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] != params.symboleTeleporteur)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
    return anciennePos;
}

/**
 * @brief permet de modifier la matrice après le déplacement du joueur en rempalcant par le bon élément l'ancienne position
 *  et faire bouger le joueur selon un décalage en abscisse et oronnée
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param posJoueur position du joueur sur la grille
 * @param x le décalage du joueur en abscisse pour se prochaine position
 * @param y le décalage du joueur en ordonnée pour se prochaine position
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param nbrCle incrémenter de 1 si jamais on marche sur une cle et avance et fait disparaitre la cle
 * @param seuilFin pour pouvoir vérifier si le prochain déplacement ne va pas faire de débordement de tableau positif
 * @param seuilDeb  pour pouvoir vérifier si le prochain déplacement ne va pas faire de débordement de tableau negatif
 * @param nbCoup nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param posElemAVerif la position qui va être vérifier avec le seuilFin et seuilDeb car ça peut être ordonnee ou abscisse en fonction d'aller haut bad ou gauche droite
 * @param autrePosJoueur la position de l'autre joueur dans tt les cas même en solo il va juste être placé à un endroit inacessible plus simple que copier coller plein
 *           de bout de code à voir si ça reste gérable sachant que le jeu va pas être géant
 */
void gestionCollisionEtInteractionObjet(matrice2D & mat, position & posJoueur, int x, int y, const parametres & params, unsigned & nbrCle, const unsigned & seuilFin,
                                        const int & seuilDeb, ushort & nbCoup, unsigned & compteurCoup, Teleporteurs & mapTp,const unsigned & posElemAVerif,position & autrePosJoueur)
{
    if (int(posElemAVerif) > seuilDeb && posElemAVerif < seuilFin && (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] != params.symboleMur) )
    {
        position anciennePos;
        if ( mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symbolePorte && nbrCle > 0 ) // si on veut ouvrir une porte
        {
            --nbrCle;
            anciennePos = actualiseJoueur(mat, posJoueur, x, y, params,nbrCle );
            ++nbCoup;
            ++compteurCoup;
        }
        else if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symboleTeleporteur)
        {
            anciennePos = actualiseJoueur(mat, posJoueur, x, y, params,nbrCle );
            posJoueur = mapTp[posJoueur];
            ++nbCoup;
            ++compteurCoup;
        }
        else if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symboleBonus)
        {
            anciennePos = actualiseJoueur(mat, posJoueur, x, y, params,nbrCle );
            if (nbCoup >= 5 ) nbCoup -= 5;
            else
                nbCoup = 0;
        }
        else if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] != params.symbolePorte)
        {
            anciennePos = actualiseJoueur(mat, posJoueur, x, y, params,nbrCle );
            ++nbCoup;
            ++compteurCoup;
        }
        else if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symboleJoueur)
        {
            anciennePos = actualiseJoueur(mat, posJoueur,x, y, params, nbrCle);
            ++nbCoup;
            ++compteurCoup;
            mat[posJoueur.ordonnee-y][posJoueur.abscisse-x] = params.symboleVide;
        }
        else
        {
            anciennePos = actualiseJoueur(mat, posJoueur,x, y, params, nbrCle);
            ++nbCoup;
            ++compteurCoup;
            mat[posJoueur.ordonnee-y][posJoueur.abscisse-x] = params.symboleVide;
            anciennePos = {posJoueur.abscisse-x,posJoueur.ordonnee-y};
        }

        if (anciennePos == autrePosJoueur) // donc il vient de s'en aller de la position de l'autre joueur il faut donc le réécrire
        {
            mat[anciennePos.ordonnee][anciennePos.abscisse] = params.symboleJoueur;
        }

    }
}

/**
 * @brief Permet de lancer le jeu avec le mode aléatoire qui à besoin d'une taille pour générer aléatoirement un labyrinthe
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeAleatoire(const parametres & params, vector<score> & ListeScores,const string & choix)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    Teleporteurs mapTp;
    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    // choix
    string niveau;

    initMat(mat, params.nbrL, params.nbrC, joueur, drapeau, params);
    cout << mat.size() << endl;
    niveau = to_string(params.nbrC) + 'x' + to_string(params.nbrL); // utilisation de to_string pour la concaténation https://en.cppreference.com/cpp/string/basic_string/to_string

    ajouterDesPorteEtCleDansLeLabyrinthe(mat,params, joueur);
    mapTp = ajouterDesTeleporteursDansLeLabyrinthe(mat,params);
    ajouterDesBonusDansLeLabyrinthe(mat,params);
    // lancement du jeu en fonction du mode ici le mode 2 joueur course
    if (choix == TextsBoutonModeJeuDuo[0])
    {
        niveau = "DuoRun" + niveau;
        // il faut cut la ligne du haut du labyrinth pour relier les 2 joueur et donc moins inégalité et une sorte de ligne de départ
        mettreVideLigneLabyrinthe(mat, 1, params);   
        lancementJeu2joueurCourse(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores, mapTp);
    }
    else
    {
        niveau = "Solo" + niveau;
        lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores, mapTp);
    }
}


/**
 * @brief Permet de lancer le jeu avec le mode campagne qui va lancer plusieur niveau à la suite qui sont prédéfinis dans un dossier campagne/
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeCampagne(const parametres & params, vector<score> & ListeScores)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    Teleporteurs mapTp;

    clearScreen();


    for (const string & nomFichier : TextsNomFichiersCampagne)
    {
        ushort nbCoups (0); // on reset bien le nombre de coup à chaque lancement de niveau

        // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
        if (!initJeuFichier(nomFichier, mat, joueur, drapeau, params, mapTp))
        {
            cout << "le fichier " << nomFichier << " est corrompu" << "on passe au prochaine niveau de la campagne" ;
            continue;
        }
        lancementJeuOriginal(mat,joueur,drapeau, nbCoups, nomFichier,params, ListeScores,mapTp);
    }
    cout << "bien joueur vous avez réussi la campagne" << endl;


}

/**
 * @brief Permet de lancer le jeu avec le mode campagne qui va lancer plusieur niveau à la suite qui sont prédéfinis dans un dossier campagne/
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeDepuisFichier(const parametres & params, vector<score> & ListeScores)
{

    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    Teleporteurs mapTp;

    // choix
    string niveau;

    clearScreen();
    bool loadSucces = false;
    for (;!loadSucces;)
    {
        string nomFichier;
        cout << "donner le nom du fichier pour le load:" << endl;
        cin >> nomFichier;
        nomFichier = prefixNameFichierPresonnalisable + nomFichier;
        loadSucces = initJeuFichier(nomFichier, mat, joueur, drapeau, params, mapTp);
        niveau = nomFichier;
    }

    // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
    lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores,mapTp);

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
        estJour = !(estJour != false);
    }
    if (estJour)
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    else
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreNuitDefaut;
}


/**
 * @brief lance le jeu de base en fonction de plusieurs paramêtre, est une fonction générique permettant
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur position du joueur sur la grille
 * @param drapeau position du drapeau sur la grille
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans gestionScoreFinPartie
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 */
void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const string niveau, const parametres & params, vector<score> & ListeScores,Teleporteurs & mapTp)
{
    unsigned rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    unsigned nbrCle = 0;
    bool estJour = true;
    //clearScreen();

    afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params, rayonBrouillardDeGuerre,estJour,nbrCle);
    position joueur2 {0,0};
    ushort nbCoups2 (0);
    unsigned nbrCle2 (0);
    unsigned compteurCoup (0); // car le nbCoups va être réduit ou modifié en fonction de pénalités donc il faut un autre compteur
    for (;!(joueur == drapeau);)
    {

        char c =getch();
        bougeJeton(mat,c ,joueur, nbCoups, params, compteurCoup, nbrCle,mapTp,joueur2,nbCoups2,nbrCle2);
        gestionCycleJourNuit(compteurCoup, estJour, rayonBrouillardDeGuerre);
        clearScreen();
        afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params,rayonBrouillardDeGuerre,estJour,nbrCle);

    }
    clearScreen();
    cout << "gagné" << endl;

    // part score
    gestionScoreFinPartie(ListeScores,nbCoups,niveau);
}


/**
 * @brief gère l'ajout de notre score à la fin d'une partie
 * @param ListeScores pour être donné au différentes fonction nécéssaire à l'ajout de notre score en fin de partie, notamment ajouterScore,triListeScore,sauvegarderScores
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 */
void gestionScoreFinPartie(vector<score> & ListeScores,const ushort & nbCoups,const string & niveau)
{
    string pseudo;
    // gestion du pseudo pour éviter aussi une taille trop grande en vrai on gère tt ça dans l'affichage mais bon faut quand même limiter
    for (;pseudo.size() > 15 || pseudo.size() <= 2;)
    {
        cout << "donner un pseudo(sans espace, taille >2 et <15 lettres):" << endl;
        cin >> pseudo;
    }

    // ajouter le nouveau score
    ajouterScore(ListeScores, score{pseudo, nbCoups, niveau});
    // trier la listeScores et la resize à 10

    triListeScore(ListeScores);

    sauvegarderScores("build_yaml_files/scores.yaml" ,ListeScores);
}

/**
 * @brief lance le jeu de base en fonction de plusieurs paramêtre, est une fonction générique permettant
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur position du joueur sur la grille
 * @param drapeau position du drapeau sur la grille
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans gestionScoreFinPartie
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 */
void lancementJeu2joueurCourse(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const string niveau, const parametres & params, vector<score> & ListeScores,Teleporteurs & mapTp)
{

    unsigned rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    unsigned nbrCle = 0;
    bool estJour = true;
    //clearScreen();
    position joueur2 {1,0};
    mat[joueur2.ordonnee][joueur2.abscisse] = params.symboleJoueur;

    afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params, rayonBrouillardDeGuerre,estJour,nbrCle, joueur2); // ici si on a 2 joueur il faudrait donner nbCoups2 et nbrCle2 mais vu que de base ils
                                                                                                                   // sont à 0 et que joueur2 est pas en 0, 0 car c'est la position de non mode 2 joueur
                                                                                                                   // tt va bien à pas les mettres

    ushort nbCoups2 (0);
    unsigned nbrCle2 (0);
    unsigned compteurCoup (0); // car le nbCoups va être réduit ou modifié en fonction de pénalités donc il faut un autre compteur
    for (;!(joueur == drapeau) && !(joueur2 == drapeau);)
    {
        char c =getch();
        bougeJeton(mat,c ,joueur, nbCoups, params, compteurCoup, nbrCle,mapTp, joueur2, nbCoups2, nbrCle2);
        gestionCycleJourNuit(compteurCoup, estJour, rayonBrouillardDeGuerre);
        clearScreen();
        afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params,rayonBrouillardDeGuerre,estJour,nbrCle, joueur2,nbCoups2,nbrCle2);
        //cout << c << endl;
    }
    clearScreen();
    if (joueur == drapeau)
    {
        cout << "gagné joueur 1 " << endl;
        gestionScoreFinPartie(ListeScores,nbCoups,niveau);
    }
    else if (joueur2 == drapeau)
    {
        cout << "gagné joueur 2 " << endl;
        gestionScoreFinPartie(ListeScores,nbCoups2,niveau);
    }
    // part score

}
