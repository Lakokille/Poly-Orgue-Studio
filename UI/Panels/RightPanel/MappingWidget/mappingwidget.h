#ifndef MAPPINGWIDGET_H
#define MAPPINGWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QList>
#include <QLabel>
#include <QPushButton>
#include <QMenu>
#include "presetwidget.h"

// Inclusions pour la gestion des fichiers et du format JSON
#include <QFileDialog>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

//Widget de configuration du mapping global (assignation des notes aux touches)
class MappingWidget : public QWidget {
    Q_OBJECT
public:
    explicit MappingWidget(QWidget *parent = nullptr);

    // Retourne toute la configuration actuelle
    QList<QList<NoteAssignee>> getToutLeMapping() const { return m_uiMappings; }

signals:
    // Transmet les nouvelles notes d'une touche spécifique au moteur audio
    void mappingUpdated(int indexTouche, QList<NoteAssignee> notes);

    // Indique une modification pour déclencher la sauvegarde
    void mappingChanged();

public slots:
    // Remplace le mapping par le mapping chargé
    void chargerMappingComplet(const QList<QList<NoteAssignee>>& nouveauMapping);

    // Assigne un groupe de notes ou un accord à une touche précise
    void assignNotesToKey(int keyId, const QList<NoteAssignee>& notes);

    // Exporte la configuration actuelle dans un fichier JSON
    void sauvegarderMappingFichier();

    // Charge une configuration depuis un fichier JSON
    void ouvrirMappingFichier();

private:
    // --- Structure de la fenêtre ---
    QVBoxLayout *m_mainLayout;

    // Stockage mémoire des notes assignées (une liste par touche)
    QList<QList<NoteAssignee>> m_uiMappings;

    // Conteneurs graphiques des lignes de touches (pour afficher les bulles)
    QList<QHBoxLayout*> m_tagsLayouts;

    // Ajoute visuellement une note sur la ligne d'une touche
    void ajouterNoteUI(int indexTouche, QString nomNote, float frequence);

    // Supprime une note de la mémoire et retire son bouton
    void supprimerNoteUI(int indexTouche, NoteAssignee note, QPushButton* boutonVisuel);

    // Actualise le rendu complet d'une ligne spécifique
    void actualiserAffichageLigne(int indexTouche);

    // Force le redessin d'une ligne après une modification
    void rafraichirLigne(int index);
};

#endif // MAPPINGWIDGET_H
