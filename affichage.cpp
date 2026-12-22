/**
 * @file affichage.cpp
 * @brief tout ce qui est liée à l'affichage, aide du tp10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include "affichage.h"
#include <iostream>
#include "constantes.h"
#include "type.h"
#include <termios.h>
#include <unistd.h>
#include <algorithm>
#include "predicat.h"
#include "labyrinthe.h"

using namespace std;

/**
 * @brief Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
 * @author Alain Casali
 */
char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}



/**
 * @brief demande au terminal de ce clear pour améliorer notre affichage
 **/
void clearScreen () {
    cout << "\033[H\033[2J";
}

/**
 * @brief demande au terminal de changer la couleur de la police jusqu'a un changement ultérieur
 **/
void couleurPolice (const unsigned & coul)
{
    cout << "\033[" << coul <<"m";
}

/**
 * @brief demande au terminal de changer la couleur de fond jusqu'a un changement ultérieur
 **/
void couleurFond (const unsigned & coul) // changement des couleurs du fond sur les meme const que les changement des couleurs de la police avec le cas 0 qui doit être pris en compte
{
    if (coul == 0)
        cout << "\033[" << coul <<"m";
    else
        cout << "\033[" << coul+10 <<"m";
}

/**
 * @brief permet d'afficher une ligne de la taille que l'on veut avec le symbole que l'on veut avec plusieurs parametres <decalageAdroite prefix car*nbrCar suffix>
 * @param nbrCar le nombre de caractère à afficher
 * @param car le caractère qui va faire le principale de la ligne sémantiquement parlant
 * @param decalageAdroite une chaine de caractère positionner avec le prefix
 * @param prefix une chaine de caractère se positionant entre le decalageAdroite et le car
 * @param suffix une chaine de caractère se positionant à la fin de la ligne
 **/
void afficherLigneSymbole(const unsigned nbrCar,char car,string decalageAdroite, string prefix,string suffix)
{
    cout << decalageAdroite;
    cout << prefix;

    for (unsigned i (0); i < nbrCar; ++i)
        cout << car;
    cout << suffix;
}

/**
 * @brief affichage de la matrice du jeu et gestion du brouillard de guerre en fonction de la posduJoueur et de son rayon
 * @param mat la grille du jeu avec le joueur et le drapeau les murs et autres/ le labyrinthe
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param rayonBrouillardDeGuerre le rayon auquel on peut voir qui est géré dans le jeu directement ça fait un rond autours du joueur
 * @param posJoueur avec le rayonBrouillardDeGuerre et la position du joueur on va pouvoir comparer les 2 et afficher les élements seulement à une certaines distance du joueur
 **/
void afficheMatrice2D (const matrice2D & mat, const parametres & params,const unsigned rayonBrouillardDeGuerre, const position & posJoueur, const position & posJoueur2)
{
    afficherLigneSymbole(mat[0].size(),'-', "                      ","|","|");
    cout << endl;

    for (unsigned i (0); i < mat.size(); i = i + 1)
    {
        afficherLigneSymbole(0,' ', "                      ","","");
        cout << '|';
        for (unsigned j (0); j < mat[i].size(); j = j + 1)
        {
            couleurFond(kBlanc);

            if (mat[i][j] == params.symboleMur)
                couleurPolice(params.couleurMur);
            else if (mat[i][j] == params.symboleJoueur || ( (posJoueur.abscisse == j && posJoueur.ordonnee == i) || ( posJoueur2.abscisse == j && posJoueur2.ordonnee == i ) ) ) // faudrait look la position plutôt
            {
                couleurFond(kVert);
                couleurPolice(params.couleurJoueur);
            }
            else if (mat[i][j] == params.symboleDrapeau)
                couleurPolice(params.couleurDrapeau);
            else if (mat[i][j] == params.symbolePorte)
                couleurPolice(params.couleurPorte);
            else if (mat[i][j] == params.symboleCle)
                couleurPolice(params.couleurCle);
            else if (mat[i][j] == params.symboleBonus)
                couleurPolice(kJaune);
            position posCel {j,i};
            //cout <<  calculerDistanceEntre2Position(posJoueur,posCel) << endl;
            if ( calculerDistanceEntre2Position(posJoueur,posCel) <= double(rayonBrouillardDeGuerre)  ||
                (( (posJoueur2.abscisse != 0 || posJoueur2.ordonnee != 0) && calculerDistanceEntre2Position(posJoueur2,posCel) <= double(rayonBrouillardDeGuerre) ))  )
                cout << mat[i][j];
            else
            {
                couleurPolice(kReset);
                couleurFond(kBlanc);
                cout << '@';
            }
            couleurPolice(kReset);
            couleurFond(kBlanc);
        }
        cout << '|' << endl;
    }
    afficherLigneSymbole(mat[0].size(),'-', "                      ","|","|");
    cout << endl;
}

