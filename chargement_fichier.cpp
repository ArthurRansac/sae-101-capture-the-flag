/**
 * @file scores.cpp
 * @brief contient les fonctions permettant de charger la config des parametre depuis un fichier yaml et charger des niveau depuis un fichier yaml et le chargement des scores
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include "chargement_fichier.h"
#include "type.h"
#include "constantes.h"
#include <fstream>
#include <iostream>
#include "predicat.h"
#include "labyrinthe.h"

using namespace std;

/**
 * @brief permet crée une map / dictionnaire cle: valeur depuis un fichier config.yaml
 * @param nomFichier le nom du fichier config en .yaml avec le format 'cle: valeur' par ligne dedans
 * @param configDefaut est une config par défaut sur laquelle on va se baser et modifier dedans si la cle existe déjà ou ajouté sinon
 * @return on renvoie notre nouveau dictionnaire avec tout notre config pour être utilisé notamment dans le initParams
 */
map<string, char> chargerConfigYAML (const string & nomFichier,
                                    const map<string, char> & configDefaut)
{

    map<string, char> configResult = configDefaut; // semble bien créer une copie
    ifstream ifs;
    ifs.open(nomFichier);

    if (!ifs.is_open())
    {
        cout << "erreur le fichier existe pas" << endl;
        return configResult;
    }

    for ( ;!ifs.eof() ;)
    {

        string line;
        getline(ifs, line);
        // partie pour séparer cle valeur
        if (!ifs.eof())
        {
            string cle;
            char valeur;
            for (const char c : line)
                cle += c;
            // sachant que valeur est un char
            if (cle.size()>=3)
            {
                cle.resize(cle.size()-3);
                valeur = char(line[line.size()-1]);
                configResult[cle] = valeur;
            }
        }
    }

    ifs.close();
    return configResult;
}

/**
 * @brief va récupérer notre config par défaut dans un fichier .yaml et va modifier params avec les changements spécifiés
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param nomFichierConfig  le nom du fichier config en .yaml transféré à la fonction chargerConfigYAML
 */
void initParams (parametres & params, const string & nomFichierConfig)
{
    map <string, char> config;
    config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);

    params.toucheHaut = config["toucheHaut"];
    params.toucheBas = config["toucheBas"];
    params.toucheGauche = config["toucheGauche"];
    params.toucheDroite = config["toucheDroite"];
    params.symboleJoueur = config["symboleJoueur"];
    params.symboleDrapeau = config["symboleDrapeau"];
    params.toucheSelect = config["toucheSelect"];
    params.symboleCle = config["symboleCle"];
    params.symbolePorte = config["symbolePorte"];
}

/**
 * @brief permet de récupérer une position dans un fichier yaml avec la notation abscisse: 123  tout en gérant les erreurs potentiels
 *                                                                               ordonnee: 123
 * @param pos une position qui va recevoir les élements
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @return vrai si l'extraction de la position fonctionne faut sinon
 */
bool recupUnePosition(position & pos,ifstream & ifs)
{

    // on peut pas utiliser recupUnsignedNbrDepuisLigne car il prend un ifs pour récup la prochaine ligne donc pas compatible
    recupUnsignedNbrDepuisLigne(pos.ordonnee, ifs, "  ordonnee");

    recupUnsignedNbrDepuisLigne(pos.abscisse, ifs, "  abscisse");

    return true;
}

/**
 * @brief permet de récupérer un nombre entier naturel sur la prochaine ligne avec vérification du prefix mais pas du type prefix: 123 avec le bon nombre d'espace
 * @param n une référence de la variable qui va recevoir l'entier naturel récupéré
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @param prefix une string pour comparer la première partie de la ligne du fichier yaml pour éviter des erreurs
 * @return vrai si l'extraction du nombre entier fonctionne faut sinon
 */
bool recupUnsignedNbrDepuisLigne(unsigned & n,ifstream & ifs, const string prefix)
{
    string ligne;
    getline(ifs, ligne);
    // vérification
    if (estCorrompu(prefix, ligne))
        return false;
    // pas de prblm si jamais il y a pas de : car estCorrompu s'en occupe ^^
    if  (ligne.find(':')+2 >= ligne.size()) // dans ce cas on risque un débordement de tableau
        return false;
    ligne = ligne.substr(ligne.find(':')+2);
    if (!isStringDigit(ligne))
        return false;
    int tmp = stoi(ligne);
    if (tmp < 0)
        return false;
    n = unsigned(tmp);

    return true;
}

