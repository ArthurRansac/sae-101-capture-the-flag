/**
 * @file menu_principal.cpp
 * @brief gestion du menu principal avec des boutons
 * @author Ransac Arthur
 * @date 2026-12-14
 */

#include "menu_principal.h"
#include "constantes.h"
#include "affichage.h"
#include <iostream>
#include <ctime>
#include "scores.h"
#include "jeu.h"
#include "predicat.h"
#include "chargement_fichier.h"

using namespace std;


/**
 * @brief permet de faire de petites pauses pas encore utile mais peut l'être notamment pour éviter les clignotement lors d'affichage répétés
 * @param duree un nombre réel plutôt long car time(NULL) semble être géant donc il faut ça pour éviter des problèmes
 */
void pause(double duree) // en seconde peut être utile à voir
{
    while (time(NULL) < duree){}
}

/**
 * @brief la boucle principale qui permet de se deplacer dans les boutons du menu jusqua selectionner un bouton
 * @param params pour pouvoir récupérer les touche depuis la config car l'affichage des tool tips sur les touches et modulaire bien sur
 * @return on renvoie notre choix de bouton sous forme d'une string étant le texte de ce bouton
 * ( tout les textes de boutons des différents menu sont stocké dans constantes.h ( pas choisi des index ou nombre de bouton pour une meilleurs sémantique et debug aussi ))
 * @param listeScores permet d'être transféré dans la fonction de gestion du choix des menu
 */
void menuPrincipal(parametres & params, vector<score> & listeScores )
{

    // seed pour l'aléatoire
    srand(time(NULL));

    int posCurseur (0);
    couleurPolice(kNoir);
    couleurFond(kBlanc);
    cout << rand() << endl;
    vector<unsigned> BorduresW {unsigned(rand()%13+6),unsigned(rand()%8+2),unsigned(rand()%8+2),unsigned(rand()%8+2)};
    vector<unsigned> BorduresH {unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+1)};
    vector<unsigned> CouleursPolice {kMagenta,kNoir,kRouge,kCyan};
    vector<unsigned> CouleursFond {kVert,kMagenta,kCyan,kRouge};

    clearScreen();

    // le ppal (faudrait peut être pouvoir quitter le jeu ^^ avec une touche autre que ctrl+C en vrai)
    for (;;)
    {

        sousMenuInfoDeplacement(params);

        unsigned garderAncienCouleur = CouleursFond[posCurseur];
        CouleursFond[posCurseur] = kCouleurSelection;
        afficherPlusieursBoxCoteACote(TextsBoutonMenuPrincipale,BorduresW,BorduresH,CouleursPolice,CouleursFond);
        CouleursFond[posCurseur] = garderAncienCouleur;

        char c;
        c = getch(); // regarde si on donne une instruction
        GestionCuseur(posCurseur,c,params, TextsBoutonMenuPrincipale.size());
        if (c == params.toucheSelect)
            gestionMenuPrincipal(TextsBoutonMenuPrincipale[posCurseur], params, listeScores);
        clearScreen();
    }
}

/**
 * @brief permet d'afficher de manière dynamique les touches load depuis le fichier config.yaml ou la config default pour se déplacer dans les menus
 * @param params pour récupérer les différentes touches nécessaire dans la config
 */
void sousMenuInfoDeplacement(const parametres & params)
{
    // afficher les instructions du menu (touches) la concaténation est un peu débile car il faut pas de constante et tt entre string et char
    string infoMenuTmp = " (<-) : ";
    string infoMenu = infoMenuTmp + params.toucheGauche;
    infoMenuTmp = " | (->) : ";
    infoMenu += infoMenuTmp + params.toucheDroite;
    infoMenuTmp = " | (Selection) : ";
    infoMenu += infoMenuTmp + params.toucheSelect;

    afficherDansUneBox(infoMenu,2,2, kCyan,kMagenta);
}

/**
 * @brief permet de faire bouger en fonction des touches appuyée le curseur avec un système de retours au début quand on arrive à la fin de la liste de bouton sur l'écran
 * @param posCurseur l'index du curseur commencant à 0
 * @param c la touche appuyer par l'utilisateur
 * @param params pour récupérer les touche config et comparer avec c (savoir si on va à gauche droite ou rien)
 * @param positionMax le nombre de bouton dans le menu donc la position max à laquelle peut aller le curseur avant de revenir au début
 */
