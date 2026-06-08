#include "gameengine.h"
#include <QGuiApplication>
#include <QDebug>
#include <QDir>
#include <QDirIterator>

GameEngine::GameEngine(QObject *parent) : QObject(parent)
{
    checkForSaves();
    loadStoryStructure();
}

void GameEngine::checkForSaves()
{
    QDir savesDir("saves");
    m_hasSaves = savesDir.exists() && !savesDir.entryList(QDir::Files).isEmpty();
    updateSavesList();
    emit hasSavesChanged();
}

void GameEngine::updateSavesList()
{
    m_savesList.clear();
    QDir savesDir("saves");
    if (!savesDir.exists())
        return;

    QStringList files = savesDir.entryList(QStringList() << "*.json", QDir::Files);
    for (const QString &file : files)
    {
        QFile f("saves/" + file);
        if (f.open(QIODevice::ReadOnly))
        {
            QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
            f.close();
            QJsonObject obj = doc.object();

            QVariantMap saveInfo;
            saveInfo["filename"] = file;
            saveInfo["chapter"] = obj["chapter"].toInt() + 1;
            saveInfo["scene"] = obj["scene"].toInt() + 1;
            saveInfo["line"] = obj["line"].toInt();
            saveInfo["endingChoice"] = obj["endingChoice"].toInt();
            saveInfo["chapterTitle"] = obj["chapterTitle"].toString();
            saveInfo["sceneTitle"] = obj["sceneTitle"].toString();

            m_savesList.append(saveInfo);
        }
    }
    emit savesListChanged();
}

