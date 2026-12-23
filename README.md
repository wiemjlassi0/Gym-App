# Gym-App

Application de **gestion des entraîneurs** d'une salle de sport, en C / GTK+ 2.

## À propos de l'interface

La maquette `test1.glade` a été réalisée avec une **ancienne version de Glade**, dont l'utilisation était imposée dans le cadre de ce projet académique. Son apparence, basée sur GTK+ 2, ne reflète pas les standards actuels de design. Ce choix répond à une contrainte pédagogique et non à une préférence esthétique ; une version destinée à un usage réel mériterait une interface modernisée.

L'application charge cette maquette au lancement avec **libglade** : les boutons sont reliés au code C par les signaux déclarés dans `test1.glade`. La maquette a reçu quelques corrections (bornes des compteurs, boutons radio, champ « Prénom » dans l'onglet Modifier). Elle utilise l'ancien format libglade : Glade 3 peut demander une conversion, à éviter.

## Fonctionnalités

| Onglet | Action |
|---|---|
| Ajouter | Enregistrer un entraîneur, avec contrôle de la date, du téléphone et de l'e-mail |
| Modifier | Rechercher par nom ou e-mail, charger, mettre à jour |
| Supprimer | Supprimer après confirmation |
| Rechercher | Rechercher par nom complet ou e-mail |

Les données sont enregistrées dans `entraineurs.txt`, dans le dossier d'où le programme est lancé.

## Lancer (Ubuntu ou WSL)

```bash
sudo apt install build-essential autoconf automake gettext libglib2.0-dev libgtk2.0-dev libglade2-dev
cd project1
./autogen.sh
make
./src/test1
```

## Structure

```
project1/
├── src/
│   ├── main.c          démarrage
│   ├── trainer.c/.h    données, contrôles, fichier
│   ├── interface.c/.h  chargement de la maquette Glade
│   └── callbacks.c/.h  actions des boutons
├── po/                 traductions
└── test1.glade         interface Glade (ancien format)
```
