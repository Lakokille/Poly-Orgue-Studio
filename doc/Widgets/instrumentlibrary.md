# 📚 Bibliothèque d'instruments

La fenêtre **Bibliothèque d'instruments** est le gestionnaire de sonorités de votre moteur audio. C'est ici que vous choisissez, organisez et modifiez les différents timbres qui seront joués par votre instrument laser.

---

### 📋 La liste des sonorités (Panneau de droite)
Cette zone centrale affiche tous les instruments actuellement chargés dans la mémoire du logiciel. 

On y retrouve généralement deux grands types de sons :

* **Les ondes de synthèse :** Des sons purs générés mathématiquement par le moteur audio (ex: *Sinusoïde*, *Onde Carrée*, *Dent de Scie*). Parfait pour des sonorités électroniques ou rétro.
* **Les instruments complexes :** Des sonorités plus riches alimentés par une somme de sinusoïdes (ex: *Orgue*, *Piano Électrique*, *Piano Acoustique*).

**Utilisation :** Cliquez simplement sur un instrument dans la liste pour le mettre en surbrillance (en bleu, comme le *Piano Acoustique* sur l'image).

---

### 🛠️ Boutons d'Action (Haut gauche)
Ces boutons vous permettent de manipuler l'instrument actuellement sélectionné dans la liste :

* **Ajouter :** Crée une nouvelle entrée vierge dans la bibliothèque pour configurer un son personnalisé de toutes pièces.
* **Sélectionner (Vert) :** Valide votre choix et applique immédiatement cet instrument au moteur audio. C'est ce son que vous entendrez en jouant.
* **Supprimer (Rouge) :** Retire définitivement l'instrument sélectionné de votre liste actuelle.
* **Réinitialiser (Défaut) :** Annule toutes les modifications sur un instrument par défaut (les réglages d'usine du logiciel).
* **Éditer :** Ouvre les paramètres avancés de l'instrument sélectionné pour modifier ses caractéristiques internes (forme d'onde, enveloppe sonore, etc.).

Pour en savoir plus sur l'édition des instruments consultez la section [Configuration de l'Instrument.](InstrumentSetting.md)

!!! warning "Attention à la réinitialisation"
    Si vous avez modifié un instrument par défaut, cliquer sur **Réinitialiser (Défaut)** remettra les valeurs par défaut de cet instrument. Pensez à le sauvegarder avant.

---

### 💾 Gestion des banques de sons (Bas gauche)
Ces deux boutons gèrent la bibliothèque dans son ensemble, vous permettant de créer de véritables "banques de sons" thématiques.

* **Save :** Exporte l'instruments sélectionné au format `.PolyInst` dans un fichier sur votre ordinateur.
* **Open :** Importe un instrument précédemment créé.