#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QObject>
#include <QStringList>

class GameEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool hasSaves READ hasSaves NOTIFY hasSavesChanged)
    Q_PROPERTY(int audioVolume READ audioVolume WRITE setAudioVolume NOTIFY audioVolumeChanged)
    Q_PROPERTY(QString gameState READ gameState NOTIFY gameStateChanged)
    Q_PROPERTY(QString currentSpeaker READ currentSpeaker NOTIFY currentSpeakerChanged)
    Q_PROPERTY(QString currentDialogue READ currentDialogue NOTIFY currentDialogueChanged)
    Q_PROPERTY(int currentLineIndex READ currentLineIndex NOTIFY currentLineIndexChanged)
    Q_PROPERTY(int totalLines READ totalLines NOTIFY totalLinesChanged)

public:
    explicit GameEngine(QObject *parent = nullptr);

    bool hasSaves() const { return m_hasSaves; }
    int audioVolume() const { return m_audioVolume; }
    QString gameState() const { return m_gameState; }
    QString currentSpeaker() const { return m_currentSpeaker; }
    QString currentDialogue() const { return m_currentDialogue; }
    int currentLineIndex() const { return m_currentLineIndex; }
    int totalLines() const { return m_totalLines; }

public slots:
    void startNewGame();
    void loadGame();
    void openSettings();
    void closeSettings();
    void backToMenu();
    void exitGame();
    void setAudioVolume(int volume);
    void nextDialogue();

signals:
    void hasSavesChanged();
    void audioVolumeChanged();
    void gameStateChanged();
    void currentSpeakerChanged();
    void currentDialogueChanged();
    void currentLineIndexChanged();
    void totalLinesChanged();

private:
    bool m_hasSaves = false;
    int m_audioVolume = 50;
    QString m_gameState = "menu"; // menu, playing, settings

    // Диалоги
    QString m_currentSpeaker = "";
    QString m_currentDialogue = "";
    int m_currentLineIndex = 0;
    int m_totalLines = 0;

    struct DialogueLine
    {
        QString speaker;
        QString text;
    };
    QList<DialogueLine> m_dialogueLines;

    void checkForSaves();
    void loadTestDialogue();
    void updateCurrentDialogue();
};

#endif // GAMEENGINE_H