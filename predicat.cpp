/**
 * @file predicat.cpp
 * @brief tout les prédicats estQlqchose qui peuvent être utile dans plusieur fichié
 * @author Ransac Arthur
 * @date 2026-12-14
 */

#include "predicat.h"
#include <iostream>
#include <string>

using namespace std;


/**
 * @brief dans un fichier yaml de type str: ? va permettre de verifier tout seul si le str est le bon et que le : est bien présent avec prévention maximal des crashs
 * @param strCheck une string qui va devoirs être la même que celle avant le : dans le fichier yaml
 * @param ligneCourante en général une ligne récupérée d'un fichier yaml avec getline(ifs, ligneCourante) sous forme str: ?
 * @return vrai si la ligne est considéré comme corrompu, donc le check n'est pas possible ou faux false si tout va bien
 */
bool estCorrompu(const string strCheck,string & ligneCourante)
{
    string ligne = ligneCourante;
    size_t pos2point = ligne.find(':'); // pos ':'
    if (pos2point > strCheck.size()+2)
        return true; // si on a pas de ':' dans la ligne au bon spot (indulgent) voir aucun ':'
    ligne.resize(pos2point);
    if (ligne != strCheck)
    {
        return true;
    }
    return false;
}

/**
 * @brief utilisé dans labyrinth pour générer le labyrinthe aléatoirement
 * @author Alain Casali
 */
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes) {
    return (ordonnee > 0 && (ordonnee < static_cast<int>(nbLignes) - 1) &&
            abscisse > 0 && (abscisse < static_cast<int>(nbColonnes)- 1));
}

/**
 * @brief permet la comparaison de 2 postion pour savoir si elle son égal
 * @param p1 position 1
 * @param p2 position 2
 * @return vrai si p1 est p2 sont ont les mêmes abscisse et ordonée faux sinon
 */
bool operator==(const position & p1, const position & p2)
{
    return p1.abscisse==p2.abscisse && p1.ordonnee==p2.ordonnee;
}

/**
 * @brief permet une extension de la fonction isdigit qui fonctionne que sur les char pour fonctionner sur les strings
 * @param ligne une string que l'on ne modifie pas pour vérifier si c'est bien que des chiffres
 * @return vrai si il y a que des chiffres et faux sinon
 */
bool isStringDigit(const string & ligne)
{
    for (char car : ligne)
    {
        if (!isdigit(car)) // peut être voir si des + ou moins au début marche aussi si besoin,  on prend tt façon pas les float ici
            return false;
    }
    return true;
}

bool operator<(const position & p1, const position & p2) // il faut que map puisse trier les différents element pour faire de la recherche et tt https://en.cppreference.com/cpp/concepts/strict_weak_order#1
{
    if (p1.abscisse != p2.abscisse)
        return p1.abscisse < p2.abscisse;
    return p1.ordonnee < p2.ordonnee;
}

/**
 * @brief permet l'utilisation du trie <sort> pour pouvoir comparer 2 entier naturel (pas utiliser)
 * @param u1 le permier entier naturel
 * @param u2 le deuxième entier naturel
 * @return vrai si u1 est supérieur à u2
 **/
bool compare2unsigned(const unsigned u1, const unsigned u2)
{
    return u1 > u2;
}

/**
 * @brief fonction pour permettre le trie avec sort
 * @param s1 premier score
 * @param s2 second score
 * @return vrai si le nbCoup du score s1 et inférieur au nbCoup du score s2
 */
bool comparePourTrieNbCoup(score s1, score s2)
{
    return s1.nbCoups < s2.nbCoups;
}
