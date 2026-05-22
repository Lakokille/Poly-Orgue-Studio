#ifndef INSTRUMENTLIBRARY_H
#define INSTRUMENTLIBRARY_H

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QList>
#include "soundenginemanager.h"

//Fenêtre de gestion de la bibliothèque d'instruments
class InstrumentLibrary : public QDialog {
    Q_OBJECT

public:
    explicit InstrumentLibrary(SoundEngineManager* manager, QWidget *parent);

    //Sélectionne l'instrument utilisé
    void setInstrumentActif(int waveType);

signals:
    // Renvoie l'index de l'instrument choisi
    void instrumentSelected(int indexInstrument);

private slots:
    // Confirme la sélection et émet le signal
    void validerSelection();
    void onSelectionChanged();

    // Actualise l'affichage après une modification
    void rafraichirListe();

    // --- Actions des boutons ---
    void onBtnAjouter();
    void onBtnSupprimer();
    void onBtnReset();
    void onBtnEdit();
    void onBtnSave();
    void onBtnOpen();

private:
    // Lien vers le moteur audio
    SoundEngineManager* m_manager;

    // Éléments de l'interface utilisateur
    QListWidget *m_listWidget;
    QPushButton *m_btnAjouter;
    QPushButton *m_btnSelect;
    QPushButton *m_btnSupprimer;
    QPushButton *m_btnReset;
    QPushButton *m_btnEdit;
    QPushButton *m_btnSave;
    QPushButton *m_btnOpen;
};

#endif // INSTRUMENTLIBRARY_H
