#ifndef FALLINGNOTESWIDGET_H
#define FALLINGNOTESWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QElapsedTimer>
#include <QList>

//Bloc visuel représentant une frappe manuelle en cours (Bas->Haut)
struct NoteBlock {
    int noteIndex;
    float yTop;
    float yBottom;
    bool isAlive;
};

//Note préprogrammée issue d'une partition (Haut->Bas)
struct VisualNote {
    int toucheIndex;
    qint64 startTimeMs;
    qint64 durationMs;

    // Intervalles de temps où la frappe est validée
    struct HitInterval {
        qint64 start;
        qint64 end;
    };
    QList<HitInterval> hitIntervals;

    // --- Booléen pour l'audio automatique ---
    bool audioStarted = false;
    bool audioStopped = false;

    // État de validation pour le mode attente
    bool waitCheckPassed = false;
};

//Widget d'animation des notes tombantes
class FallingNotesWidget : public QWidget {
    Q_OBJECT

signals:
    // Déclenche ou arrête une note dans le moteur audio
    void autoPlayNote(int toucheIndex, bool active);

    // Indique la fin de la lecture de la partition
    void musicFinished();

public:
    explicit FallingNotesWidget(int numNotes = 6, QWidget *parent = nullptr);

    // --- Configuration ---
    void setScrollSpeed(float speed) { m_scrollSpeed = speed; }
    void setWaitMode(bool attenteActive) { m_waitMode = attenteActive; }

    // --- Contrôle de la partition ---
    void chargerPartition(const QList<VisualNote>& notes);
    void startMusic(bool autoPlayAudio = false);
    void stopMusic();

public slots:
    // Modifie l'état visuel d'une touche
    void setNoteActive(int index, bool active);

protected:
    // Routine d'affichage graphique Qt
    void paintEvent(QPaintEvent *event) override;

private slots:
    // Calcule la nouvelle position des notes et redessine l'écran
    void updateAnimation();

private:
    // --- Paramètres de base ---
    int m_numNotes;
    float m_scrollSpeed;
    QTimer *m_animationTimer;

    // --- Éléments graphiques dynamiques ---
    QList<NoteBlock> m_activeBlocks;

    // --- Données de la partition ---
    QList<VisualNote> m_partition;
    QElapsedTimer m_musicChrono;
    bool m_isMusicPlaying = false;

    // --- État du jeu ---
    float m_hitLineY;
    bool m_keyStates[6] = {false, false, false, false, false, false};
    bool m_autoPlayAudio = false;
    qint64 m_dureeTotaleMusique = 0;

    // --- Gestion du temps (Mode Attente) ---
    bool m_waitMode = false;
    qint64 m_virtualTimeMs = 0;
    qint64 m_lastRealTimeMs = 0;
};

#endif // FALLINGNOTESWIDGET_H
