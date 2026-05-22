# Journal des Changements (Changelog)

Bienvenue dans le journal des modifications de **PolyOrgueStudio**. C'est ici que seront documentées les futures évolutions, corrections de bugs et nouvelles fonctionnalités du logiciel.

!!! quote "Note sur l'historique du développement"
    En raison du temps imparti pour la réalisation de ce projet d'ingénierie, le développement initial n'a pas fait l'objet d'un versionnage strict et continu. La traçabilité complète n'a pu être conservée que pour le tout premier prototype. Les versions antérieures à la 1.0 résument donc les grandes étapes de conception ayant mené au logiciel actuel.

---
## Version 1.0.1 (Version Actuelle)
*Mise à jour de maintenance : Optimisation de l'architecture, fiabilité matérielle et correction de bugs.*

* **Nouveautés & Support Matériel :**
    * Ajout de la détection automatique du port COM pour les nouvelles puces ESP32 (incluant les drivers récents, notamment le CH9102)
* **Optimisations :**
    * Nettoyage du code mort : suppression de toutes les fonctions inutilisées dans la compilation de l'exécutable final.
    * Retrait des bibliothèques logicielles obsolètes ou non utilisées afin d'optimiser l'empreinte mémoire du programme.
    * Refactoring de la communication matérielle : fusion de deux fonctions redondantes gérant la connexion au port série, garantissant une meilleure maintenabilité du logiciel.
* **Sécurité & Résolution de bugs :**
    * Sécurisation de la fonction de connexion au port série.
    * Correction d'un bug critique qui empêchait la lecture et l'écoute d'un morceau lorsqu'il était ajouté manuellement à la session.

## Version 1.0 Stable
*La version finale du projet étudiant, aboutie et stabilisée.*

* **Statut :** Publiée en Open Source sur GitHub.
* **Modifications :** Débogage massif et résolution des instabilités identifiées lors de la phase expérimentale.
    * Finalisation du système de sauvegarde/chargement des fichiers JSON (`.PolyMus`, `.PolyProj`, etc.).
    * Interface utilisateur graphique (GUI) définitive sous Qt.
    * Résolution des derniers bugs persistants
* **Avenir :** Le code source étant disponible publiquement, cette version pourra servir de base à d'éventuelles futures mises à jour.

---

## Version 1.0 Expérimentale
*La première version complète, soumise aux tests intensifs.*

* **Modifications :**
    * Intégration finale de l'éditeur de musiques
    * Ajout d'une fonctionnalité de connexion automatique du port USB.
* **Résolution de bugs majeurs :**
    * Mode Sombre non appliqué sur les paramètres
    * Menu Musique->Jouer/Arrêter non-actif et comportements aléatoire
    * Correction d'un bug sur les notes tombantes dans l'onglet musique
    * Correction d'un bug qui empêcher l'ajout correct d'une musique à la session
    * Résolution des bugs d'interface des notes tombantes 
	

---

## Séries "Build" (Build 01, Build 02, Build 03)
*Versions intermédiaires basées sur l'architecture du second prototype.*

* **Modifications :**
    * Itérations successives sur l'interface graphique.
    * Construction modulaire du code source (séparation du moteur audio, de l'interface et de la gestion des données).
    * Ajout progressif des fonctionnalités complexes (réverbération, enveloppes ADSR).
    * Changement de l'architecture sonore (passage à miniaudio en C pour le moteur audio).

---

## Prototype 2
*La transition vers un véritable logiciel.*

* **Modifications :**
    * Refonte de l'approche initiale pour aller vers un moteur de synthèse audio plus complet.
    * Début de l'intégration de la bibliothèque visuelle pour préparer l'affichage en cascade (Falling Notes).

---

## Prototype 1
*Preuve de concept (Proof of Concept).*

* **Modifications :**
    * Première version fonctionnelle et documentée.
    * Établissement de la communication série de base (UART) avec l'ESP32.
    * Génération audio basique (déclenchement de sons simples suite à la coupure du laser).