QT += widgets
QT += core gui serialport

TARGET = PolyOrgueStudio

RC_ICONS = PolyOrgueLogo.ico

HEADERS += \
    Audio/SoundEngineManager/SoundEngine/miniaudio.h \
    Audio/SoundEngineManager/SoundEngine/Synthetiseur.h \
    Audio/SoundEngineManager/soundenginemanager.h \
    Hardware/serialmanager.h \
    UI/MenuBar/instrumentlibrary.h \
    UI/MenuBar/instrumenteditor.h \
    UI/MenuBar/settingsdialog.h \
    UI/Panels/LeftPanel/leftpanel.h \
    UI/Panels/MiddlePanel/middlepanel.h \
    UI/Panels/MiddlePanel/NoteVisualizer/notevisualizer.h \
    UI/Panels/MiddlePanel/FallingNotesWidget/fallingnoteswidget.h \
    UI/Panels/RightPanel/rightpanel.h \
    UI/Panels/RightPanel/MappingWidget/mappingwidget.h \
    UI/Panels/RightPanel/ChordBankWidget/chordbankwidget.h \
    UI/Panels/RightPanel/ChordBankWidget/KeySelectionDialog/keyselectiondialog.h \
    UI/Panels/RightPanel/MappingWidget/NoteSelectionDialog/noteselectiondialog.h \
    UI/Panels/RightPanel/PresetWidget/presetwidget.h \
    UI/Panels/RightPanel/MusicWidget/musicwidget.h \
    UI/Panels/RightPanel/MusicWidget/EditMusicWidget/editmusicwidget.h \
    Core/polyorguestudio.h


SOURCES += \
    Audio/SoundEngineManager/SoundEngine/Synthetiseur.cpp \
    Audio/SoundEngineManager/soundenginemanager.cpp \
    Hardware/serialmanager.cpp \
    UI/MenuBar/instrumentlibrary.cpp \
    UI/MenuBar/instrumenteditor.cpp \
    UI/MenuBar/settingsdialog.cpp \
    UI/Panels/LeftPanel/leftpanel.cpp \
    UI/Panels/MiddlePanel/middlepanel.cpp \
    UI/Panels/MiddlePanel/NoteVisualizer/notevisualizer.cpp \
    UI/Panels/MiddlePanel/FallingNotesWidget/fallingnoteswidget.cpp \
    UI/Panels/RightPanel/rightpanel.cpp \
    UI/Panels/RightPanel/MappingWidget/mappingwidget.cpp \
    UI/Panels/RightPanel/ChordBankWidget/chordbankwidget.cpp \
    UI/Panels/RightPanel/ChordBankWidget/KeySelectionDialog/keyselectiondialog.cpp \
    UI/Panels/RightPanel/MappingWidget/NoteSelectionDialog/noteselectiondialog.cpp \
    UI/Panels/RightPanel/PresetWidget/presetwidget.cpp \
    UI/Panels/RightPanel/MusicWidget/musicwidget.cpp \
    UI/Panels/RightPanel/MusicWidget/EditMusicWidget/editmusicwidget.cpp \
    Core/polyorguestudio.cpp \
    Core/main.cpp



RESOURCES += \
    logo.qrc

CONFIG(release, debug|release) {
    DEFINES += QT_NO_DEBUG_OUTPUT
}

# Permet à Qt de chercher les fichiers .h dans ces dossiers
INCLUDEPATH += \
    $$PWD/Core \
    $$PWD/UI/Panels/LeftPanel \
    $$PWD/UI/Panels/MiddlePanel \
    $$PWD/UI/Panels/MiddlePanel/NoteVisualizer \
    $$PWD/UI/Panels/MiddlePanel/FallingNotesWidget \
    $$PWD/UI/Panels/RightPanel \
    $$PWD/UI/Panels/RightPanel/ChordBankWidget \
    $$PWD/UI/Panels/RightPanel/ChordBankWidget\KeySelectionDialog \
    $$PWD/UI/Panels/RightPanel/MappingWidget \
    $$PWD/UI/Panels/RightPanel/MappingWidget/NoteSelectionDialog \
    $$PWD/UI/Panels/RightPanel/PresetWidget \
    $$PWD/UI/Panels/RightPanel/MusicWidget\
    $$PWD/UI/Panels/RightPanel/MusicWidget/EditMusicWidget\
    $$PWD/UI/MenuBar \
    $$PWD/Hardware \
    $$PWD/Audio/SoundEngineManager \
    $$PWD/Audio/SoundEngineManager/SoundEngine


QMAKE_CXXFLAGS += -Wunused-function
