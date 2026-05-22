#ifndef NOTEVISUALIZER_H
#define NOTEVISUALIZER_H

#include <QWidget>
#include <QVector>
#include <QPaintEvent>
#include <QPainter>

//Widget d'affichage de l'état physique des touches (enfoncé/relâché)
class NoteVisualizer : public QWidget {
    Q_OBJECT
public:
    explicit NoteVisualizer(int numNotes = 6, QWidget *parent = nullptr);

public slots:
    // Met à jour l'état visuel d'une touche spécifique
    void setNoteActive(int index, bool active);

protected:
    // Routine d'affichage graphique Qt
    void paintEvent(QPaintEvent *event) override;

private:
    // Nombre total de touches gérées par le widget
    int m_numNotes;

    // État en temps réel de chaque touche (true = activée)
    QVector<bool> m_noteStates;
};

#endif // NOTEVISUALIZER_H