void GestionCuseur(int & posCurseur,const char c, const parametres & params, const size_t positionMax)
{
    if (c == params.toucheDroite)
        posCurseur+=1;
    if (c == params.toucheGauche)
        posCurseur-=1;
    posCurseur= ( (posCurseur%int(positionMax))+positionMax ) % int(positionMax); // il faut que même en négatif on est -1%4 congru à 3 pour revenir
                                                                              //    par la gauche à la fin la ça donne en négatif donc faut revenir en positif
                                                                              // source de l'idée : https://stackoverflow.com/questions/14997165/fastest-way-to-get-a-positive-modulo-in-c-c
}

/**
 * @brief si on appuie sur la touche pour selectionner notre choix dans le menu principal, alors c'est ici que l'on va gérer quoi faire en fonction du choix
 * (différents boutons <selection mode de jeu>, <choix taille grille>, <consulter top 10>, <consulter regle> )
 * @param choix le texte stocké dans constante.h du bouton appuyé pas l'utilisateur permet de savoir lequel à était appuyé tout simplement
 * @param params permet d'être transféré dans les différents fonction appelées en fonction du choix fait
 * @param listeScores permet d'être transféré dans les différents fonction appelées en fonction du choix fait
 */
void gestionMenuPrincipal(const string choix,parametres & params, vector<score> & listeScores)
{
    if (choix == TextsBoutonMenuPrincipale[0])
    {
        // lancement de sélection des différents mode de jeu
        menuSelectionModeDeJeu(params,listeScores);
    }
    if (choix == TextsBoutonMenuPrincipale[1])
    {
        // lancement du menu de modification de la taille de la grille aléatoire
        menuChoixModificationTailleGrillePourModeAleatoire(params);
    }
    if (choix == TextsBoutonMenuPrincipale[2])
    {
        menuTop10(listeScores);
    }
    if (choix == TextsBoutonMenuPrincipale[3])
    {
        menuRegle();
    }
}

/**
 * @brief affiche une box avec les indication pour revenir au menu principal notamment le fait d'appuyer sur n'importe qu'elle touche
 */
void afficherRevenirAuMenuPrincipal()
{
    afficherDansUneBox("(revenir au menu principal) : ?", 1, 2, kCyan,kMagenta);
}

/**
 * @brief une fonction intermédiaire qui permet l'affichage à l'aide d'autre fonction du menu du classement, gère aussi l'affichage des indications pour en sortir et le fait d'en sortir
 * @param listeScores pour récupérer les scores qui ont été chargé depuis le fichier scores.yaml et le transféré à la fonction afficherTop10
 */
void menuTop10(const vector<score> & listeScores)
{
    afficherTop10(listeScores);
    afficherRevenirAuMenuPrincipal();
    getch(); // va attendre jusqua une entrée clavier pour arréter l'affichage et revenir au menu principal qui est la fonction qui l'appel
}

/**
 * @brief affiche et gère le menu complet de choix des modes de jeu et les fait de revenir au menu principal
 * @param params pour récupérer les différentes touches nécessaire dans la config
 * @param listeScores pour être transféré dans la selection du mode qui lui même la tranféfer au lancement du jeu qui en a besoin
 */
void menuSelectionModeDeJeu(const parametres & params, vector<score> & listeScores)
{
    vector<unsigned> BorduresW {unsigned(rand()%13+6),unsigned(rand()%8+2),unsigned(rand()%8+2),unsigned(rand()%8+2),unsigned(rand()%8+2)};
    vector<unsigned> BorduresH {unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+2)};
    vector<unsigned> CouleursPolice {kMagenta,kRouge,kCyan,kBlanc,kBlanc};
    vector<unsigned> CouleursFond {kVert,kCyan,kRouge,kBleu,kNoir};

    int posCurseur (0);

    clearScreen();
    for (;;)
    {

        sousMenuInfoDeplacement(params);

        unsigned garderAncienCouleur = CouleursFond[posCurseur];
        CouleursFond[posCurseur] = kCouleurSelection;
        afficherPlusieursBoxCoteACote(TextsBoutonModeJeu, BorduresW,BorduresH,CouleursPolice,CouleursFond);
        CouleursFond[posCurseur] = garderAncienCouleur;

        char c;
        c = getch();
        GestionCuseur(posCurseur,c,params, TextsBoutonModeJeu.size());

        if (c == params.toucheSelect)
        {
            if (!GestionMenuChoixMode(TextsBoutonModeJeu[posCurseur],params,listeScores))
                return;
        }
        clearScreen();
    }
}

