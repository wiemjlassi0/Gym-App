# Gym-App

Application de **gestion des entraîneurs** d'une salle de sport, en C / GTK+ 2.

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
└── test1.glade         maquette d'origine de l'interface
```

L'interface est écrite en C d'après la maquette `test1.glade`. Ne la régénère pas avec Glade : le code serait écrasé.
