#include "KeySelectionDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

KeySelectionDialog::KeySelectionDialog(QWidget *parent)
    : QDialog(parent), m_selectedKeyId(-1)
{
    setWindowTitle("Assignation de l'accord");
    setModal(true); // Rend la fenêtre bloquante

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Un petit texte d'instruction
    QLabel *label = new QLabel("<b>Choisissez la touche à laquelle assigner cet accord :</b>", this);
    label->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(label);

    // Le conteneur horizontal pour les 6 touches
    QHBoxLayout *keysLayout = new QHBoxLayout();

    for (int i = 0; i < 6; ++i) {
        QPushButton *btnKey = new QPushButton(QString("Touche\n%1").arg(i + 1), this);

        // On leur donne un look de touche carrée ou rectangulaire
        btnKey->setFixedSize(80, 100);
        btnKey->setStyleSheet(
            "QPushButton {"
            "   background-color: #ecf0f1; "
            "   border: 2px solid #bdc3c7; "
            "   border-radius: 8px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background-color: #3498db; " // Devient bleu au survol
            "   color: white;"
            "}"
            );

        // Quand on clique sur une touche : on sauvegarde son ID et on ferme la fenêtre avec "Accept"
        connect(btnKey, &QPushButton::clicked, this, [=]() {
            m_selectedKeyId = i;
            accept(); // Ferme la boîte de dialogue en disant "C'est validé !"
        });

        keysLayout->addWidget(btnKey);
    }

    mainLayout->addLayout(keysLayout);

    // Optionnel : un bouton annuler au cas où l'utilisateur change d'avis
    QPushButton *btnCancel = new QPushButton("Annuler", this);
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    mainLayout->addWidget(btnCancel);
}

int KeySelectionDialog::getSelectedKeyId() const
{
    return m_selectedKeyId;
}