/**
 * @brief gère la selection d'un mode de jeu entre <aléatoire>, <chargement depuis fichier>, <campagne>, <revenir au menu principal> et appel les fonctions correspondante selon le choix fait
 * @param choix le texte stocké dans constante.h du bouton appuyé pas l'utilisateur permet de savoir lequel à était appuyé tout simplement
 * @param params pour pouvoir être transféré dans les différents lancement qui en ont besoin dont le jeu qui a besoin de la config
 * @param listeScores pour pouvoir être transféré dans les différents lancement qui en ont besoin dont le jeu qui a besoin de la liste des scores pour la mettre à jour
 * @return on va lancer le jeu et à la fin seulement le return false va s'effectuer et nous permettre de dire à la fonction afficheSelectionModeDeJeu de aussi se stoper,
 * et donc nous faire remonter directement au menu principal à la fin d'une partie. Si vrai c'est que rien a été fait ne devrait pas arriver mais on sait jamais
 *  ( l'idée c'est que false nous fait revenir au menu principal )
 */
bool GestionMenuChoixMode(const string choix,const parametres & params, vector<score> & listeScores)
{
    clearScreen();
    if (choix == TextsBoutonModeJeu[0])
    {
        // lancement du jeu en mode aléatoire
        lancerModeAleatoire(params,listeScores, choix);
        return false;
    }
    if (choix == TextsBoutonModeJeu[1])
    {
        // lancement du jeu en chargement depuis fichier
        lancerModeDepuisFichier(params,listeScores);
        return false;
    }
    if (choix == TextsBoutonModeJeu[2])
    {
        // lancemnt du jeu en mode campagne
        lancerModeCampagne(params, listeScores);
        return false;
    }
    if (choix == TextsBoutonModeJeu[3])
    {
        menuSelectionModeDeJeuDuo(params, listeScores);
        return true;
    }
    if (choix == TextsBoutonModeJeu[4])
    {
        // faut revenir au menu principale
        return false;
    }
    return true;
}

/**
 * @brief permet de récupérer avec une demande bien stylisé un entier naturel impaire par l'utilisateur, va redemander en boucle jusqua donner une bonne réponse
 * @param kTextDemande une string qui va expliquer à quoi va correspondre l'entier naturel demandé
 * @return l'entier naturel impaire demandé à l'utilisateur forcément valide car on redemande
 */
unsigned recupererUnUnsignedImpaireDeUtilisateur(const string & kTextDemande, const unsigned & seuil)
{
    afficherDansUneBox(kTextDemande,2,1,kNoir,kCyan); // pas de couleur en base
    string Tmp;
    for (cin >> Tmp;!isStringDigit(Tmp) || unsigned(stoi(Tmp))%2!=1 || unsigned(stoi(Tmp)) < 5 || unsigned(stoi(Tmp)) > seuil; cin >> Tmp)
        cout << "faut donner un nbr impaire enft" << ", entre " << 5 << " et " << seuil << endl;
    return unsigned(stoi(Tmp));
}

/**
 * @brief gère l'affichage du choix de la taille des grille et le retour au menu principal
 * @param params pour pouvoir être transféré dans les différents lancement qui en ont besoin dont le jeu qui a besoin de la config
 */
void menuChoixModificationTailleGrillePourModeAleatoire(parametres & params)
{
    clearScreen();
    afficherDansUneBox("Choix des taille ",2,1,kNoir,kCyan);
    params.nbrC =    recupererUnUnsignedImpaireDeUtilisateur("donner la taille horizontale", 160);
    params.nbrL =    recupererUnUnsignedImpaireDeUtilisateur("donner la taille vertical",40);
    afficherRevenirAuMenuPrincipal();
    getch(); // va attendre jusqua une entrée clavier pour arréter l'affichage et revenir au menu principal qui est la fonction qui l'appel
}



