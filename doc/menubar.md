# La Barre de Menu



La barre de menu, située tout en haut de la fenêtre de **PolyOrgueStudio**, est votre point d'entrée principal pour gérer vos fichiers, configurer votre instrument et modifier la façon dont vous interagissez avec la musique.



Voici le détail de chaque menu et de ses actions.



---



## 📁 Fichier

Le menu Fichier est le centre de contrôle de vos projets globaux et des réglages généraux du logiciel. 

### Nouveau projet
Réinitialise l'espace de travail pour commencer une création à partir de zéro.

Tout les panneaux seront réinitialisés après cette action. 

Assurez-vous d'avoir sauvegardé votre travail en cours avant d'utiliser cette action.


**Raccourci clavier :** `Ctrl + N`

### Ouvrir un projet...
Permet de charger un projet complet précédemment sauvegardé sur votre ordinateur. 


**Raccourci clavier :** `Ctrl + O`

### Sauvegarder le projet
Enregistre rapidement les modifications de votre projet actuel. Si c'est un nouveau projet, le logiciel vous demandera où créer le fichier et vous devrez définir un emplacement.


**Raccourci clavier :** `Ctrl + S`

### Sauvegarder sous...
Permet d'enregistrer une copie de votre projet actuel sous un nouveau nom ou à un emplacement différent. 

**Raccourci clavier :** `Ctrl + Shift + S`

### Paramètres...
Ouvre la [fenêtre de configuration globale](Widgets/settingwindow.md) de PolyOrgueStudio.

Plus d'informations sont disponibles dans la partie détaillée de cette fenêtre (lien cliquable ci-dessus).

### Quitter
Ferme le logiciel. Pensez à sauvegarder avant de cliquer

**Raccourci clavier :** `Ctrl + Q`


---

## Édition

Le menu Édition regroupe les outils de manipulation de vos actions récentes au sein du projet. 

!!! danger "Fonctionnalités en cours de développement"
    Les options de ce menu sont actuellement en phase **Beta**. Il est possible que le logiciel ne réagisse pas exactement comme prévu ou que certaines actions complexes ne soient pas encore prises en compte. Nous vous recommandons de sauvegarder régulièrement votre projet.

