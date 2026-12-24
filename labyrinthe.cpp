 /**
 * @file labyrinthe.cpp
 * @brief création du labyrinthe à partir d'un fichier yaml, aide du tp13
 * @author Arthur Ransac
 * @date 10/12/2026
 */

#include "labyrinthe.h"
#include "constantes.h"
#include <random>
#include <stack>
#include <algorithm>
#include "type.h"
#include <iostream>
#include "chemin.h"
#include <cmath>
#include "predicat.h"


using namespace std;

/**
 * @author Alain Casali
 */
void genererLabyrinthe(matrice2D & labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & posDrapeau, const parametres & params) {
    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, params.symboleMur));

    // Moteur aléatoire standard
    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {nbColonnes-1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = params.symboleVide;

    std::stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == params.symboleMur) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = params.symboleVide;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                labyrinthe[suivante.ordonnee][suivante.abscisse] = params.symboleVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }
    // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
    labyrinthe[0][nbColonnes-1] = params.symboleJoueur;

    // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == params.symboleVide) {
            labyrinthe[nbLignes - 1][col] = params.symboleDrapeau;
            posDrapeau.abscisse = col;
            posDrapeau.ordonnee = nbLignes-1 ;
            break;
        }
    }
}

/**
 * @brief permet tout en évitant les erreurs de position qui dépasse la matrice de placer un symbole dans une case
 * @param mat la grille de notre labyrtinthe
 * @param posElem la position de l'élément à placer
 * @param symbol le symbol qui va être donner à cet élement
 * @return vrai si on arrive à placer l'élement et faux sinon donc la position récupérer dans le fichier yaml est fausse
 */
bool placerUnElementDansMat(matrice2D & mat, const position & posElem, const char symbol)
{
    if ( (posElem.ordonnee > mat.size()) || (posElem.abscisse > mat[0].size()) ) // utilisation de mat[0] car il devrait y avoir au moins 1x1
    {
        cout << "le fichier est corrompu" << endl;
        return false;
    }

    mat[posElem.ordonnee][posElem.abscisse] = symbol;
    return true;
}


/**
 * @brief permet de générer une matrice / grille du labyrinthe selon une taille donnée
 * @param mat la grille de notre labyrtinthe
 * @param nbLigne nombre de ligne de notre grille du labyrinthe
 * @param nbColumn nombre de colonne de notre grille du labyrinthe
 */
void initMatVide (matrice2D & mat, unsigned nbLigne, unsigned nbColumn )
{

    // initialisation vide
    mat.resize(nbLigne);
    for ( unsigned i = 0; i < mat.size() ; i = i + 1)
    {
        mat[i].resize(nbColumn);
    }
}

/**
 * @brief permet de générer un labyrinthe aléatoire à partir de différent parametres
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param nbLigne nombre de ligne de notre grille du labyrinthe
 * @param nbColumn nombre de colonne de notre grille du labyrinthe
 * @param positionJoueur position du joueur sur la grille
 * @param posDrapeau position du drapeau sur la grille
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 */
void initMat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau, const parametres & params)
{

    initMatVide(mat, nbLigne, nbColumn);
    positionJoueur.abscisse = 1;
    positionJoueur.ordonnee = 1;
    genererLabyrinthe(mat, nbLigne, nbColumn, posDrapeau, params);


    positionJoueur.abscisse = nbColumn-1;
    positionJoueur.ordonnee = 0;

}


/**
 * @brief permet de regarder tout les voisins d'une position dans la grille du labyrinthe en évitant tout débordement et de voir si il y a au moins 1 qui est vide
 * @param mat la grille du jeu pour trouver les voisins
 * @param pos la position d'ou l'on part pour regarder les voisins
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @return vrai si on trouve au moins 1 Voisin sinon faux
 */
bool a2VoisinOuPlus(const matrice2D & mat,const position & pos, const parametres & params)
{
    unsigned nbrVoisin (0);
    if (pos.abscisse+1 < mat[0].size() && mat[pos.ordonnee][pos.abscisse+1] == params.symboleVide) // case à droite
        ++nbrVoisin;
    if (int(pos.abscisse)-1 > 0 && mat[pos.ordonnee][pos.abscisse-1] == params.symboleVide) // case à gauche
        ++nbrVoisin;
    if (pos.ordonnee+1 < mat.size() && mat[pos.ordonnee+1][pos.abscisse] == params.symboleVide ) // case en bas
        ++nbrVoisin;
    if (int(pos.ordonnee)-1 > 0 && mat[pos.ordonnee-1][pos.abscisse] == params.symboleVide) // case en haut
        ++nbrVoisin;
    if (nbrVoisin >= 2)
        return true;
    return false;
}

/**
 * @brief a pour but de savoir combien il y a d'espace dans la grille du labyrinthe, très utile car aucun vide ne peut être isolé dans la génération aléatoire du labyrinthe,
 *  pour les niveaux fait main l'aléatoire ne rentre pas en jeu normalement donc aucun soucis
 * @param mat la grille du labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @return la position aléatoire choisit
 */
unsigned compterLeNbrDeVideDansLabyrinthe(const matrice2D & mat, const parametres & params)
{
    unsigned compteurVide = 0;
    for (const vector<char> & cel: mat)
        for (const char & car : cel)
        {
            if (car == params.symboleVide)
            {
                compteurVide += 1; // on est censé avoir accés à toute les zones de vide d'après la génération aléatoire et pour les niveau
                //il faut éviter que du vide soit inacessible au pire on aura des portes inacessible
            }
        }

    return compteurVide;
}

/**
 * @brief permet de choisir une position aléatoire dans la grille du labyrinthe sans se soucier de débordement de tableau
 * @param mat la grille du labyrinthe
 * @return la position aléatoire choisit
 */
position choisirUnePositionAleatoireDansLeLabyrinthe(const matrice2D & mat)
{
    return position {unsigned(size_t(rand())%(mat[0].size()-1)),unsigned(size_t(rand())%(mat.size()-1))};
}

/**
 * @brief calcul avec pythagore la distance entre 2 position
 * @param p1 position 1
 * @param p2 position 2
 * @return la distance en entieur naturel entre p1 et p2
 */
double calculerDistanceEntre2Position(const position & p1, const position & p2)
{
    return sqrt(pow(double(p1.ordonnee)-double(p2.ordonnee),2)+pow(double(p1.abscisse)-double(p2.abscisse),2) );
}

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
        if (calculerDistanceEntre2Position(posTp1, posTp2) >= double(distanceMinEntreTp) && mat[posTp1.ordonnee][posTp1.abscisse] == params.symboleVide && mat[posTp2.ordonnee][posTp2.abscisse] == params.symboleVide) // faudrait check que il y ait 0 tp autours en vrai de vrai aussi des portes  car flemme d'être bloqué entre 2 porte mdr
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
 * @brief Permet de remplir une ligne de vide sans casser les bordure et enlever les joueur
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param lin le numéro de la ligne à enelever en partant de 0
 * @param mat la grille du labyrtinthe que l'on va modifier
 */
void mettreVideLigneLabyrinthe(matrice2D & mat , const unsigned & lin, const parametres & params)
{
    for (unsigned i (1); i < mat[0].size()-1 ; ++i)
    {
        if (mat[lin][i] != params.symboleJoueur && mat[lin][i] != params.symboleTeleporteur &&
            mat[lin][i] != params.symboleCle && mat[lin][i] != params.symboleDrapeau) // on sait jamais si plus tard le drapeau spawn au hasard qu'on le coupe pas
        {
            mat[lin][i] = params.symboleVide;
        }
    }
}
