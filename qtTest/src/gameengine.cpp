#include "gameengine.h"
#include <QGuiApplication>
#include <QDebug>

GameEngine::GameEngine(QObject *parent) : QObject(parent)
{
    checkForSaves();
    loadTestDialogue();
}

void GameEngine::checkForSaves()
{
    m_hasSaves = false;
    emit hasSavesChanged();
}

void GameEngine::loadTestDialogue()
{
    // Тестовые диалоги
    m_dialogueLines.clear();
    m_dialogueLines.append(DialogueLine{"Герой", "Я проснулся в странной комнате..."});
    m_dialogueLines.append(DialogueLine{"Герой", "Где я? Что здесь произошло?"});
    m_dialogueLines.append(DialogueLine{"???", "Ты наконец-то очнулся."});
    m_dialogueLines.append(DialogueLine{"Герой", "Кто ты? Что тебе нужно?"});
    m_dialogueLines.append(DialogueLine{"Незнакомец", "Я тот, кто поможет тебе выбраться отсюда."});
    m_dialogueLines.append(DialogueLine{"Незнакомец", "Но сначала тебе нужно найти ключ."});
    m_dialogueLines.append(DialogueLine{"Герой", "Ключ? От чего?"});
    m_dialogueLines.append(DialogueLine{"Незнакомец", "От двери. Иначе ты останешься здесь навсегда."});
    m_dialogueLines.append(DialogueLine{"", "=== Конец демо-версии ==="});

    m_totalLines = m_dialogueLines.size();
    m_currentLineIndex = 0;
    emit totalLinesChanged();

    updateCurrentDialogue();
}

void GameEngine::updateCurrentDialogue()
{
    if (m_currentLineIndex >= 0 && m_currentLineIndex < m_dialogueLines.size())
    {
        m_currentSpeaker = m_dialogueLines[m_currentLineIndex].speaker;
        m_currentDialogue = m_dialogueLines[m_currentLineIndex].text;
    }
    else
    {
        m_currentSpeaker = "";
        m_currentDialogue = "";
    }
    emit currentSpeakerChanged();
    emit currentDialogueChanged();
    emit currentLineIndexChanged();
}

void GameEngine::startNewGame()
{
    qDebug() << "Starting new game...";
    m_currentLineIndex = 0;
    updateCurrentDialogue();
    m_gameState = "playing";
    emit gameStateChanged();
}

void GameEngine::loadGame()
{
    qDebug() << "Loading game...";
}

void GameEngine::openSettings()
{
    m_gameState = "settings";
    emit gameStateChanged();
}

void GameEngine::closeSettings()
{
    m_gameState = "menu";
    emit gameStateChanged();
}

void GameEngine::backToMenu()
{
    m_gameState = "menu";
    emit gameStateChanged();
}

void GameEngine::exitGame()
{
    QGuiApplication::quit();
}

void GameEngine::setAudioVolume(int volume)
{
    if (m_audioVolume != volume)
    {
        m_audioVolume = volume;
        emit audioVolumeChanged();
    }
}

void GameEngine::nextDialogue()
{
    if (m_currentLineIndex < m_dialogueLines.size() - 1)
    {
        m_currentLineIndex++;
        updateCurrentDialogue();
    }
    else
    {
        // Диалог закончился
        m_currentSpeaker = "";
        m_currentDialogue = "Нажмите 'Меню' чтобы вернуться в главное меню";
        emit currentSpeakerChanged();
        emit currentDialogueChanged();
    }
}