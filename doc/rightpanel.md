# ⚙️ Panneau Droit : Configuration et Gestion

Le panneau droit est le centre de contrôle technique de votre projet. C'est ici que vous définissez comment vos actions physiques interagissent avec le moteur sonore, que vous créez vos accords, et que vous organisez vos sessions musicales. 

Il est divisé en quatre modules distincts, conçus pour vous accompagner de la configuration matérielle jusqu'à la création musicale.

---

### Configuration du Mapping
Cette section est le pont entre votre instrument physique et le logiciel. Elle permet d'associer les capteurs de l'instrument aux notes jouées.

* **Touches physiques :** Représente les entrées de votre instrument laser (Touche 1 à 6).
* **Assignation :** Affiche la note actuellement liée à chaque touche (ex : Do 4, Ré 4).
* **Modification :** Le bouton `...` permet de réassigner une touche, tandis qu'un clic direct sur la note bleue permet de la supprimer.

Documentation sur la [fenêtre de sélection des notes](Widgets/notesdialog.md)

### Sélection pré-réglage (Presets)
Ce module vous permet de sauvegarder vos configurations de mapping pour passer rapidement d'une gamme à une autre.

* **Bouton Ajouter (`+`) :** Permet de créer instantanément un nouvel onglet de configuration pour votre session actuelle.
* **Création et gestion :** Vous pouvez basculer entre vos différents onglets (jusqu'à un **maximum de 6 configurations**) pour stocker des mappings variés.
* **Flexibilité :** Idéal pour adapter instantanément votre instrument laser aux besoins d'un nouveau morceau sans avoir à reconfigurer chaque touche manuellement.
* **Actions rapides :** Sauvegardez ou ouvrez vos pré-réglages via les boutons dédiés. Le logiciel utilise un format de fichier spécifique pour ces données : `.synth`

!!! info "Astuce de raccourci"
    Une fois vos presets créés, vous pouvez passer de l'un à l'autre très rapidement pour adapter votre jeu pendant une performance.

### Générateur d'Accords
Un outil d'assistance musicale intégré pour enrichir vos compositions et votre jeu.

* **Sélection :** Choisissez simplement la note fondamentale (ex : Do), l'octave désirée et le type d'accord (Majeur, Mineur, etc.) via les menus déroulants.
* **Pré-écoute :** Le bouton vert permet d'entendre le rendu de l'accord avant de valider.
* **Intégration directe :** Le bouton `+ Ajouter au Mapping` permet d'assigner cet accord complexe à une seule touche physique de votre configuration.

### Gestionnaire de Musiques
Ce module est le centre névralgique de votre session de jeu. Il vous permet d'organiser vos morceaux, de préparer vos performances et d'accéder rapidement à vos outils d'édition.

#### Boutons de gestion (Haut)
Quatre actions rapides sont disponibles pour manipuler vos fichiers :

* **Nouvelle :** Crée une nouvelle entrée vierge dans le tableau pour débuter une création.
* **Ouvrir :** Permet d'importer une musique existante depuis votre ordinateur.
* **Sauvegarder :** Enregistre les modifications (nom, description, contenu) de la musique sélectionnée au format `.PolyMus`
* **Bibliothèque :** Ouvre l'explorateur de fichier vous permettant de sélectionner un dossier contenant des musiques.
Les musiques contenus dans ce dossier seront automatiquement importés.

#### Le Tableau des Musiques
Le tableau vous donne une vue d'ensemble des morceaux chargés dans votre session actuelle :

* **Nom :** Identifie le titre du morceau.
* **Description :** Un espace libre pour ajouter des informations contextuelles sur la musique.
* **Notes Tombantes :** Cette case définie si la visualisation en cascade peut être activée pour ce morceau lors de sa lecture.

#### Menu Contextuel (Clic droit)
En effectuant un clic droit sur une ligne du tableau, vous accédez à des fonctions supplémentaires :

* **Supprimer :** Retire le morceau sélectionné de la liste.
* **Tout effacer :** Vide intégralement le gestionnaire de musiques.
* **Éditer :** Ouvre l'interface de modification de la partition pour ajuster les notes. 
    * *Pour plus de détails sur cette fonctionnalité, consultez la [Documentation de l'Éditeur](Widgets/MusicEditor.md).*

#### Boutons d'Action (Bas)
Une fois votre morceau sélectionné et configuré, utilisez ces deux boutons pour interagir avec le moteur audio :

* **🎧 Écouter :** Lance une pré-écoute rapide du morceau via le moteur sonore interne.
* **➕ Ajouter à la session :** Charge la musique dans l'interface principale (Visualiseur) pour la performance en direct ou la lecture complète.

<br>

!!! info "Sauvegarde automatique"
    N'oubliez pas que l'organisation de votre gestionnaire de musiques ainsi que vos choix de "Notes Tombantes" sont conservés lorsque vous sauvegardez votre projet global au format `.Polyproj`.