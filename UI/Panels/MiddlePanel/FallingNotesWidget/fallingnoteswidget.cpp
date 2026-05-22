#include "FallingNotesWidget.h"
#include <QPainter>

FallingNotesWidget::FallingNotesWidget(int numNotes, QWidget *parent)
    : QWidget(parent), m_numNotes(numNotes), m_scrollSpeed(5.0f)
{
    setStyleSheet("background-color: #1e1e1e; border-radius: 5px;");

    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, &QTimer::timeout, this, &FallingNotesWidget::updateAnimation);
    m_animationTimer->start(16);
}

// ==========================================
// MODE LECTURE DE MUSIQUE
// ==========================================

void FallingNotesWidget::chargerPartition(const QList<VisualNote>& notes)
{
    m_partition = notes;
    m_dureeTotaleMusique = 0;

    // On cherche la note qui se termine le plus tard
    for (const VisualNote& note : m_partition) {
        qint64 finDeNote = note.startTimeMs + note.durationMs;
        if (finDeNote > m_dureeTotaleMusique) {
            m_dureeTotaleMusique = finDeNote;
        }
    }

    // On rajoute un petit "buffer" de 2 secondes (2000 ms)
    // pour que la dernière note ait le temps de monter jusqu'en haut de l'écran.
    m_dureeTotaleMusique += 2000;
}

void FallingNotesWidget::startMusic(bool autoPlayAudio)
{
    m_autoPlayAudio = autoPlayAudio;
    m_isMusicPlaying = true;
    m_musicChrono.restart();

    //Réinitialisation du temps virtuel
    m_virtualTimeMs = 0;
    m_lastRealTimeMs = 0;

    // On réinitialise toutes les notes
    for(VisualNote& note : m_partition) {
        note.audioStarted = false;
        note.audioStopped = false;
        note.hitIntervals.clear();
        note.waitCheckPassed = false;
    }
}

void FallingNotesWidget::stopMusic()
{
    m_isMusicPlaying = false;
}

// ==========================================
// MÉCANIQUES EXISTANTES (Frappe des touches)
// ==========================================

void FallingNotesWidget::setNoteActive(int index, bool active)
{
    if (index < 0 || index >= m_numNotes) return;

    // On met à jour l'état de notre clavier virtuel interne
    m_keyStates[index] = active;

    // --- 1. GESTION DE TES TRACES LORS DU JEU LIBRE ---
    // Les touches montantes ne s'activent QUE SI la musique ne joue pas !
    if (!m_isMusicPlaying) {
        if (active) {
            NoteBlock newBlock;
            newBlock.noteIndex = index;
            newBlock.yBottom = height();
            newBlock.yTop = height();
            newBlock.isAlive = true;
            m_activeBlocks.append(newBlock);
        } else {
            for (int i = m_activeBlocks.size() - 1; i >= 0; --i) {
                if (m_activeBlocks[i].noteIndex == index && m_activeBlocks[i].isAlive) {
                    m_activeBlocks[i].isAlive = false;
                    break;
                }
            }
        }
    }
}

// ==========================================
// BOUCLE DE RENDU ET DESSIN
// ==========================================

void FallingNotesWidget::updateAnimation()
{
    // 1. Animation des traces (Jeu libre uniquement)
    if (!m_isMusicPlaying)
    {
        for (int i = 0; i < m_activeBlocks.size(); ++i) {
            m_activeBlocks[i].yTop -= m_scrollSpeed;
            if (!m_activeBlocks[i].isAlive) {
                m_activeBlocks[i].yBottom -= m_scrollSpeed;
            } else {
                m_activeBlocks[i].yBottom = height();
            }
        }
        for (int i = m_activeBlocks.size() - 1; i >= 0; --i) {
            if (m_activeBlocks[i].yBottom < 0) m_activeBlocks.removeAt(i);
        }
    }

    // 2. ENREGISTREMENT DE LA PROGRESSION ET LECTURE AUDIO
    if (m_isMusicPlaying)
    {
        // ======================================================
        // GESTION DU TEMPS VIRTUEL
        // ======================================================
        qint64 realTimeNow = m_musicChrono.elapsed();
        qint64 deltaMs = realTimeNow - m_lastRealTimeMs;
        m_lastRealTimeMs = realTimeNow;

        bool isPausedForWait = false;

        // Si le mode attente est activé ET qu'on ne joue pas en pré-écoute
        if (m_waitMode && !m_autoPlayAudio) {
            for (int i = 0; i < m_partition.size(); ++i) {
                VisualNote& note = m_partition[i];

                // Si on a atteint le temps d'une note mais qu'elle n'est pas encore jouée
                if (!note.waitCheckPassed && m_virtualTimeMs >= note.startTimeMs) {

                    isPausedForWait = true;             // On fige le temps !
                    m_virtualTimeMs = note.startTimeMs; // On aligne pile sur la note

                    // Si le joueur appuie ENFIN sur la bonne touche :
                    if (m_keyStates[note.toucheIndex]) {
                        note.waitCheckPassed = true; // C'est bon, on la valide !
                    }
                }
            }
        }

        // Si on ne doit pas attendre (ou qu'on a validé la touche), le temps virtuel avance
        if (!isPausedForWait) {
            m_virtualTimeMs += deltaMs;
        }
        // ======================================================

        // VÉRIFICATION DE LA FIN DE LA MUSIQUE (avec le temps virtuel)
        if (m_virtualTimeMs > m_dureeTotaleMusique) {
            stopMusic();          // Fait exactement comme si tu cliquais sur Stop
            emit musicFinished(); // (Optionnel) Prévient PolyOrgueStudio
            return;               // On sort de la fonction, la musique est finie !
        }

        // ON BOUCLE SUR CHAQUE NOTE
        for (int i = 0; i < m_partition.size(); ++i) {
            VisualNote& note = m_partition[i];

            // --- A. GESTION VISUELLE (Les réussites vertes) ---
            // On utilise m_virtualTimeMs à la place de currentTime
            if (m_virtualTimeMs >= note.startTimeMs - 100 && m_virtualTimeMs <= note.startTimeMs + note.durationMs + 100) {
                if (m_keyStates[note.toucheIndex]) {
                    qint64 recordTime = qMax(m_virtualTimeMs, note.startTimeMs);
                    recordTime = qMin(recordTime, note.startTimeMs + note.durationMs);

                    if (note.hitIntervals.isEmpty() || recordTime - note.hitIntervals.last().end > 35) {
                        note.hitIntervals.append({recordTime, recordTime});
                    } else {
                        note.hitIntervals.last().end = recordTime;
                    }
                }
            }

            // --- B. LECTURE AUDIO AUTOMATIQUE ---
            if (m_autoPlayAudio) {
                // 1. Début de la note
                if (!note.audioStarted && m_virtualTimeMs >= note.startTimeMs) {
                    note.audioStarted = true;
                    emit autoPlayNote(note.toucheIndex, true);
                }

                // 2. Fin de la note
                if (!note.audioStopped && m_virtualTimeMs >= (note.startTimeMs + note.durationMs)) {
                    note.audioStopped = true;
                    emit autoPlayNote(note.toucheIndex, false);
                }
            }

        } // Fin de la boucle for
    } // Fin du mode musique

    update(); // Demande de redessiner l'écran
}

void FallingNotesWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int spacing = 5;
    float w = (static_cast<float>(width()) - (m_numNotes + 1) * spacing) / m_numNotes;

    // Lignes de couloirs
    painter.setPen(QPen(QColor("#333333"), 1, Qt::DashLine));
    for(int i = 1; i < m_numNotes; ++i) {
        float lineX = i * (w + spacing) + spacing / 2.0f;
        painter.drawLine(QPointF(lineX, 0), QPointF(lineX, height()));
    }

    m_hitLineY = height() - 30.0f; // On remonte légèrement la ligne pour mieux la voir

    // --- 1. DESSIN DE LA PARTITION QUI TOMBE ---
    if (m_isMusicPlaying) {
        qint64 currentTime = m_virtualTimeMs;
        float pixelsPerMs = m_scrollSpeed / 16.0f;

        for (const VisualNote& note : m_partition) {
            float yBottom = m_hitLineY - ((note.startTimeMs - currentTime) * pixelsPerMs);
            float h = note.durationMs * pixelsPerMs;
            float yTop = yBottom - h;

            if (yTop < height() && yBottom > 0) {
                float x = spacing + note.toucheIndex * (w + spacing);

                // A. On coupe la note en deux au niveau de la ligne de frappe
                if (yBottom <= m_hitLineY) {
                    // Toute la note est dans le futur (Jaune)
                    painter.setBrush(QColor("#e1b12c"));
                    painter.setPen(Qt::NoPen);
                    painter.drawRoundedRect(QRectF(x, yTop, w, h), 4, 4);
                } else if (yTop >= m_hitLineY) {
                    // Toute la note est dans le passé et n'a pas été validée (Rouge)
                    painter.setBrush(QColor("#e84118"));
                    painter.setPen(Qt::NoPen);
                    painter.drawRoundedRect(QRectF(x, yTop, w, h), 4, 4);
                } else {
                    // La note est à cheval sur la ligne !
                    // 1. Partie passée = Rouge par défaut
                    painter.setBrush(QColor("#e84118"));
                    painter.drawRoundedRect(QRectF(x, m_hitLineY, w, yBottom - m_hitLineY), 4, 4);
                    // 2. Partie dans le futur = Jaune
                    painter.setBrush(QColor("#e1b12c"));
                    painter.drawRoundedRect(QRectF(x, yTop, w, m_hitLineY - yTop), 4, 4);
                }

                // B. DESSINER LES MORCEAUX RÉUSSIS (Vert) par dessus le Rouge !
                painter.setBrush(QColor("#00FF00")); // Vert néon
                for (const VisualNote::HitInterval& interval : note.hitIntervals) {
                    float intBottom = m_hitLineY - ((interval.start - currentTime) * pixelsPerMs);
                    float intTop = m_hitLineY - ((interval.end - currentTime) * pixelsPerMs);

                    // Sécurité : le vert ne dessine que dans la partie "passée"
                    if (intBottom > m_hitLineY) {
                        if (intTop < m_hitLineY) intTop = m_hitLineY;
                        painter.drawRoundedRect(QRectF(x, intTop, w, intBottom - intTop), 4, 4);
                    }
                }
            }
        }
        if (!m_autoPlayAudio) {
            painter.setPen(QPen(QColor("#ffffff"), 3));
            painter.drawLine(0, m_hitLineY, width(), m_hitLineY);
        }
    }
    // --- 2. DESSIN DU JEU LIBRE ---
    else {
        for (const NoteBlock& block : m_activeBlocks) {
            float x = spacing + block.noteIndex * (w + spacing);
            float h = block.yBottom - block.yTop;
            if (h < 4.0f) h = 4.0f;

            painter.setBrush(block.isAlive ? QColor(0, 255, 0, 150) : QColor(46, 204, 113, 150));
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(QRectF(x, block.yTop, w, h), 4, 4);
        }
    }
}