/**
 * @brief permet d'afficher de manière modulaire et stylé du texte pour faire des zones de texte ou des boutons
 * @param Ktext le texte qui va être affiché dans la box
 * @param KbordureW la bordure en épaisseur, donc combien de caractère de chaque coté de Ktext la largeur totale est donc *2+Ktext.size(), + 2 avec les bordures délimitantes en | ou -
 * @param KbordureH la bordure en hauteur, donc combien de caractère de chaque coté de Ktext la hauteur totale est donc *2+Ktext.size(), + 2 avec les bordures délimitantes en | ou -
 * @param KcoulPolice la couleur du mot Ktext au centre de la box
 * @param KcoulFond la couleur du fond de la box et du mot Ktext mais pas des bordures délimitantes en | ou -
 **/
void afficherDansUneBox(const string Ktext, const unsigned KbordureW,const unsigned KbordureH, const unsigned KcoulPolice, const unsigned KcoulFond)
{
    for (unsigned i (0); i < 1+2+KbordureH*2; ++i)
    {

        cout << '|';
        couleurPolice(KcoulPolice);
        couleurFond(KcoulFond);
        if (i == (1+2+KbordureH*2)/2)
        {
            for (unsigned j (0); j < KbordureW*2; ++j)
                if (j==KbordureW)
                    cout << Ktext << ' ';
                else
                    cout << ' ';
        }
        else
        {
            for (unsigned j (0); j < Ktext.size()+KbordureW*2; ++j)
                if (i == 0 || i == 2+KbordureH*2)
                {
                    couleurFond(kBlanc);
                    couleurPolice(kNoir);
                    cout << '-';
                    couleurPolice(KcoulPolice);
                    couleurFond(KcoulFond);
                }
                else
                    cout << ' ';
        }
        couleurFond(kBlanc);
        couleurPolice(kNoir);
        cout << '|' << endl;

    }


}

/**
 * @brief permet d'afficher de manière modulaire et stylé du texte pour faire des si on veut une ou plus zones de texte et boutons les un après les autres (compliqué d'avoir ce résultat sur un terminal pour ça que la fonction est interminable )
 * @param VecKtext les textes qui vont être affichés dans les centre des boxs dans l'ordre (0 accent dans VecKtext)
 * @param VecKbordureW les bordures en épaisseurs, donc combien de caractère de chaque coté des Ktext, la largeur totale de chaque box est donc *2+Ktext.size(), + 2 avec les bordures délimitantes en | ou -
 * @param VecKbordureH les bordures en largeurs, donc combien de caractère de chaque coté des Ktext, la hauteur totale de chaque box est donc *2+Ktext.size(), + 2 avec les bordures délimitantes en | ou -
 * @param VecKcoulPolice les couleur des mots Ktext au centre de la box dans l'ordre
 * @param VecKcoulFond les couleurs des fonds de chaque box et des mots Ktext mais pas des bordures délimitantes en | ou -
 * @bug factoriser tt ça
 **/