void GameEngine::loadStoryStructure()
{
    m_chapters.clear();

    // === ГЛАВА 1 ===
    Chapter ch1;
    ch1.id = 1;
    ch1.title = "Глава 1";
    Scene s1_1;
    s1_1.id = 1;
    s1_1.title = "Сцена 1.1: Встреча под дождем";
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Дождливый летний вечер окутал город мягкой дымкой."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Под тусклым, мерцающим светом уличных фонарей, среди мокрого асфальта, стояла обычная картонная коробка."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Внутри неё, свернувшись калачиком, сидел темненький кот."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Мимо проходила девочка Мария."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Её шаг был тяжелым, а лицо выглядело болезненно бледным и грустным."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Пройдя мимо картонки она случайно её задела, да так что кот зашипел."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Девочка решила заглянуть в коробку."});
    s1_1.dialogues.append(DialogueLine{"Мария", "Ой... кто это тут прячется от дождя? Бедняжка, ты весь мокрый."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Она присела на корточки и достала из пакета баночку с влажным кормом."});
    s1_1.dialogues.append(DialogueLine{"Мария", "Хочешь покушать?"});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Аромат мгновенно привлек внимание кота."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Кот с радостью набросился на еду, жадно, но аккуратно съедая порцию."});
    s1_1.dialogues.append(DialogueLine{"Рассказчик", "Мария осторожно погладила его по мокрой шерстке."});
    s1_1.dialogues.append(DialogueLine{"Мария", "Какой же ты красивый и миленький... Прямо как маленький ночной принц."});
    s1_1.dialogues.append(DialogueLine{"Мария", "Тебе не стоит сидеть здесь под дождем."});
    ch1.scenes.append(s1_1);
    m_chapters.append(ch1);

    // === ГЛАВА 2 ===
    Chapter ch2;
    ch2.id = 2;
    ch2.title = "Глава 2";

    Scene s2_1;
    s2_1.id = 1;
    s2_1.title = "Сцена 2.1: Невероятное открытие";
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "В тот момент, когда Мария протянула руку, чтобы взять котика на руки, произошло нечто невероятное."});
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "Кончик хвоста и длинные усики кота начали ярко светиться голубоватым светом."});
    s2_1.dialogues.append(DialogueLine{"Светящийся кот", "Спасибо конечно за корм сударыня...но"});
    s2_1.dialogues.append(DialogueLine{"Светящийся кот", "В СЛЕДУЮЩИЙ РАЗ СМОТРИТЕ, ЧТО ПИНАЕТЕ!"});
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "Мария была в шоке."});
    s2_1.dialogues.append(DialogueLine{"Мария", "А-а-а! Ты... ты говоришь?!"});
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "Мария отшатнулась, но, посмотрев в большие, добрые и светящиеся глаза кота, её страх мгновенно сменился искренней радостью и любопытством."});
    s2_1.dialogues.append(DialogueLine{"Мария", "Ты говорящий кот! И ты светишься! Боже, это просто чудо."});
    s2_1.dialogues.append(DialogueLine{"Мария", "Ой, эм...Прости меня за моё поведение, день выдался не очень удачным."});
    s2_1.dialogues.append(DialogueLine{"Мария", "Давай я заглажу свою вину!"});
    s2_1.dialogues.append(DialogueLine{"Мария", "У меня дома есть корм намного вкуснее этого."});
    s2_1.dialogues.append(DialogueLine{"Светящийся кот", "Подождите, я еще не дал своего согласия... Ой!"});
    s2_1.dialogues.append(DialogueLine{"СИСТЕМА", "MINIGAME:click_cat"});
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "Не дав коту договорить, Мария бережно, но решительно подхватила его на руки и, прижав к себе, чтобы согреть, быстро зашагала в сторону своего дома."});
    s2_1.dialogues.append(DialogueLine{"Рассказчик", "Котик лишь растерянно моргал, пытаясь освоиться в новом положении. Ему пришлось скрыть своё сияние, чтобы не привлекать внимание."});
    ch2.scenes.append(s2_1);

    Scene s2_2;
    s2_2.id = 2;
    s2_2.title = "Сцена 2.2: Звездный перевозчик";
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Уже дома, в теплой комнате, Мария тщательно высушивала кота мягким полотенцем."});
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Кот выглядел довольным, но его усы выдавали легкое волнение."});
    s2_2.dialogues.append(DialogueLine{"Мария", "Так, теперь ты сухой и пушистый. Одним словом красавчик!"});
    s2_2.dialogues.append(DialogueLine{"Мария", "Но расскажи мне, откуда ты такой взялся? Как оказался на улице."});
    s2_2.dialogues.append(DialogueLine{"Мария", "И как тебя зовут?"});
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Кот встряхнул с себя последние капли воды и гордо сказал:"});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Моё имя Черныш Блестящий, я очень выдающийся космо-кот! Я работаю звездным перевозчиком в далеком космосе."});
    s2_2.dialogues.append(DialogueLine{"Мария", "Звездным перевозчиком? Звучит круто! Но как ты тут то оказался?"});
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Черныш немного смутившись сказал:"});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Ну в общем я ужасно устал от своей работы. Поэтому и решил прилететь на землю отдохнуть."});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Оформил отпуск и думал, что сейчас буду валяться и кайфовать. Но у вас тут совсем не почитают космо-котов. Я в шоке!"});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Никогда ещё мне не приходилось спать в чёртовой коробке!!!"});
    s2_2.dialogues.append(DialogueLine{"Мария", "Вхах, конечно не почитаем, мы даже не знаем о вашем существовании."});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Какой ужас..."});
    s2_2.dialogues.append(DialogueLine{"Мария", "А чего ты обратно то не улетишь?"});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Нужно поднакопить силы для такого долгого полёта, поэтому я и спал..."});
    s2_2.dialogues.append(DialogueLine{"Черныш", "А ТЫ МЕНЯ РАЗБУДИЛА!"});
    s2_2.dialogues.append(DialogueLine{"Мария", "Вхвхвхв"});
    s2_2.dialogues.append(DialogueLine{"Черныш", "Что тут смешного?!"});
    s2_2.dialogues.append(DialogueLine{"Мария", "Ничего-ничего...Просто ты очень милый."});
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Черныш подумал, что это какая-то насмешка и нахмурился."});
    s2_2.dialogues.append(DialogueLine{"Мария", "Ой, да ладно тебе! Давай так."});
    s2_2.dialogues.append(DialogueLine{"Мария", "Я устрою тебе отменный отдых, ты улетишь обратно домой хорошенько отдохнув и мы будем в расчёте!"});
    s2_2.dialogues.append(DialogueLine{"Рассказчик", "Кот кивнул."});
    ch2.scenes.append(s2_2);
    m_chapters.append(ch2);

    // === ГЛАВА 3 ===
    Chapter ch3;
    ch3.id = 3;
    ch3.title = "Глава 3";

    Scene s3_1;
    s3_1.id = 1;
    s3_1.title = "Сцена 3.1: Вкусный корм и мягкая постель";
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Мария достала чистую простыню из шкафа и свернула её калачиком."});
    s3_1.dialogues.append(DialogueLine{"Мария", "Присаживайтесь мистер Черныш!"});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Обнюхав покрывало, кот, размяв свои когти развалился на простыне."});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Пока Мария блестящими глазами смотрела на кота, Черныш осматривал комнату Марии."});
    s3_1.dialogues.append(DialogueLine{"Черныш", "А ты одна тут живёшь?"});
    s3_1.dialogues.append(DialogueLine{"Мария", "Нет конечно! С родителями. Они заботятся и опекают меня...."});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Лицо Марии резко изменилось после этих слов. А блестящие глаза потухли."});
    s3_1.dialogues.append(DialogueLine{"Мария", "Ладно, я пойду принесу тебе корм, о котором говорила."});
    s3_1.dialogues.append(DialogueLine{"СИСТЕМА", "MINIGAME:choose_food"});
    s3_1.dialogues.append(DialogueLine{"Мария", "Вот твоё угощение!"});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Кот, облизнувшись, начал поглощать корм с невероятной скоростью."});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Мария же в это время поглаживала кота по спинке с улыбкой на лице."});
    s3_1.dialogues.append(DialogueLine{"Рассказчик", "Закончив трапезу, котик заявил:"});
    s3_1.dialogues.append(DialogueLine{"Черныш", "Слушай, а у вас есть тут место где можно подышать свежим воздухом?"});
    s3_1.dialogues.append(DialogueLine{"Мария", "ДА! Я как раз шла в центральный парк, там после дождя прекрасный воздух."});
    s3_1.dialogues.append(DialogueLine{"Черныш", "Тогда пойдём туда!"});
    ch3.scenes.append(s3_1);

    Scene s3_2;
    s3_2.id = 2;
    s3_2.title = "Сцена 3.2: Магия!";
    s3_2.dialogues.append(DialogueLine{"Мария", "Идти туда далековато."});
    s3_2.dialogues.append(DialogueLine{"Мария", "Так что приготовься намочить лапки!"});
    s3_2.dialogues.append(DialogueLine{"Черныш", "А кто сказал что мы будем идти?"});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "Мария с недопониманием посмотрела на Черныша, а тот не понимал её удивления. Он с уверенностью встал и сказал:"});
    s3_2.dialogues.append(DialogueLine{"Черныш", "Положи руку мне на голову и представь куда хочешь пойти."});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "Мария так и сделала. Как только она коснулась мордашки котика, его усы и хвостик вновь засияли."});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "Но не успела Мария снова удивиться этому сиянию, как тут произошло ещё одно чудо."});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "Черныш зевнул и тут же появился сияющий портал, который так и говорил:"});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "\"Войдите\""});
    s3_2.dialogues.append(DialogueLine{"Черныш", "Ну чтож, отправляемся в путь!"});
    s3_2.dialogues.append(DialogueLine{"Мария", "Ничего себе, пошли скорее!"});
    s3_2.dialogues.append(DialogueLine{"Рассказчик", "Войдя в портал они тут же очутились в парке на мокрой траве под светом только показавшейся луны."});
    ch3.scenes.append(s3_2);

    Scene s3_3;
    s3_3.id = 3;
    s3_3.title = "Сцена 3.3: Обещание под звездами";
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Мария легла на землю и начала рассматривать звездное небо, пробивающееся сквозь облака."});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Черныш прилёг рядом с Марией."});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Они долго рассматривали звёзды пока Мария не заговорила."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Знаешь, Черныш, мне так нравятся звёзды. Я так завидую тебе, что ты можешь прилететь к ним поближе и вообще летать свободно по космосу."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Это же просто волшебно!"});
    s3_3.dialogues.append(DialogueLine{"Черныш", "Но вы люди тоже начали покорять космос. Разве нет?"});
    s3_3.dialogues.append(DialogueLine{"Мария", "Вхахах, ты что Черныш. Чтобы слетать в космос нужно много учится и хорошо физически подготовится."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Мне такое точно не светит."});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Воцарилась тишина, которую Черныш прервал своим чихом."});
    s3_3.dialogues.append(DialogueLine{"Черныш", "Ой, похоже мои силы восстановились, мне нужно улетать домой."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Погоди минутку!"});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Мария сняла со своих волос резинку."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Вот держи! Это мой подарок для тебя. Будешь вспоминать обо мне, когда тебе будет грустно."});
    s3_3.dialogues.append(DialogueLine{"СИСТЕМА", "MINIGAME:take_rubber"});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Черныш был в восторге, хоть и не подавал виду. Он надел эту резиночку себе на лапку, ему она отлично подошла."});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "После такого у него тоже появилось желание сделать Марии подарок."});
    s3_3.dialogues.append(DialogueLine{"СИСТЕМА", "CHOICE:Подарить падающую звезду:Подарить созвездие"});
    s3_3.dialogues.append(DialogueLine{"Черныш", "Мария, в память о нашей встрече я тоже подарю тебе подарок, только сейчас у меня не настолько высокое звание, чтобы такое сделать."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Ого. Звучит интригующе! А что это?"});
    s3_3.dialogues.append(DialogueLine{"Черныш", "Это секрет! Подожди немного, через пару лет я вернусь."});
    s3_3.dialogues.append(DialogueLine{"Рассказчик", "Не успела Мария сказать слова прощания, как глаза котика засветились и он улетел высоко-высоко к звёздам."});
    s3_3.dialogues.append(DialogueLine{"Мария", "Пару лет, да..."});
    ch3.scenes.append(s3_3);
    m_chapters.append(ch3);

    // === ГЛАВА 4 (Эпилог зависит от выбора!) ===
    Chapter ch4;
    ch4.id = 4;
    ch4.title = "Глава 4";
    Scene s4_1;
    s4_1.id = 1;
    s4_1.title = "Сцена 4.1: Эпилог";
    s4_1.dialogues.append(DialogueLine{"Рассказчик", "Прошло три года, а Черныш всё не появлялся."});
    s4_1.dialogues.append(DialogueLine{"Рассказчик", "К тому времени Мария уже не могла самостоятельно ходить, поэтому почти всё своё время проводила в постели."});
    s4_1.dialogues.append(DialogueLine{"Рассказчик", "Всё ей казалось скучным и серым, пока она не увидела..."});

    // Специальная метка - текст будет подставлен динамически в updateCurrentDialogue()
    s4_1.dialogues.append(DialogueLine{"СИСТЕМА", "ENDING_CHOICE"});

    s4_1.dialogues.append(DialogueLine{"Рассказчик", "Она почувствовала как близко она находится к этим звёздам. И её счастью не было предела."});
    s4_1.dialogues.append(DialogueLine{"Рассказчик", "Она уже хотела встать с кровати и подбежать к окну, как тут почувствовала, как что-то маленькое прыгнуло ей на кровать."});
    s4_1.dialogues.append(DialogueLine{"Мария", "Черныш?!"});
    ch4.scenes.append(s4_1);
    m_chapters.append(ch4);

    // НЕ загружаем сцену автоматически - это будет сделано отдельно
    // m_currentChapterIndex = 0;
    // m_currentSceneIndex = 0;
    // loadScene(0);
}

void GameEngine::loadScene(int sceneIndex, int startLine)
{
    if (m_currentChapterIndex >= 0 && m_currentChapterIndex < m_chapters.size())
    {
        const Chapter &chapter = m_chapters[m_currentChapterIndex];
        if (sceneIndex >= 0 && sceneIndex < chapter.scenes.size())
        {
            const Scene &scene = chapter.scenes[sceneIndex];
            m_dialogueLines = scene.dialogues;
            m_currentChapter = chapter.title;
            m_currentScene = scene.title;
            m_currentLineIndex = startLine;
            m_totalLines = m_dialogueLines.size();

            updateBackground();

            emit currentChapterChanged();
            emit currentSceneChanged();
            emit totalLinesChanged();
            emit currentLineIndexChanged();

            updateCurrentDialogue();
        }
    }
}

void GameEngine::updateBackground()
{
    QString newBackground = "";

    // Проверяем мини-игры (у них свои фоны)
    if (m_currentLineIndex < m_dialogueLines.size())
    {
        QString text = m_dialogueLines[m_currentLineIndex].text;
        if (text == "MINIGAME:click_cat")
        {
            newBackground = "qrc:/assets/backgrounds/mg_click_cat.png";
        }
        else if (text == "MINIGAME:choose_food")
        {
            newBackground = "qrc:/assets/backgrounds/mg_choose_food.png";
        }
        else if (text == "MINIGAME:take_rubber")
        {
            newBackground = "qrc:/assets/backgrounds/mg_take_rubber.png";
        }
    }

    // Если не мини-игра, определяем по главе/сцене
    if (newBackground.isEmpty())
    {
        if (m_currentChapterIndex == 0) // Глава 1
        {
            newBackground = "qrc:/assets/backgrounds/bg_rain.png";
        }
        else if (m_currentChapterIndex == 1) // Глава 2
        {
            if (m_currentSceneIndex == 0) // Сцена 2.1
            {
                newBackground = "qrc:/assets/backgrounds/bg_rain.png";
            }
            else // Сцена 2.2
            {
                newBackground = "qrc:/assets/backgrounds/bg_room.png";
            }
        }
        else if (m_currentChapterIndex == 2) // Глава 3
        {
            if (m_currentSceneIndex == 0) // Сцена 3.1
            {
                newBackground = "qrc:/assets/backgrounds/bg_room.png";
            }
            else if (m_currentSceneIndex == 1) // Сцена 3.2
            {
                // Ищем строку "Войдя в портал"
                bool foundPortal = false;
                for (int i = 0; i < m_dialogueLines.size(); i++)
                {
                    if (m_dialogueLines[i].text.contains("Войдя в портал"))
                    {
                        if (m_currentLineIndex >= i)
                        {
                            foundPortal = true;
                        }
                        break;
                    }
                }
                newBackground = foundPortal ? "qrc:/assets/backgrounds/bg_park.png" : "qrc:/assets/backgrounds/bg_room.png";
            }
            else // Сцена 3.3
            {
                newBackground = "qrc:/assets/backgrounds/bg_park.png";
            }
        }
        else if (m_currentChapterIndex == 3) // Глава 4
        {
            // Ищем строку "пока она не увидела"
            bool foundEndingLine = false;
            for (int i = 0; i < m_dialogueLines.size(); i++)
            {
                if (m_dialogueLines[i].text.contains("пока она не увидела"))
                {
                    // Проверяем, прошли ли мы эту строку
                    if (m_currentLineIndex > i)
                    {
                        foundEndingLine = true;
                    }
                    break;
                }
            }

            if (foundEndingLine)
            {
                // После строки "пока она не увидела" — фон выбора
                if (m_endingChoice == 1)
                {
                    newBackground = "qrc:/assets/backgrounds/bg_star.png";
                }
                else if (m_endingChoice == 2)
                {
                    newBackground = "qrc:/assets/backgrounds/bg_constellation.png";
                }
                else
                {
                    newBackground = "qrc:/assets/backgrounds/bg_room_night.png";
                }
            }
            else
            {
                // До строки "пока она не увидела" включительно — ночная комната
                newBackground = "qrc:/assets/backgrounds/bg_room_night.png";
            }
        }
    }

    // Обновляем, если фон изменился
    if (m_currentBackground != newBackground)
    {
        m_currentBackground = newBackground;
        emit currentBackgroundChanged();
    }
}

void GameEngine::updateCharacter()
{
    QString newCharacter = "";

    if (m_currentLineIndex >= 0 && m_currentLineIndex < m_dialogueLines.size())
    {
        QString speaker = m_dialogueLines[m_currentLineIndex].speaker;
        QString text = m_dialogueLines[m_currentLineIndex].text;

        // Не показываем персонажа для рассказчика и системы
        if (speaker == "Рассказчик" || speaker == "СИСТЕМА" || speaker == "МИНИ-ИГРА")
        {
            newCharacter = "";
        }
        else if (speaker == "Светящийся кот")
        {
            // Для светящегося кота используем chernysh_glow.png
            newCharacter = "qrc:/assets/characters/chernysh_glow.png";
        }
        else
        {
            // Определяем эмоцию и подставляем спрайт
            QString emotion = analyzeEmotion(speaker, text);

            // Формируем путь к файлу
            if (speaker == "Мария")
            {
                newCharacter = "qrc:/assets/characters/maria_" + emotion + ".png";
            }
            else if (speaker == "Черныш")
            {
                newCharacter = "qrc:/assets/characters/chernysh_" + emotion + ".png";
            }
        }
    }

    if (m_currentCharacter != newCharacter)
    {
        m_currentCharacter = newCharacter;
        emit currentCharacterChanged();
    }
}

QString GameEngine::analyzeEmotion(const QString &speaker, const QString &text)
{
    QString lowerText = text.toLower();

    // === ЭМОЦИИ МАРИИ ===
    if (speaker == "Мария")
    {
        // Восторг (самые сильные эмоции)
        if (lowerText.contains("восторг") ||
            lowerText.contains("ничего себе") ||
            lowerText.contains("ого") ||
            lowerText.contains("невероятно") ||
            lowerText.contains("волшебн") ||
            lowerText.contains("чудо") ||
            lowerText.contains("черныш?!"))
        {
            return "excited";
        }

        // Грусть
        if (lowerText.contains("грустн") ||
            lowerText.contains("плач") ||
            lowerText.contains("слез") ||
            lowerText.contains("печаль") ||
            lowerText.contains("тоск") ||
            lowerText.contains("скучн") ||
            lowerText.contains("серый") ||
            lowerText.contains("потухл") ||
            lowerText.contains("бледн") ||
            lowerText.contains("не светит") ||
            lowerText.contains("точно не") ||
            lowerText.contains("неудачн") ||
            lowerText.contains("пару лет"))
        {
            return "sad";
        }

        // Радость
        if (lowerText.contains("радост") ||
            lowerText.contains("счаст") ||
            lowerText.contains("улыб") ||
            lowerText.contains("смех") ||
            lowerText.contains("вхах") ||
            lowerText.contains("вхвх") ||
            lowerText.contains("весел") ||
            lowerText.contains("милый") ||
            lowerText.contains("миленьк") ||
            lowerText.contains("красив") ||
            lowerText.contains("красавчик") ||
            lowerText.contains("прости") ||
            lowerText.contains("давай") ||
            lowerText.contains("круто") ||
            lowerText.contains("да!"))
        {
            return "happy";
        }

        // По умолчанию - обычная
        return "normal";
    }

    // === ЭМОЦИИ КОТА ===
    if (speaker == "Черныш")
    {
        // Злость
        if (lowerText.contains("в следующий раз") ||
            lowerText.contains("разбудил") ||
            lowerText.contains("чертов") ||
            lowerText.contains("ужас") ||
            lowerText.contains("шок") ||
            lowerText.contains("пинаете") ||
            lowerText.contains("что тут смешного") ||
            lowerText.contains("насмешка"))
        {
            return "angry";
        }

        // Радость
        if (lowerText.contains("спасибо") ||
            lowerText.contains("восторг") ||
            lowerText.contains("отлично") ||
            lowerText.contains("хорошо") ||
            lowerText.contains("рад") ||
            lowerText.contains("довол"))
        {
            return "happy";
        }

        // По умолчанию - обычный
        return "normal";
    }

    return "normal";
}

void GameEngine::setupMiniGame(const QString &type)
{
    m_isMiniGameActive = true;

    if (type == "click_cat")
    {
        m_miniGameItem = "qrc:/assets/minigames/item_cat.png";
        m_itemX = 0;      // По центру по горизонтали
        m_itemY = 0;      // По центру по вертикали
        m_itemWidth = -1; // Исходный размер
        m_itemHeight = -1;
    }
    else if (type == "choose_food")
    {
        m_miniGameItem = "qrc:/assets/minigames/item_can.png";
        m_itemX = 0;
        m_itemY = -200; // Поднять на 200 пикселей выше
        m_itemWidth = -1;
        m_itemHeight = -1;
    }
    else if (type == "take_rubber")
    {
        m_miniGameItem = "qrc:/assets/minigames/item_rubber.png";
        m_itemX = 0;
        m_itemY = 0;
        m_itemWidth = -1;
        m_itemHeight = -1;
    }
    emit isMiniGameActiveChanged();
    emit miniGameItemChanged();
}

void GameEngine::updateCurrentDialogue()
{
    updateBackground();
    updateCharacter();

    if (m_currentLineIndex >= 0 && m_currentLineIndex < m_dialogueLines.size())
    {
        QString text = m_dialogueLines[m_currentLineIndex].text;

        // Обработка выбора концовки - динамическая подстановка текста
        if (text == "ENDING_CHOICE")
        {
            if (m_endingChoice == 1)
            {
                m_currentSpeaker = "Рассказчик";
                m_currentDialogue = "...яркую падающую звезду, пронзающую ночное небо!";
            }
            else if (m_endingChoice == 2)
            {
                m_currentSpeaker = "Рассказчик";
                m_currentDialogue = "...новое созвездие в форме улыбающейся девочки с котом!";
            }
            else
            {
                m_currentSpeaker = "Рассказчик";
                m_currentDialogue = "...что-то яркое в ночном небе.";
            }
            emit currentSpeakerChanged();
            emit currentDialogueChanged();
            return;
        }

        if (text.startsWith("CHOICE:"))
        {
            QStringList options = text.mid(7).split(":");
            triggerChoice(options.value(0), options.value(1));
            return;
        }

        if (text.startsWith("MINIGAME:"))
        {
            m_currentSpeaker = "МИНИ-ИГРА";
            m_currentDialogue = "Нажмите на предмет, чтобы продолжить...";
            emit currentSpeakerChanged();
            emit currentDialogueChanged();

            // Запускаем мини-игру
            QString type = text.mid(9); // Часть после "MINIGAME:"
            setupMiniGame(type);
            return;
        }

        m_currentSpeaker = m_dialogueLines[m_currentLineIndex].speaker;
        m_currentDialogue = text;
    }
    else
    {
        m_currentSpeaker = "";
        m_currentDialogue = "";
    }
    emit currentSpeakerChanged();
    emit currentDialogueChanged();
}

void GameEngine::triggerChoice(const QString &opt1, const QString &opt2)
{
    m_choiceOption1 = opt1;
    m_choiceOption2 = opt2;

    // Определяем вопрос в зависимости от типа выбора
    if (opt1.contains("звезду") || opt1.contains("созвездие"))
    {
        m_choiceQuestion = "Что подарить Марии?";
    }
    else if (opt1.contains("Корм"))
    {
        m_choiceQuestion = "Какой корм выбрать?";
    }
    else
    {
        m_choiceQuestion = "Что сделает Мария?";
    }

    m_choiceVisible = true;
    emit choiceVisibleChanged();
}

void GameEngine::makeChoice(int optionIndex)
{
    m_choiceVisible = false;
    emit choiceVisibleChanged();

    QString currentText = m_dialogueLines[m_currentLineIndex].text;
    if (currentText.contains("CHOICE:Корм"))
    {
        m_currentLineIndex++;
        updateCurrentDialogue();
    }
    else if (currentText.contains("CHOICE:Подарить"))
    {
        m_endingChoice = optionIndex;
        qDebug() << "Выбрана концовка:" << m_endingChoice;
        m_currentLineIndex++;
        updateCurrentDialogue();
    }
}

void GameEngine::finishMiniGame()
{
    m_isMiniGameActive = false;
    emit isMiniGameActiveChanged();

    qDebug() << "Мини-игра завершена!";

    // Переходим к следующему диалогу
    m_currentLineIndex++;
    updateCurrentDialogue();
}

void GameEngine::startNewGame()
{
    m_endingChoice = 0;
    m_currentChapterIndex = 0;
    m_currentSceneIndex = 0;
    loadStoryStructure();
    loadScene(0);
    m_gameState = "playing";
    emit gameStateChanged();
}

void GameEngine::saveGame()
{
    QDir().mkdir("saves");
    QJsonObject saveData;
    saveData["chapter"] = m_currentChapterIndex;
    saveData["scene"] = m_currentSceneIndex;
    saveData["line"] = m_currentLineIndex;
    saveData["endingChoice"] = m_endingChoice;
    saveData["chapterTitle"] = m_currentChapter;
    saveData["sceneTitle"] = m_currentScene;

    QJsonDocument doc(saveData);
    QString filename = QString("saves/save_%1_%2.json").arg(m_currentChapterIndex).arg(m_currentSceneIndex);
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());
        file.close();
        qDebug() << "Game saved to:" << filename;
        checkForSaves();
    }
}

void GameEngine::loadGame(int saveIndex)
{
    if (saveIndex < 0 || saveIndex >= m_savesList.size())
        return;

    QVariantMap saveInfo = m_savesList[saveIndex].toMap();
    QString filename = saveInfo["filename"].toString();

    QFile file("saves/" + filename);
    if (file.open(QIODevice::ReadOnly))
    {
        QByteArray data = file.readAll();
        file.close();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonObject obj = doc.object();

        m_currentChapterIndex = obj["chapter"].toInt();
        m_currentSceneIndex = obj["scene"].toInt();
        int savedLine = obj["line"].toInt();
        m_endingChoice = obj["endingChoice"].toInt();

        loadStoryStructure();
        loadScene(m_currentSceneIndex, savedLine);

        m_gameState = "playing";
        emit gameStateChanged();
        qDebug() << "Game loaded from:" << filename;
    }
}

void GameEngine::showLoadScreen()
{
    m_gameState = "load";
    emit gameStateChanged();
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

    // Если висит выбор - НЕЛЬЗЯ продолжить без выбора!
    if (m_choiceVisible)
    {
        return; // Просто игнорируем клик
    }

    if (m_currentLineIndex < m_dialogueLines.size() - 1)
    {
        m_currentLineIndex++;
        updateCurrentDialogue();
    }
    else
    {
        m_currentSceneIndex++;
        const Chapter &chapter = m_chapters[m_currentChapterIndex];

        if (m_currentSceneIndex < chapter.scenes.size())
        {
            loadScene(m_currentSceneIndex);
        }
        else if (m_currentChapterIndex + 1 < m_chapters.size())
        {
            m_currentChapterIndex++;
            m_currentSceneIndex = 0;
            loadScene(0);
        }
        else
        {
            m_currentSpeaker = "";
            m_currentDialogue = "=== Конец игры ===\nСпасибо за прохождение!";
            emit currentSpeakerChanged();
            emit currentDialogueChanged();
        }
    }
}

void GameEngine::deleteSave(int saveIndex)
{
    if (saveIndex < 0 || saveIndex >= m_savesList.size())
        return;

    QVariantMap saveInfo = m_savesList[saveIndex].toMap();
    QString filename = saveInfo["filename"].toString();

    QFile file("saves/" + filename);
    if (file.exists())
    {
        file.remove();
        qDebug() << "Save deleted:" << filename;
        checkForSaves();
    }
}