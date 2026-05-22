#ifndef KEYSELECTIONDIALOG_H
#define KEYSELECTIONDIALOG_H

#include <QDialog>
#include <QPushButton>

//Fenêtre pour la sélection d'une touche (0 à 5)
class KeySelectionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit KeySelectionDialog(QWidget *parent = nullptr);

    //--GETTERS--//
    // Retourne l'identifiant de la touche choisie après validation
    int getSelectedKeyId() const;

private:
    // Identifiant de la touche sélectionnée (de 0 à 5)
    int m_selectedKeyId;
};

#endif // KEYSELECTIONDIALOG_H
