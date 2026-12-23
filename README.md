# Gym-App

Application de **gestion des entraîneurs** d'une salle de sport, en C / GTK+ 2.

## À propos de l'interface

La maquette `test1.glade` a été réalisée avec une **ancienne version de Glade**, dont l'utilisation était imposée dans le cadre de ce projet académique. Son apparence, basée sur GTK+ 2, ne reflète pas les standards actuels de design. Ce choix répond à une contrainte pédagogique et non à une préférence esthétique ; une version destinée à un usage réel mériterait une interface modernisée.

Le code C de l'interface a été écrit à la main en suivant cette maquette : il n'est pas généré par Glade.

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
sudo apt install build-essential autoconf automake gettext libglib2.0-dev libgtk2.0-dev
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
│   ├── interface.c/.h  fenêtre et onglets
│   └── callbacks.c/.h  actions des boutons
├── po/                 traductions
└── test1.glade         maquette Glade (ancien format)
```
