# Documentation Supplémentaire

Vous trouverez dans cette section les liens éparpillés dans la documentation vers les différents widgets de façon condensée, ainsi qu'une note technique sur les différents formats utilisés par **PolyOrgueStudio** et leur structure. Cela vous permettra d'écrire ou d'éditer des fichiers compatibles avec le logiciel directement depuis un éditeur de texte (comme VS Code, Notepad++, etc.).

---

## 🔗 Index Rapide des Interfaces

Voici un récapitulatif des liens vers les pages de documentation détaillant chaque partie du logiciel pour une navigation rapide :

* **[Configuration des notes de la touche](Widgets/notesdialog.md)**
* **[Édition des Instruments](Widgets/InstrumentSetting.md)**
* **[Bibliothèque des Instruments](Widgets/instrumentlibrary.md)**
* **[Éditeur de Musique](Widgets/MusicEditor.md)**
* **[Paramètres](Widgets/settingwindow.md)**

---

## 📂 Formats de Fichiers et Structures de Données

Le logiciel utilise le standard **JSON** pour enregistrer toutes ses données. Les extensions personnalisées permettent simplement à PolyOrgueStudio et à votre système d'exploitation de les identifier plus facilement.

### 1. Fichier de Projet (`.PolyProj`)
C'est le fichier "maître" de votre application. Il sauvegarde l'intégralité de l'état de votre session de travail pour vous permettre de la reprendre à l'identique.

```json
{
    "customInstruments": [],
    "instrument": { ... },
    "leftPanel": { "octave": 1, "reverb": 71, "reverbTime": 1652, "volume": 71 },
    "mapping": [ ... ],
    "musiques": [ ... ],
    "presets": [ ... ]
}
```

* **`instrument`, `leftPanel`, `mapping` :** L'état *actuel* des contrôles du logiciel au moment de la sauvegarde.
* **`musiques` :** Un tableau contenant toutes les partitions chargées dans le gestionnaire, incluant pour chacune ses propres réglages afin que le morceau sonne toujours de la même manière.
* **`presets` :** Vos différentes configurations de touches sauvegardées dans les onglets.

### 2. Fichier de Musique (`.PolyMus`)
Ce format encapsule un morceau individuel. Contrairement à un simple fichier MIDI, il intègre son propre "environnement sonore".

```json
{
    "nom": "Nouvelle Musique",
    "description": "Description...",
    "hasFallingNotes": true,
    "instrument": { ... },
    "leftPanel": { "reverb": 30, "reverbTime": 1200, "volume": 75 },
    "mapping": [],
    "partition": [
        { "dureeMs": 310, "tempsDepartMs": 721, "touche": 0 },
        { "dureeMs": 394, "tempsDepartMs": 1345, "touche": 1 }
    ]
}
```

* **`instrument` et `leftPanel` :** Les réglages audio figés spécifiquement pour la lecture de ce morceau.
* **`partition` :** Le cœur temporel du morceau. 
    * `touche` : L'ID du faisceau laser. *(Voir la note sur l'indexation plus bas).*
    * `tempsDepartMs` : Le moment exact de déclenchement (en millisecondes).
    * `dureeMs` : Le temps de maintien de la note (Sustain).

### 3. Fichier d'Instrument Personnalisé (`.PolyInst`)
Sauvegarde uniquement la configuration de synthèse d'un timbre particulier généré via l'éditeur d'instruments.

```json
{
    "nom": "Nouvel Instrument Custom",
    "waveform": 7,
    "formatBits": 32,
    "attackTimeMs": 10,
    "releaseTimeMs": 200,
    "sustainInfinite": true,
    "sustainTimeMs": 0,
    "enableDetuning": false,
    "harmonicVolumes": [ 0, 0, 0, 0, 0, 0, 0, 0 ]
}
```

* **`waveform` :** L'ID numérique de la forme d'onde principale (0 = Sinusoïde, etc.).
* **`harmonicVolumes` :** Un tableau strict de 8 valeurs représentant l'amplitude de chaque harmonique ajoutée (Synthèse additive).
* **Dynamique temporelle :** Les paramètres `attackTimeMs` et `releaseTimeMs` gèrent l'enveloppe ADSR. `sustainInfinite` permet aux sons (type orgue) de résonner en continu.

### 4. Fichier de Mapping de Touches (`.synth`)
C'est le format le plus brut. Il stocke exclusivement l'assignation des fréquences sur les faisceaux lasers de votre instrument, sans aucune autre métadonnée.

```json
[
    [],
    [
        { "nom": "Fa# 2", "frequence": 92.49860382080078 },
        { "nom": "Do# 3", "frequence": 138.59130859375 }
    ],
    [ ... ],
    [ ... ],
    [ ... ],
    [ ... ]
]
```

* **Structure de base :** Le fichier est un grand tableau contenant exactement **6 sous-tableaux** (représentant les 6 touches lasers).
* **Gestion des Accords :** Un sous-tableau peut être vide (touche inactive), contenir un objet unique (note simple), ou contenir plusieurs objets (comme la touche 2 ci-dessus qui joue un Fa# 2 et un Do# 3 simultanément).
* **Précision :** La `frequence` est stockée sous forme de flottant (Hertz) pour éviter toute dissonance à la lecture.

---

## ⚠️ Rappels Techniques pour l'Édition Manuelle

Si vous manipulez directement ces fichiers JSON en dehors de PolyOrgueStudio, respectez impérativement ces règles pour éviter les crashs ou les comportements inattendus lors du chargement :

!!! warning "L'indexation des touches"
    Dans l'interface visuelle du logiciel, les touches lasers sont numérotées de 1 à 6 pour plus de clarté. Cependant, dans le code JSON (`.PolyMus`, `.synth`), l'indexation informatique commence à zéro. **Les touches vont donc de 0 à 5.** (ex: La touche 1 est à l'index 0).

!!! info "Échelle de Volume"
    Les paramètres de volume (compris entre `0.0` et `1.0`, ou `0` et `100` selon l'objet) sont interprétés via une courbe **logarithmique**. Diviser une valeur par deux induit une atténuation acoustique beaucoup plus forte qu'une simple baisse de 50%, afin de respecter la perception humaine.

!!! warning "Limites de Synthèse Additive"
    Dans les fichiers `.PolyInst` ou les objets `instrument` :
    
    1. Le tableau `harmonicVolumes` doit **strictement** contenir 8 entrées. Ne supprimez pas de lignes, mettez simplement les valeurs à `0`.
    2. Toute valeur d'harmonique réglée en dessous de **0.02** sera ignorée par le processeur pour optimiser la mémoire.