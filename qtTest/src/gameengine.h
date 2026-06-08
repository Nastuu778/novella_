#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QObject>
#include <QString>
#include <QList>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QVariantList>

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
    Q_PROPERTY(QString currentChapter READ currentChapter NOTIFY currentChapterChanged)
    Q_PROPERTY(QString currentScene READ currentScene NOTIFY currentSceneChanged)
    Q_PROPERTY(bool choiceVisible READ choiceVisible NOTIFY choiceVisibleChanged)
    Q_PROPERTY(QString choiceOption1 READ choiceOption1 NOTIFY choiceVisibleChanged)
    Q_PROPERTY(QString choiceOption2 READ choiceOption2 NOTIFY choiceVisibleChanged)
    Q_PROPERTY(QString choiceQuestion READ choiceQuestion NOTIFY choiceVisibleChanged)
    Q_PROPERTY(QVariantList savesList READ savesList NOTIFY savesListChanged)
    Q_PROPERTY(QString currentBackground READ currentBackground NOTIFY currentBackgroundChanged)
    Q_PROPERTY(QString currentCharacter READ currentCharacter NOTIFY currentCharacterChanged)
    Q_PROPERTY(bool isMiniGameActive READ isMiniGameActive NOTIFY isMiniGameActiveChanged)
    Q_PROPERTY(QString miniGameItem READ miniGameItem NOTIFY miniGameItemChanged)
    Q_PROPERTY(int itemX READ itemX NOTIFY miniGameItemChanged)
    Q_PROPERTY(int itemY READ itemY NOTIFY miniGameItemChanged)
    Q_PROPERTY(int itemWidth READ itemWidth NOTIFY miniGameItemChanged)
    Q_PROPERTY(int itemHeight READ itemHeight NOTIFY miniGameItemChanged)

public:
    explicit GameEngine(QObject *parent = nullptr);

    bool hasSaves() const { return m_hasSaves; }
    int audioVolume() const { return m_audioVolume; }
    QString gameState() const { return m_gameState; }
    QString currentSpeaker() const { return m_currentSpeaker; }
    QString currentDialogue() const { return m_currentDialogue; }
    int currentLineIndex() const { return m_currentLineIndex; }
    int totalLines() const { return m_totalLines; }
    QString currentChapter() const { return m_currentChapter; }
    QString currentScene() const { return m_currentScene; }
    bool choiceVisible() const { return m_choiceVisible; }
    QString choiceOption1() const { return m_choiceOption1; }
    QString choiceOption2() const { return m_choiceOption2; }
    QString choiceQuestion() const { return m_choiceQuestion; }
    QVariantList savesList() const { return m_savesList; }
    QString currentBackground() const { return m_currentBackground; }
    QString currentCharacter() const { return m_currentCharacter; }
    bool isMiniGameActive() const { return m_isMiniGameActive; }
    QString miniGameItem() const { return m_miniGameItem; }
    int itemX() const { return m_itemX; }
    int itemY() const { return m_itemY; }
    int itemWidth() const { return m_itemWidth; }
    int itemHeight() const { return m_itemHeight; }

public slots:
    void startNewGame();
    void loadGame(int saveIndex);
    void openSettings();
    void closeSettings();
    void backToMenu();
    void exitGame();
    void setAudioVolume(int volume);
    void nextDialogue();
    void saveGame();
    void makeChoice(int optionIndex);
    void showLoadScreen();
    void deleteSave(int saveIndex);
    void finishMiniGame();

signals:
    void hasSavesChanged();
    void audioVolumeChanged();
    void gameStateChanged();
    void currentSpeakerChanged();
    void currentDialogueChanged();
    void currentLineIndexChanged();
    void totalLinesChanged();
    void currentChapterChanged();
    void currentSceneChanged();
    void choiceVisibleChanged();
    void savesListChanged();
    void currentBackgroundChanged();
    void currentCharacterChanged();
    void isMiniGameActiveChanged();
    void miniGameItemChanged();

private:
    bool m_hasSaves = false;
    int m_audioVolume = 50;
    QString m_gameState = "menu";

    QString m_currentSpeaker = "";
    QString m_currentDialogue = "";
    int m_currentLineIndex = 0;
    int m_totalLines = 0;
    QString m_currentChapter = "";
    QString m_currentScene = "";

    bool m_choiceVisible = false;
    QString m_choiceOption1 = "";
    QString m_choiceOption2 = "";
    QString m_choiceQuestion = "";

    QVariantList m_savesList;

    struct DialogueLine
    {
        QString speaker;
        QString text;
    };
    QList<DialogueLine> m_dialogueLines;

    struct Scene
    {
        int id;
        QString title;
        QList<DialogueLine> dialogues;
    };

    struct Chapter
    {
        int id;
        QString title;
        QList<Scene> scenes;
    };

    QList<Chapter> m_chapters;
    int m_currentChapterIndex = 0;
    int m_currentSceneIndex = 0;
    int m_endingChoice = 0;
    QString m_currentBackground = "";
    QString m_currentCharacter = "";
    void updateCharacter();
    QString analyzeEmotion(const QString &speaker, const QString &text);
    void updateBackground();

    void checkForSaves();
    void loadStoryStructure();
    void updateCurrentDialogue();
    void loadScene(int sceneIndex, int startLine = 0);
    void triggerChoice(const QString &opt1, const QString &opt2);
    void updateSavesList();

    bool m_isMiniGameActive = false;
    QString m_miniGameItem = "";
    int m_itemX = 0;
    int m_itemY = 0;
    int m_itemWidth = 200;
    int m_itemHeight = 200;

    void setupMiniGame(const QString &type);
};

#endif // GAMEENGINE_H