### Annuler
Permet de revenir en arrière sur votre dernière action (modification d'une note, changement de paramètre, etc.). 


**Raccourci clavier :** `Ctrl + Z`

### Rétablir
Réapplique la dernière action qui a été annulée. 


**Raccourci clavier :** `Ctrl + Y`

---


## Instrument



Ce menu gère la communication entre le logiciel et votre matériel physique, il vous donne également accès aux instruments.



### 🔌 Connecter l'instrument

Lance la procédure de connexion à votre appareil. Cette action se déroule en deux temps pour vous simplifier la vie :



1\. **Détection automatique :** Le logiciel cherche intelligemment si un instrument reconnu est branché en USB. Si c'est le cas, la connexion est établie instantanément de manière transparente.

2\. **Choix manuel :** Si la détection échoue (appareil non reconnu ou port occupé par un autre logiciel), une fenêtre contextuelle apparaît pour vous laisser choisir manuellement le bon port de communication dans une liste déroulante.



!!! tip "Indicateur de connexion"

	Vous n'êtes pas sûr que votre instrument soit bien reconnu ? Regardez la barre d'état tout en bas de la fenêtre : une pastille colorée vous indique en temps réel si le matériel est **Connecté** (Vert) ou **Déconnecté** (Rouge).

### Bibliothèque d'instruments
PolyOrgueStudio n'est pas limité à une seule sonorité. Ce menu vous permet de naviguer parmi les différents instruments disponibles sur logiciel ainsi que de créer vos instruments si vous le souhaitez. 

C'est ici que vous choisissez l'instrument qui sera appliqué au moteur sonore lors de la lecture.

* Pour apprendre à gérer vos sons, consultez la [Documentation de la Bibliothèque](Widgets/instrumentlibrary.md).

### Paramètres de l'instrument
Cette section permet d'accéder aux réglages de l'instrument sélectionné.

* Plus de détails sont disponibles sur la page [Configuration de l'Instrument](Widgets/InstrumentSetting.md).
	
!!! info "Information"
    Le choix de l'instrument utilisé est sauvegardé directement dans votre fichier projet (`.json`). Ainsi, lorsque vous partagez ou rouvrez un projet ou une musique, PolyOrgueStudio chargera automatiquement le bon instrument pour garantir l'expérience d'écoute souhaitée.


---
## Musique

Le menu Musique contient les commandes de contrôle de la partition et définit la manière dont le logiciel réagit à votre jeu.

### Contrôles de lecture
Ces actions permettent de piloter le défilement de la partition :

* **Lire / Pause :** Lance ou suspend le défilement de la musique.
* **Arrêter :** Stoppe la lecture et replace la partition au tout début.
* **Pré-écoute :** Permet d'écouter le morceau via le moteur sonore du logiciel sans avoir à manipuler l'instrument physique.
* **Notes tombantes :** Permet d'afficher ou de masquer les notes tombantes. Activé par défaut pour permettre la visualisation.

### Mode d'exécution
Ce sous-menu définit le comportement de la partition défilante :

* **Mode Libre :** C'est le mode standard. La musique défile au rythme défini par le morceau. C'est à vous de suivre la cadence.
* **Mode Attente :** Le logiciel suspend le défilement tant que vous n'avez pas joué la note attendue sur l'instrument. C'est le mode idéal pour apprendre un morceau complexe à votre propre rythme.

!!! info "Astuce"
    Vous pouvez changer de mode d'exécution à n'importe quel moment, même pendant que la musique défile, pour vous aider sur un passage particulièrement difficile.

### Éditer
Ce menu transforme PolyOrgueStudio en un véritable outil de création. Il permet de modifier la partition existante ou d'en créer une nouvelle de toutes pièces.

* Pour apprendre à manipuler vos notes, utiliser l'enregistrement en direct ou nettoyer votre projet, consultez la [Documentation de l'Éditeur de Musique](Widgets/MusicEditor.md).

---

## Vues

Le menu Vues vous permet de personnaliser l'interface de **PolyOrgueStudio** en affichant ou en masquant des éléments spécifiques. C'est l'outil idéal pour simplifier l'affichage et se concentrer uniquement sur les fonctions dont vous avez besoin.

### Panneau Gauche (Contrôles sonores)
Gère l'affichage des réglages audio.

* **Afficher tout le panneau :** Affiche/Masque l'intégralité du bloc gauche. (**Raccourci :** `Ctrl + L`)
* **Sections individuelles :** Vous pouvez choisir d'afficher spécifiquement la section **Volume** ou les **Contrôles (Sliders)** de performance.

### Panneau Milieu (Visualisation)
Gère le cœur visuel du logiciel.

* **Afficher tout le panneau :** (**Raccourci :** `Ctrl + M`)
* **Notes défilantes :** Affiche/Masque la cascade de notes qui tombent.
* **Visualisation des notes :** Affiche/Masque le retour visuel des touches pressées en bas de l'écran.

### Panneau Droit (Configuration)
Gère les outils d'édition et de réglage fin.

* **Afficher tout le panneau :** (**Raccourci :** `Ctrl + R`)
* **Configuration du Mapping :** Affiche/Masque les réglages d'attribution des touches.
* **Sélection Pré-réglages :** Affiche/Masque les réglages enregistrés.
* **Générateur d'accords :** Affiche/Masque l'outil d'aide à la création d'accords.

---

## Aide

Le menu Aide est là pour vous accompagner si vous avez un doute ou si vous souhaitez en savoir plus sur le projet.

### Documentation
Ouvre le présent manuel d'utilisation (celui que vous lisez actuellement).
* **Raccourci clavier :** `F1`

### À propos de PolyOrgueStudio
Affiche les informations sur la version du logiciel, les auteurs et la raison d'existence de ce projet.

---