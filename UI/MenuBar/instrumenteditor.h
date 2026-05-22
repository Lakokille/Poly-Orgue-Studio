#ifndef INSTRUMENTEDITOR_H
#define INSTRUMENTEDITOR_H

#include <QDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include "Synthetiseur.h"

//Fenêtre de configuration d'un instrument
class InstrumentEditor : public QDialog {
    Q_OBJECT

public:
    // Initialise l'interface avec les données de l'instrument ciblé
    explicit InstrumentEditor(const Instrument& instrument, QWidget *parent = nullptr);

signals:
    // Transmet la nouvelle configuration après validation
    void instrumentApplique(Instrument instrumentModifie);

private slots:
    // --- Actions utilisateur ---

    // Sauvegarde les champs et émet le signal de validation
    void appliquerModifications();

    // Gère le grisage du temps de maintien si infini
    void onSustainToggled(bool checked);

    // Affiche le champ de réglage pour l'harmonique suivante
    void ajouterHarmonique();

    // Masque le champ de réglage de la dernière harmonique
    void retirerHarmonique();

private:
    // État initial de l'instrument
    Instrument m_instrumentOriginal;

    // --- Paramètres généraux ---
    QLineEdit *m_nomEdit;
    QCheckBox *m_detuningCheck;
    QComboBox *m_formatCombo;

    // --- Enveloppe temporelle ---
    QCheckBox *m_sustainCheck;
    QSpinBox *m_sustainTimeEdit;
    QDoubleSpinBox *m_attackEdit;
    QDoubleSpinBox *m_releaseEdit;

    // --- Modélisation sonore ---

    // Compteur d'harmoniques affichées à l'écran
    int m_nombreHarmoniquesVisibles = 1;

    // Conteneurs graphiques pour chaque harmonique
    QWidget *m_lignesHarmoniques[8];

    // Champs de saisie des amplitudes
    QDoubleSpinBox *m_valeursHarmoniques[8];

    // Bouton de validation
    QPushButton *m_btnApply;
};

#endif // INSTRUMENTEDITOR_H
