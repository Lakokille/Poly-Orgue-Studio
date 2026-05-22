#ifndef RIGHTPANEL_H
#define RIGHTPANEL_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>
#include "MappingWidget.h"
#include "presetwidget.h"
#include "chordbankwidget.h"
#include "musicwidget.h"

//Panneau latéral droit (Gestion des mappings, préréglages, accords et musiques)
class RightPanel : public QWidget {
    Q_OBJECT
public:
    explicit RightPanel(QWidget *parent = nullptr);

    //--GETTERS--//
    MappingWidget* getMappingWidget() const { return m_MappingWidget; }
    PresetWidget* getPresetWidget() const { return m_PresetWidget; }
    MusicWidget* getMusicWidget() const { return m_MusicWidget; }
    ChordBankWidget* getChordWidget() const { return m_ChordBankWidget; }

public slots:
    // Affiche ou masque les sections correspondantes de l'interface
    void setPresetVisible(bool visible) { m_PresetWidget->setVisible(visible); }
    void setMappingVisible(bool visible) { m_MappingWidget->setVisible(visible); }
    void setChordsVisible(bool visible) { m_ChordBankWidget->setVisible(visible); }

signals:
    // Transmet les notes au moteur audio pour une écoute temporaire
    void playPreviewRequested(const QList<NoteAssignee>& notes);

private:
    // --- Sous-widgets principaux ---
    MappingWidget *m_MappingWidget;
    PresetWidget *m_PresetWidget;
    ChordBankWidget *m_ChordBankWidget;
    MusicWidget *m_MusicWidget;

    // --- Gestion visuelle des accords ---
    QWidget *m_chordsContainer;
    QList<QPushButton*> m_chordPlayButtons;
    QList<QPushButton*> m_chordAddButtons;
};

#endif // RIGHTPANEL_H