void afficherPlusieursBoxCoteACote(const vector<string> VecKtext,  vector<unsigned> VecKbordureW, vector<unsigned> VecKbordureH,
                                          const vector<unsigned> VecKcoulPolice, const vector<unsigned> VecKcoulFond,const string decalageAdroit)
{
    // trouver la plus grande borderH (0 accent dans VecKtext)
    vector<unsigned> VecTmp = VecKbordureH;
    sort(VecTmp.begin(),VecTmp.end(), compare2unsigned);
    unsigned KbordureHMax = VecTmp[0];

    for (unsigned i (0); i < 1+2+KbordureHMax*2; ++i)
    {
        cout << decalageAdroit;
        for (unsigned k (0); k < VecKtext.size(); ++k)
        {
            couleurPolice(kNoir);
            couleurFond(kBlanc);

            unsigned BordureMaxCoteACote;
            if ((k>0) && (VecKbordureH[k] < VecKbordureH[k-1]))
                BordureMaxCoteACote = VecKbordureH[k-1];
            else
                BordureMaxCoteACote = VecKbordureH[k];
            if (i >= (1+KbordureHMax)-(BordureMaxCoteACote)-1 && i <= (1+KbordureHMax)+(BordureMaxCoteACote)+1)
                cout << '|';
            else
                cout << ' ';

            if (i == (1+KbordureHMax))
            {
                couleurPolice(VecKcoulPolice[k]);
                for (unsigned j (0); j < VecKbordureW[k]*2+1; ++j)
                    if (j==VecKbordureW[k])
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << VecKtext[k];
                        /* // truc bizarre avec les accent qui compte pour plus de 1 caratere dans size je crois je laisse au cas ou on veut des accents
                        if (k == 0 || k == VecKtext.size()-1)
                        {
                            couleurFond(VecKcoulFond[k]);
                            cout << ' ';
                        }
                        */
                    }
                    else
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << ' ';
                        couleurFond(kBlanc);
                    }
            }
            else if (i >= (1+KbordureHMax)-(VecKbordureH[k])-1 && i <= (1+KbordureHMax)+(VecKbordureH[k])+1)
            {
                for (unsigned j (0); j < VecKtext[k].size()+VecKbordureW[k]*2; ++j)
                    if (i == (1+KbordureHMax)-(VecKbordureH[k])-1 || i == (1+KbordureHMax)+(VecKbordureH[k])+1)
                    {
                        couleurFond(kBlanc);
                        cout << '-';
                    }
                    else
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << ' ';
                    }
            }
            else
                for (unsigned j (0); j < VecKtext[k].size()+VecKbordureW[k]*2; ++j)
                    cout << ' ';
        }
        couleurPolice(kNoir);
        couleurFond(kBlanc);

        if (i >= (1+KbordureHMax)-(VecKbordureH[VecKtext.size()-1])-1 && i <= (1+KbordureHMax)+(VecKbordureH[VecKtext.size()-1])+1)
            cout << "|" << endl;
        else
            cout << ' ' << endl;
    }
}

/**
 * @brief affiche UI dont le nom du niveau actuel et les informations nécessaire en jeu (ou debug)
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur position du joueur sur la grille
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param estJour permet de savoir si il fait jour ou pas vrai si oui faux sinon
 * @param rayonBrouillardDeGuerre la taille de vision autours du joueur qui change ici en fonction de jour nuit
 * @param nbrCle le nombbre de cle détenu par le joueur pour pouvoir lui afficher
 */
void afficherUiEtLabyrinthe(const matrice2D & mat,const position & joueur,const ushort & nbCoups, const string niveau,
                            const parametres & params, const unsigned rayonBrouillardDeGuerre, const bool & estJour, const unsigned & nbrCle,
                            const position & posJoueur2,const ushort & nbCoups2, const unsigned & nbrCle2 )
{
    cout << "niveau : " << niveau << endl;
    afficheMatrice2D(mat, params, rayonBrouillardDeGuerre, joueur, posJoueur2);
    cout << "nb coup: " << nbCoups << endl;
    //cout << "compteurJourNuit :" << compteurCoup << endl;
    cout << "nbr cle: " << nbrCle << endl;
    if (posJoueur2.ordonnee != 0 || posJoueur2.abscisse != 0) // ça veut dire que on est en mode 2 joueur
    {
        cout << "nb coup2: " << nbCoups2 << endl;
        cout << "nbr cle2: " << nbrCle2 << endl;
    }
    cout << "est Jour: " << estJour << endl;



}

