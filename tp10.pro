TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        chargement_fichier.cpp \
        chemin.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        menu_principal.cpp \
        predicat.cpp \
        scores.cpp \
        objet.cpp

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

HEADERS += \
    affichage.h \
    chargement_fichier.h \
    chemin.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    menu_principal.h \
    predicat.h \
    scores.h \
    type.h \
    objet.h