/**
 * @brief on remplit la matrice en évitant tout débordement mais sans return false si jamais on a des lignes pas de la bonne taille
    dans ce cas la on remplit la ligne de vide pour garder la labyrinthe jouable et de bonne taille
    on s'arrete si jamais c'est la fin du fichier
 * @param nbrL le nombre de ligne de la grille donné dans plus tôt dans le fichier
 * @param nbrL le nombre de colonne de la grille donné dans plus tôt dans le fichier
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @param mat la matrice qui a déjà les bone dimension
 * @param params la config récupérer depuis config.yaml pour pouvoir récupérer les symboles associés au mur et au vide (plus tard ennemi et autre)
 * @return vrai si on a réussi à écrire chaque le bon nombre de ligne sinon faux
 */
bool rempliMat(const unsigned nbrL, const unsigned nbrC,ifstream & ifs, matrice2D & mat, const parametres & params)
{
    string ligne;
    getline(ifs, ligne);
    unsigned i (0);
    for (; (i < nbrL && !ifs.eof() && ligne.size() == nbrC+2) ; ++i ) // +2 car on substr après pour éviter faire plusieurs fois
    {
        //cout << i << ligne << endl;
        ligne = ligne.substr(2);
        for (unsigned j (0) ; j < nbrC ; ++j)
        {
            if (ligne[j] == '#')
                mat[i][j] = params.symboleMur;
            else  // on prend en compte tt le reste comme vide on va pas faire une erreur pour ça
                mat[i][j] = params.symboleVide;
        }
        getline(ifs, ligne);
    }
    if (i != nbrL)  // si on arrive à la fin de la boucle c'est que tt va bien
    {
        cout << "le fichier est corrompu" << endl;
        return false;
    }
    return true;
}

/**
 * @brief     va initialiser si on a les bon nom (ex: si <JOueur> au lieu de <joueur:> on accepte pas).
 *            les bon espacement avant et après le ':' qui est le caratere de séparation, et bon type (évite pas trop les négatif)
 *            il faut garder l'ordre sans sauter de ligne : // fait trop de truc aussi
 *       nbLignes: 7
 *       nbColonnes: 11
 *       joueur:
 *         ordonnee: 1
 *         abscisse: 1
 *       drapeau:
 *         ordonnee: 5
 *         abscisse: 9
*        nbClePorte: 0
 *       grille:
 *         ...
 *
 * @param nomFichier le nombre de ligne de la grille donné dans plus tôt dans le fichier
 * @param mat la grille du jeu qui va être initialisé et rempli depuis le fichier niveauX.yaml
 * @param posJoueur la position du joueur qui va être modifié avec le fichier niveauX.yaml
 * @param posDrapeau la position du drapeau qui va être modifié avec le fichier niveauX.yaml
 * @param params la config récupérer depuis config.yaml pour pouvoir la transférer à différentes fonctions qui en on besoin
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 */
bool initJeuFichier (const string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    const parametres & params,
                    Teleporteurs & mapTp)
{
    ifstream ifs;
    ifs.open(nomFichier);
    if (!ifs.is_open())
    {
        cout << "le fichier existe pas " << endl;
        return false;
    }

    string ligneCourante;
    // recup les info de la taille de la grille
    // nbr ligne
    unsigned nbrL;
    unsigned nbrC;
    if (!recupInfoTailleGrille(nbrL,nbrC,ifs)) return false;

    // recup la position du joueur et drapeau
    if (!recupPositionJoueurDrapeau(posJoueur,posDrapeau, ifs)) return false;

    // recup la position des couple cle porte
    vector<position> vecCle;
    vector<position> vecPorte;
    if (!recupPositionDesCouplesClePorte(vecCle,vecPorte,ifs)) return false;

    // recup la position des couples de teleporteurs
    if (!recupLesCoupleTeleporteur(mapTp,ifs)) return false;

    // recup la position des bonus
    vector<position> vecBonus;
    if (!recupLesPositionBonus(vecBonus, ifs)) return false;

    // grille chargement
    if (!recupLaGrille(mat,ifs,nbrC,nbrL,params)) return false;



    // après avoir rempli la matrice
    // placement du joueur et drapeau
    placerUnElementDansMat(mat, posJoueur, params.symboleJoueur);
    placerUnElementDansMat(mat, posDrapeau, params.symboleDrapeau);


    // placement cle et porte
    for (unsigned i (0); i < vecCle.size(); ++i)
    {
        placerUnElementDansMat(mat, vecCle[i], params.symboleCle);
        placerUnElementDansMat(mat, vecPorte[i], params.symbolePorte);
    }

    // placement teleporteurs
    for (const pair<const position,position> & val : mapTp) // const sinon warning car on change pas la cle je suppose
    {
        placerUnElementDansMat(mat,val.first, params.symboleTeleporteur);
        placerUnElementDansMat(mat,val.second, params.symboleTeleporteur);
    }

    // placement bonus
    for (unsigned i (0); i < vecBonus.size(); ++i)
    {
        placerUnElementDansMat(mat,vecBonus[i],params.symboleBonus);
    }

    ifs.close();

    return true;
}

