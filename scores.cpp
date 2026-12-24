/**
 * @file scores.cpp
 * @brief gestion des scores persistant à l'aide du tp13
 * @author Ransac Arthur
 * @date 2026-12-13
 */

#include "scores.h"
#include <fstream> // lecture de fichier
#include <iostream>
//#include "labyrinthe.h" // pour utiliser les certaines fonction de chargement et lecture de fichier yaml
                        // qui peuvent fonctionner pour le chargement des scores
#include "affichage.h"
#include <algorithm> // sort
#include "predicat.h"

using namespace std;

/**
 * @brief permet de rajouter un score à la fin d'une liste de score
 * @param listeScores la liste des scores provenant de chargerScores
 * @param nouveauScore un objet de type score qui va être ajouté à la listeScores
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore)
{
    listeScores.push_back(nouveauScore);
}

/**
 * @brief sauvegarde dans le fichier scores.yaml au bon format une liste de scores
 * @param nomFichier le nom du fichier yaml qui contient le classement
 * @param listeScores la liste des scores provenant de chargerScores et modifié par ajouterScore à la fin d'une partie
 * @param nouveauScore un objet de type score qui va être ajouté à la listeScores
 * @return vrai si la sauvegarde fonctionne et faux sinon
 */
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores)
{

    ofstream ofs;
    ofs.open(nomFichier);
    if (!ofs.is_open())
    {
        cout << "le fichier n'existe pas" << endl;
        return false;
    }

    ofs << "scores:" << endl;
    for (const score & cel : listeScores)
    {
        ofs << "  - pseudo: " << cel.pseudo << endl;
        ofs << "    nbCoups: " << cel.nbCoups << endl;
        ofs << "    niveau: " << cel.niveau << endl;
    }

    ofs.close();
    return true;

}



/**
 * @brief va trier dans l'ordre croissant la liste de score puis la réduire à une taille de 10
 * @param listeScores la liste des scores provenant de chargerScores et modifié par ajouterScore à la fin d'une partie
 */
void triListeScore(vector<score> & listeScores)
{
    sort(listeScores.begin(), listeScores.end(), comparePourTrieNbCoup);
    if (listeScores.size() > 10)
        listeScores.resize(10); // demandé tp13 à voir
}

/**
 * @brief permet en fonction d'un choix entre les différents attributs de score de le récupérer et de le passer sous forme de string si il le faut
 * @param choixParam une string qui permet de différencier qu'elle attributs on veut dans la struct score <pseudo>,<nbCoups>,<niveau>
 * @param index l'index dans la listeScores pour récupérer le bon élement de 0 à listeScores.size()-1
 * @param listeScores la liste des scores provenant de chargerScores et modifié par ajouterScore à la fin d'une partie
 * @return une string qui est la valeurs du score.choixPram
 */
string recupStringDepuisScore(const string & choixParam, const unsigned index, const vector<score> & listeScores)
{
    if (choixParam == "Pseudo: ")
        return listeScores[index-1].pseudo;
    if(choixParam == "NbCoup: ")
        return to_string(listeScores[index-1].nbCoups);
    if (choixParam == "Niveau: ")
        return listeScores[index-1].niveau;
    else
        return "Pseudo: "; // on sait jamais que ça crash pas le prgm
}

/**
 * @brief permet d'afficher une ligne du classement en fonction d'un choix d'un des attributs de score
 * @param choixParam une string qui permet de différencier qu'elle attributs on veut dans la struct score <pseudo>,<nbCoups>,<niveau>
 * @param listeScores la liste des scores provenant de chargerScores et modifié par ajouterScore à la fin d'une partie
 */
void afficherLigneDepuisScore(const string & choixParam, const vector<score> & listeScores)
{
    // affichage ligne nbCoups
    vector<string> Text (listeScores.size()+1);
    Text[0] = choixParam;
    vector<unsigned> borduresW (11,2);
    borduresW.resize(listeScores.size()+1);
    vector<unsigned> borduresH (11,1);
    borduresH.resize(listeScores.size()+1);
    vector<unsigned> couleursFond {kMagenta,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc};
    couleursFond.resize(listeScores.size()+1);
    vector<unsigned> couleursPolice (11,kNoir);
    couleursPolice.resize(listeScores.size()+1);
    for (unsigned i (1); i<Text.size(); ++i)
    {
        string TmpVar = recupStringDepuisScore(choixParam,i,listeScores);
        if (TmpVar.size()%2==0) // on rend impaire c plus simple
            TmpVar+=" ";
        if (TmpVar.size() > kTailleMaxDuPseudo)
            TmpVar.resize(kTailleMaxDuPseudo); // toncature du pseudo
        Text[i] = TmpVar;
        borduresW[i] = (kTailleMaxDuPseudo-TmpVar.size())/2; // taille pseudo fonctionne tjr car c'est la taille des boxs en gros
    }
    afficherPlusieursBoxCoteACote(Text,borduresW,borduresH,couleursPolice,couleursFond);
}


/**
 * @brief fonction ayant pour but d'afficher un top 10 des score dans un tableau et avec des couleurs peut avoir des prblm si on met des signes louche dans le pseudo genre
 * @param listeScores pour récupérer les scores des 10 premiers joueurs
 */
void afficherTop10 (const vector<score> & listeScores)
{
    clearScreen();
    // faut trouver les meilleurs doit afficher proprement
    {
        //cout << listeScores.size() << endl; // bug si listeScore.size() = 0
        // affichage la ligne des rangs
        vector<string> rangsTexte (listeScores.size());
        vector<unsigned> couleursFond {kJaune,kCyan,kMagenta,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc,kBlanc};
        couleursFond.resize(listeScores.size());
        vector<unsigned> borduresW (10,5);
        borduresW.resize(listeScores.size());
        vector<unsigned> borduresH (10,1);
        borduresH.resize(listeScores.size());
        vector<unsigned> couleursPolice (10,kNoir);
        couleursPolice.resize(listeScores.size());

        for (unsigned i (0);i<rangsTexte.size();++i)
        {
            string rang;
            string stri = to_string(i+1);
            if (i == 0)
                rang = stri+"er";
            else
                rang = stri+"em";
            rangsTexte[i] = rang;
        }
        afficherPlusieursBoxCoteACote(rangsTexte,borduresW,borduresH,couleursPolice,couleursFond, "             ");
    }

    afficherLigneDepuisScore("Pseudo: ",listeScores);
    afficherLigneDepuisScore("NbCoup: ",listeScores);
    afficherLigneDepuisScore("Niveau: ",listeScores);

}



