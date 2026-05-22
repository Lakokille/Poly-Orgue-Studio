# ⚙️ Fenêtre de Configuration Globale

La fenêtre des paramètres vous permet d'ajuster **PolyOrgueStudio** pour qu'il s'adapte parfaitement à votre matériel informatique et à vos préférences visuelles. 

Les réglages sont divisés en deux onglets principaux.

---

## 🎧 Audio & Matériel

Cet onglet gère la façon dont le son est généré et comment le logiciel communique avec votre instrument physique.

### Périphérique Audio
Un menu déroulant vous permet de choisir par où le son doit sortir. Vous y retrouverez toutes les cartes sons connectées à votre ordinateur (vos haut-parleurs intégrés, votre casque Bluetooth, ou une carte son externe). 


*Si vous ne branchez pas de casque, laissez la sélection par défaut de votre système.*

### Fréquence d'échantillonnage (Sample Rate)
Détermine la qualité et la résolution du son généré par le moteur audio. 

* **44100 Hz :** C'est le standard de l'industrie (qualité CD). C'est le réglage recommandé pour une écoute optimale et les configurations de plus faibles performances.
* **48000 Hz :** Standard utilisé pour la vidéo et la production audio moderne. Offre une légère amélioration de la clarté par rapport au 44.1 kHz.
* **96000 Hz et plus :** Résolution de niveau professionnel. 

!!! info "Attention"
    L'utilisation de fréquences au-delà de 48000 Hz est très peu perceptible pour l'oreille humaine, mais demande un niveau de calcul beaucoup plus important pour le processeur. Il est donc recommandé de ne pas dépasser la configuration par défaut du logiciel pour garantir une fluidité parfaite.. 
    
    **Attention :** Plus cette valeur est élevée, plus votre processeur devra travailler. Si vous remarquez des craquements ou des ralentissements dans le son de votre orgue, redescendez à **44100 Hz**.

### Port de communication (Port COM)
Ce réglage vous permet de forcer la connexion de votre instrument sur un port USB spécifique dans le cas où vous n'arrivez pas à vous connecter automatiquement.

---

## 👁️ Visuel & Thème

Cet onglet vous permet de modifier l'apparence du logiciel et le comportement de la partition défilante pour un confort de jeu maximal.

### Vitesse de défilement
Contrôle la rapidité à laquelle les notes tombent du haut de l'écran vers la ligne de frappe. 

Vous pouvez régler cette vitesse sur une échelle allant de **1 à 20 pixels par image**. 
À titre d'information, la partition défilante s'actualise avec une fluidité de **60 images par seconde (60 FPS)**.

!!! example "Concrètement, qu'est-ce que ça change ?"
    Puisque l'écran s'actualise 60 fois par seconde, vous pouvez facilement calculer la vitesse de chute réelle (en multipliant votre réglage par 60). Par exemple, sur une zone de jeu standard d'environ 850 pixels de haut :

* **Vitesse lente (ex: Réglage sur 2) :** Les notes descendent de 120 pixels par seconde (2 * 60). Il faudra donc environ **8 à 9 secondes** à une note pour traverser l'écran.
* **Vitesse par défaut (Réglage sur 5) :**Les notes descendent de 300 pixels par seconde (5 * 60). Il faudra donc environ **3 à 4 secondes** à une note pour traverser l'écran. C'est la vitesse de jeu optimale pour les débutants souhaitant s'initier à PolyOrgue Studio. 
* **Vitesse rapide (ex: Réglage sur 10) :** Les notes dévalent l'écran à 600 pixels par seconde (10 * 60). Une note traverse tout l'écran en **1 à 2 secondes**.Les vitesses supérieures à 10 ne sont pas recommandées pour les débutants.

### Thème de l'interface
Vous permet de basculer l'apparence complète de PolyOrgueStudio :

* **Clair :** Le thème classique par défaut. Il offre un contraste maximal et une visibilité parfaite sur tous les éléments de l'interface.
* **Sombre (Dark Mode) :** Un thème sombre professionnel conçu pour le confort visuel.

!!! warning "Recommandation pour le Mode Sombre"
    Le thème sombre est recommandé pour les utilisateurs connaissant déjà bien le logiciel. En raison de la palette de couleurs utilisée, certaines parties grisées de l'interface peuvent devenir moins visibles. 
    
    Il est donc fortement conseillé d'effectuer votre **prise en main en mode clair** afin de vous familiariser avec tous les éléments visuels avant de basculer sur le mode sombre.