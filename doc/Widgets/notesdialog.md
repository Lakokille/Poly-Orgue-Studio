# 🎹 Configuration des notes de la touche

Cette fenêtre s'ouvre lorsque vous cliquez sur le bouton `...` dans le panneau de **Configuration du Mapping**. Elle vous permet de définir précisément quelle(s) note(s) sera(ont) déclenchée(s) lorsqu'un faisceau laser spécifique est coupé.

La configuration est divisée en deux onglets pour s'adapter à vos besoins : une approche visuelle et une approche technique.

---

### 🎹 Onglet 1 : Clavier Piano (Méthode visuelle)
Cet onglet est la méthode la plus simple et intuitive pour assigner des notes, en utilisant une représentation classique de clavier.

* **Sélection interactive :** Cliquez simplement sur une touche du piano virtuel (blanche ou noire) pour l'ajouter à votre liste. Le nom de la note et son octave (ex: *Do 3*, *La 4*) sont inscrits directement sur les touches pour vous repérer facilement.
* **Navigation :** Utilisez la barre de défilement horizontale située sous le clavier pour naviguer à travers les différentes octaves, des graves vers les aigus.

!!! tip "Création d'accords"
    Vous n'êtes pas limité à une seule note par touche physique. Vous pouvez cliquer sur plusieurs touches du piano virtuel. Toutes les notes sélectionnées seront jouées simultanément lorsque vous activerez votre faisceau laser, formant ainsi un accord complexe d'un seul geste. **(Nombre maximal de notes par touches: 6)**

---

### ⚙️ Onglet 2 : Paramètres Avancés (Méthode manuelle)
Cet onglet est destiné aux utilisateurs avancés qui souhaitent sortir du système de notes standard (gamme tempérée) ou explorer la microtonalité.

* **Nom de la note :** Un champ texte libre pour donner un nom personnalisé à votre note (ex: *Do 4*, ou *Ma Note Spéciale*).
* **Fréquence exacte :** Permet de définir manuellement la fréquence sonore en Hertz (Hz), avec une précision au centième près. 
* **Ajouter :** Une fois les champs remplis, cliquez sur le bouton **Ajouter cette note manuellement** pour l'intégrer à votre sélection.

!!! info "Changement de diapason"
    L'onglet avancé est parfait si vous souhaitez accorder votre instrument sur un diapason différent du standard industriel (La = 440 Hz). Vous pouvez par exemple configurer précisément vos touches pour jouer en 432 Hz.

---

### 📋 Gestion des notes assignées (Panneau de droite)
Quelle que soit la méthode choisie, les notes que vous ajoutez apparaissent dans la liste **Notes assignées** sur la droite de la fenêtre. Chaque ligne affiche le nom de la note et sa fréquence correspondante.

* **Retirer la sélection :** Cliquez sur une note spécifique dans la liste pour la mettre en surbrillance, puis utilisez ce bouton pour la supprimer de l'assignation.
* **Tout supprimer (Rouge) :** Vide intégralement la liste des notes assignées pour repartir de zéro.
* **Boutons de validation :**
    * **OK :** Sauvegarde votre configuration et ferme la fenêtre.
    * **Cancel (Annuler) :** Ferme la fenêtre sans appliquer vos dernières modifications.