/**
 * @brief récupéré la taille de la grille ligne colonne depuis un fichier yaml nbLignes: X
 *                                                                             nbColonnes: Y
 * @param nbrL le nombre de ligne de la grille
 * @param nbrC le nombre de colonne de la grille
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @return vrai si tout va bien lors de la récupération et faux sinon
 */
bool recupInfoTailleGrille(unsigned & nbrL, unsigned & nbrC, ifstream & ifs)
{
    if (!recupUnsignedNbrDepuisLigne(nbrL, ifs , "nbLignes"))
        return false;

    // nbr colonnes

    if (!recupUnsignedNbrDepuisLigne(nbrC, ifs , "nbColonnes"))
        return false;
    return true;
}

/**
 * @brief permet de récupérer la position de joueur et drapeau depuis un fichier yaml
 * @param posJoueur la position du joueur qui va être modifié avec le fichier niveauX.yaml
 * @param posDrapeau la position du drapeau qui va être modifié avec le fichier niveauX.yaml
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @return vrai si tout va bien lors de la récupération et faux sinon
*/
bool recupPositionJoueurDrapeau(position & posJoueur, position & posDrapeau, ifstream & ifs)
{
    string ligneCourante; // peut être redéfini plutôt que donner en parametre , porté des variables ok
    // joueur
    getline(ifs, ligneCourante);
    if (estCorrompu("joueur", ligneCourante) || !recupUnePosition(posJoueur, ifs))
        return false;

    // drapeau
    getline(ifs, ligneCourante);
    if (estCorrompu("drapeau", ligneCourante) || !recupUnePosition(posDrapeau, ifs))
        return false;
    return true;
}

/**
 * @brief permet de récupérer la position de chaque  couple cle porte dans une liste pour pouvoir les ajouter tous à la grille du labyrinthe plus tard
 * @param vecCle la liste des cles qui va être rempli
 * @param vecPorte la liste des portes qui va être rempli
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @return vrai si tout va bien lors de la récupération et faux sinon
*/
bool recupPositionDesCouplesClePorte(vector<position> & vecCle, vector<position> & vecPorte, ifstream & ifs)
{
    string ligneCourante; // peut être redéfini plutôt que donner en parametre , porté des variables ok
    unsigned nbrClePorte;
    if (!recupUnsignedNbrDepuisLigne(nbrClePorte, ifs , "nbClePorte"))
        return false;
    vecCle.resize(nbrClePorte);
    vecPorte.resize(nbrClePorte);

    // cle
    for (unsigned i (0); i < nbrClePorte; ++i)
    {
        getline(ifs, ligneCourante);
        if (estCorrompu("cle", ligneCourante) || !recupUnePosition(vecCle[i], ifs))
            return false;
    }

    // porte
    for (unsigned i (0); i < nbrClePorte; ++i)
    {
        getline(ifs, ligneCourante);
        if (estCorrompu("porte", ligneCourante) || !recupUnePosition(vecPorte[i], ifs))
            return false;
    }
    return true;
}

/**
 * @brief permet de récupérer la position de chaque  couple de téléporteur et les mettre dans notre map gérant les Téléporteur, et les ajouter tous à la grille du labyrinthe plus tard
 * @param mapTp une map avec de couple de position permettant de gérer les téléporteur de la meilleur manière avec chaque couple qui a tp1 -> tp2 et tp2 -> tp1
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @return vrai si tout va bien lors de la récupération et faux sinon
*/
bool recupLesCoupleTeleporteur(Teleporteurs & mapTp, ifstream & ifs)
{
    string ligneCourante;  // peut être redéfini plutôt que donner en parametre , porté des variables ok
    // nbrTeleporteur
    unsigned nbrCoupleTeleporteur; // donc si on en a 4 ça fait 2 car c'est que par 2
    if (!recupUnsignedNbrDepuisLigne(nbrCoupleTeleporteur, ifs , "nbTeleporteur"))
        return false;


    // teleporteur
    for (unsigned i (0); i < nbrCoupleTeleporteur; ++i)
    {
        // 1
        position tp1;
        position tp2;
        getline(ifs, ligneCourante);
        if (estCorrompu("tp1", ligneCourante) || !recupUnePosition(tp1, ifs))
            return false;
        getline(ifs, ligneCourante);
        if (estCorrompu("tp2", ligneCourante) || !recupUnePosition(tp2, ifs))
            return false;
        mapTp[tp1] = tp2;
        mapTp[tp2] = tp1;
    }
    return true;
}

