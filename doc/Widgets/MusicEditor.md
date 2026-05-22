# 🎬 Éditeur de Musique

L'**Éditeur de Musique** est l'outil de composition de **PolyOrgueStudio**. Il permet de créer de nouveaux morceaux, de modifier des partitions existantes ou d'ajuster les enregistrements réalisés en direct avec l'instrument laser.

L'interface est divisée en trois onglets principaux pour séparer les métadonnées, la structure temporelle et les paramètres de rendu.

---
### 📝 Onglet : Informations
Cet onglet gère l'identité de votre fichier musical. Ces informations seront visibles dans le **Gestionnaire de Musiques**.

* **Nom de la musique :** Le titre de votre composition.
* **Description :** Un espace pour noter des détails sur le morceau, l'auteur ou des instructions de jeu.
---
### ⚙️ Onglet : Paramètres
Cet onglet définit comment le morceau doit être interprété par le moteur audio et le visualiseur.

* **Sélection du Preset :** Choisissez quel mapping de touches (1 à 6) doit être chargé automatiquement avec ce morceau.
* **Réverbération :** Ajustez la profondeur sonore spécifique à ce morceau (Durée en ms et Intensité en %).
* **Volume par défaut :** Définit le gain initial
* **Falling Notes :** Case à cocher pour activer ou désactiver la cascade de notes visuelle pour ce morceau précis.

---

### ⏳ Onglet : Timeline (Séquenceur)
C'est ici que vous déterminez précisément quand chaque note doit être jouée. Le séquenceur utilise une structure de tableau pour une précision millimétrée.

| Colonne | Description |
| :--- | :--- |
| **Touche** | L'ID du faisceau laser (1 à 6) associé à l'événement. |
| **Start (ms)** | Le moment précis où la note commence, compté depuis le début du morceau. |
| **Durée (ms)** | Le temps pendant lequel la note reste active (Sustain). |

* **Édition manuelle :** Vous pouvez double-cliquer sur n'importe quelle cellule pour modifier sa valeur numériquement.
* **Gestion des lignes :** Sélectionnez une ou plusieurs lignes pour les supprimer ou les déplacer.

!!! tip "Enregistrement en direct"
    Vous pouvez remplir automatiquement cette timeline en utilisant le bouton **Enregistrer**. Jouez sur votre instrument laser, et le logiciel capturera instantanément chaque interruption de faisceau pour créer les lignes correspondantes dans le tableau.

---

### 🔴 Contrôles de lecture et d'enregistrement

* **Play / Stop :** Pour tester votre partition en cours d'édition.
* **Record (Bouton rouge) :** Active la capture du flux vous permettant de vous enregistrer en jouant.
* **Appliquer :** Valide toutes les modifications et met à jour le morceau dans votre session actuelle.

!!! info "Format de sauvegarde"
    Toutes les données de l'éditeur sont sauvegardées dans un fichier au format `.PolyMus`. Pour plus d'informations sur les formats de données et leur encodage, veuillez vous référer à la documentation supplémentaire.