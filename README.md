# Gym-App

Interface de **gestion des entraîneurs** d'une salle de sport, conçue avec Glade en C / GTK+ 2.

## État du projet

L'interface est décrite dans `project1/test1.glade`. La logique n'est pas encore implémentée :

- `src/interface.c` et `src/callbacks.c` ne contiennent pas encore le code des fenêtres ni des actions ;
- `src/main.c` initialise GTK mais n'affiche aucune fenêtre.

## Écrans prévus

| Onglet | Contenu |
|---|---|
| Ajouter | Formulaire : nom, prénom, date de naissance, téléphone, adresse / code postal, e-mail, spécialité, sexe |
| Modifier | Recherche par nom ou e-mail, chargement puis mise à jour |
| Supprimer | Suppression avec fenêtre de confirmation |
| Rechercher | Recherche d'entraîneurs |

## Structure

```
project1/
├── src/           code C
├── po/            traductions
├── test1.glade    interface graphique
└── configure.in, Makefile.am, autogen.sh   compilation
```

## Compilation (Linux)

Prérequis : `gcc`, `make`, `autoconf`, `automake`, GLib et les fichiers de développement GTK+ 2.

```bash
cd project1
./autogen.sh
make
./src/test1
```