/**
 * @brief permet de récupérer la grille du fichier yaml et de la stocker dans mat
 * @param mat la grille du jeu qui va être initialisé et rempli depuis le fichier niveauX.yaml
 * @param params la config récupérer depuis config.yaml pour pouvoir la transférer à différentes fonctions qui en on besoin
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @param nbrL le nombre de ligne de la grille
 * @param nbrC le nombre de colonne de la grille
 * @param ifs le lecteur du fichier pour pouvoir transféré à recupUnsignedNbrDepuisLigne
 * @return vrai si tout va bien lors de la récupération et faux sinon
 */
bool recupLaGrille(matrice2D & mat, ifstream & ifs, const unsigned & nbrC, const unsigned & nbrL, const parametres & params)
{
    string ligneCourante;// peut être redéfini plutôt que donner en parametre , porté des variables ok
    getline(ifs, ligneCourante);
    if (estCorrompu("grille", ligneCourante))
        return false;
    initMatVide(mat,nbrL,nbrC);
    if (!rempliMat(nbrL, nbrC, ifs, mat,  params))
        return false;
    return true;
}

bool recupLesPositionBonus(vector<position> & vecBonus, ifstream & ifs)
{
    string ligneCourante; // peut être redéfini plutôt que donner en parametre , porté des variables ok
    unsigned nbrBonus;
    if (!recupUnsignedNbrDepuisLigne(nbrBonus, ifs , "nbBonus"))
        return false;
    vecBonus.resize(nbrBonus);

    for (unsigned i (0); i < nbrBonus; ++i)
    {
        getline(ifs, ligneCourante);
        if (estCorrompu("bonus", ligneCourante) || !recupUnePosition(vecBonus[i], ifs))
            return false;
    }
    return true;
}

/**
 * @brief le chargement des scores vérifie plein d'erreur et récupère
 *  le plus de scores valide possible sans s'arréter à la première erreur
 * @param nomFichier le nom du fichier yaml qui contient le classement
 * @return la liste de tout les scores valide récupérés dans le fichier qui
 */
vector<score> chargerScores (const string & nomFichier)
{

    ifstream ifs;
    ifs.open(nomFichier);
    vector<score> VecScore;

    if (!ifs.is_open())
        return VecScore;

    string ligneCourante;

    // verif first line
    getline(ifs, ligneCourante);
    if (estCorrompu("scores", ligneCourante))
    {
        cout << "fichier corompu aucun score lu" << endl;
        return VecScore;
    }


    for (getline(ifs, ligneCourante) ;!ifs.eof(); getline(ifs, ligneCourante))
    {
        // pseudo
        if ( estCorrompu("  - pseudo", ligneCourante) || ligneCourante.find(':')+2 >= ligneCourante.size()) continue;
        string pseudo = ligneCourante.substr(ligneCourante.find(':')+2); // est corrompu vérifie le : donc pas de soucis ptetre débordement de tableau

        // nbCoup
        unsigned nbCoup;
        if (!recupUnsignedNbrDepuisLigne(nbCoup, ifs, "    nbCoups")) continue;

        // niveau
        getline(ifs, ligneCourante);
        if ( ifs.eof() || estCorrompu("    niveau", ligneCourante) || ligneCourante.find(':')+2 >= ligneCourante.size()) continue;
        string niveau = ligneCourante.substr(ligneCourante.find(':')+2);

        VecScore.push_back(score{pseudo,nbCoup,niveau});

    }

    ifs.close();

    return VecScore;
}

/**
 * @brief permet d'afficher le contenue d'un fichier ligne par ligne
 * @param nomFichier le nom du fichier à lire
 */
void lireEtAfficherUnFichier(const string & nomFichier)
{
    ifstream ifs;
    ifs.open(nomFichier);
    if (!ifs.is_open())
    {
        cout << "le fichier est vide" << endl;
        return; // on lit aucune règle
    }

    for (;!ifs.eof();)
    {
        string ligneCourante;
        getline(ifs,ligneCourante);
        cout << ligneCourante << endl;
    }
    ifs.close();
}
