# 🎹 Édition des Instruments (Paramètres)

La fenêtre **Paramètres de l'instrument** est le laboratoire sonore de **PolyOrgueStudio**. C'est ici que vous pouvez sculpter le son en profondeur.

---

### 📝 Informations

* **Nom de l'instrument :** Permet de renommer l'instrument pour le retrouver facilement dans votre bibliothèque (ex: *Piano Acoustique*, *Synthé Basse*, etc.).

### Timbre & Effets
Cette section gère la texture globale du son et sa qualité de rendu.

* **Detuning (Désaccordage) :** Cochez cette case pour activer un léger désaccordage intentionnel (les sinusoïdes ne sont plus des multiple parfait de la fondamentale) . Cela crée un effet de "Chorus" naturel qui rend le son plus riche, plus large et plus chaud (très utilisé pour les synthétiseurs ou les sons de type orgue).
* **Format :** Définit la résolution audio de l'instrument (8 bits, 16 bits, default = 32 bits).

!!! info "Information sur le Format"
    Le moteur audio utilise une technique d'échantillonnage dynamique. Le passage à un format 16 bits ou 8 bits agit comme un léger *bitcrushing* : cela réduit la charge de calcul sans que la perte de qualité sonore ne soit véritablement perceptible, préservant ainsi toute la puissance de votre instrument.

---

### Enveloppe Dynamique
L'enveloppe détermine comment le volume de la note évolue dans le temps, depuis le moment où le faisceau laser est coupé jusqu'à ce que le son s'éteigne.

* **Attaque (en ms) :** Le temps que met le son pour atteindre son volume maximum. 
    * *Exemple :* Une attaque de 15 ms est percutante (comme un piano). Une attaque de 500 ms créera un son qui monte progressivement (comme un violon).
* **Release (Relâchement, en ms) :** Le temps que met le son pour disparaître complètement une fois que le faisceau laser est rétabli.
* **Sustain Infini :** Si coché, le son continuera de jouer de manière ininterrompue tant que le laser est coupé (idéal pour les orgues).
* **Durée du Sustain :** Si le sustain n'est pas infini, ce paramètre définit au bout de combien de temps la note commencera à s'estomper d'elle-même, même si vous maintenez la touche virtuelle.

---

### 🎼 Éditeur d'Harmoniques (Synthèse Additive)
C'est le cœur de la création sonore de PolyOrgueStudio. Au lieu d'utiliser des sons pré-enregistrés, le logiciel vous permet de construire le son en empilant des fréquences (les harmoniques).

* **Harmonique 1 (La Fondamentale) :** C'est la note de base que vous jouez. Son volume est généralement le plus élevé.
* **Harmoniques 2, 3, 4... :** Ce sont des fréquences multiples de la fondamentale qui s'ajoutent par-dessus. C'est le dosage de ces harmoniques qui donne sa "couleur" à l'instrument.
    * *Un son avec peu d'harmoniques* sera doux et rond (comme une flûte).
    * *Un son avec beaucoup d'harmoniques* sera brillant et complexe (comme un clavecin ou un piano).
* **Boutons `+` et `-` :** Permettent d'ajouter ou de retirer des couches d'harmoniques pour complexifier ou simplifier votre son.
* **Réglage du volume :** Chaque harmonique peut être ajustée entre `0.0` (silence) et `1.0` (volume maximum).


!!! warning "Limites techniques"
    Pour des raisons d'optimisation des performances du moteur audio :
    
    * **Nombre maximum :** Vous êtes limité à un maximum de **8 harmoniques** (sinusoïdes) simultanées par instrument.
    * **Seuil de détection :** Le volume minimum pris en compte est de **0.02**. Toute valeur réglée en dessous de ce seuil sera considérée comme totalement nulle, et l'harmonique correspondante ne sera pas calculée ni jouée par le processeur.

!!! success "Valider vos modifications"
    Une fois vos réglages terminés, n'oubliez pas de cliquer sur le bouton bleu **Appliquer** en bas de la fenêtre pour que les changements soient pris en compte par le moteur audio en temps réel.