/**
 * @brief gère l'affichage des règles et le retour au menu principal
 */
void menuRegle()
{
    clearScreen();
    afficherDansUneBox("les regles: ",2,1,kCyan,kRouge);
    lireEtAfficherUnFichier(kNomFichierRegle);
    afficherRevenirAuMenuPrincipal();
    getch(); // va attendre jusqua une entrée clavier pour arréter l'affichage et revenir au menu principal qui est la fonction qui l'appel

}

/**
 * @brief affiche et gère le menu complet de choix des modes de jeu en duo et permet de revenir au menu précédent aussi, les differentes menu comme ça peuvent presque être réunis sous une fonction à voir pour la gestion du choix du menu qui est quand même complexe à factoriser
 * @param params pour récupérer les différentes touches nécessaire dans la config
 * @param listeScores pour être transféré dans la selection du mode qui lui même la tranféfer au lancement du jeu qui en a besoin
 *
 */
void menuSelectionModeDeJeuDuo(const parametres & params, vector<score> & listeScores)
{
    vector<unsigned> BorduresW {unsigned(rand()%13+6),unsigned(rand()%8+2),unsigned(rand()%8+2)};
    vector<unsigned> BorduresH {unsigned(rand()%8+1),unsigned(rand()%8+1),unsigned(rand()%8+1)};
    vector<unsigned> CouleursPolice {kMagenta,kRouge,kCyan};
    vector<unsigned> CouleursFond {kVert,kCyan,kRouge};

    int posCurseur (0);

    clearScreen();
    for (;;)
    {
        sousMenuInfoDeplacement(params);

        unsigned garderAncienCouleur = CouleursFond[posCurseur];
        CouleursFond[posCurseur] = kCouleurSelection;
        afficherPlusieursBoxCoteACote(TextsBoutonModeJeuDuo, BorduresW,BorduresH,CouleursPolice,CouleursFond);
        CouleursFond[posCurseur] = garderAncienCouleur;

        char c;
        c = getch();
        GestionCuseur(posCurseur,c,params, TextsBoutonModeJeuDuo.size());

        if (c == params.toucheSelect)
        {
            if (!GestionMenuChoixModeDuo(TextsBoutonModeJeuDuo[posCurseur],params,listeScores))
                return;
        }
        clearScreen();
    }
}

/**
 * @brief gère la selection d'un mode de jeu entre <aléatoire>, <chargement depuis fichier>, <campagne>, <revenir au menu principal> et appel les fonctions correspondante selon le choix fait
 * @param choix le texte stocké dans constante.h du bouton appuyé pas l'utilisateur permet de savoir lequel à était appuyé tout simplement
 * @param params pour pouvoir être transféré dans les différents lancement qui en ont besoin dont le jeu qui a besoin de la config
 * @param listeScores pour pouvoir être transféré dans les différents lancement qui en ont besoin dont le jeu qui a besoin de la liste des scores pour la mettre à jour
 * @return on va lancer le jeu et à la fin seulement le return false va s'effectuer et nous permettre de dire à la fonction afficheSelectionModeDeJeu de aussi se stoper,
 * et donc nous faire remonter directement au menu principal à la fin d'une partie. Si vrai c'est que rien a été fait ne devrait pas arriver mais on sait jamais
 *  ( l'idée c'est que false nous fait revenir au menu principal )
 */
bool GestionMenuChoixModeDuo(const string choix,const parametres & params, vector<score> & listeScores)
{
    clearScreen();
    if (choix == TextsBoutonModeJeuDuo[0])
    {
        // lancement du jeu duo course
        lancerModeAleatoire(params,listeScores, choix);
        return false;
    }
    if (choix == TextsBoutonModeJeuDuo[1])
    {
        // lancement du jeu duo capture & return
        lancerModeAleatoire(params,listeScores, choix);
        return false;
    }
    {
        // faut revenir au menu selection mode de jeu
        return false;
    }
    return true;
}
