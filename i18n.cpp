#include "i18n.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QTranslator>

namespace {

QString g_current = QStringLiteral("uk");

QTranslator &appTranslator()
{
    static QTranslator translator;
    return translator;
}

// Тексти самого Qt (стандартні кнопки "OK" тощо). Беруться з папки translations поруч з exe
// (туди їх кладе windeployqt), інакше — з папки Qt; якщо немає ніде — лишаються англійськими.
// Файл саме qt_<мова>.qm: windeployqt кладе лише його (qtbase_*.qm туди не потрапляють).
QTranslator &qtTranslator()
{
    static QTranslator translator;
    return translator;
}

} // namespace

namespace I18n {

QList<Language> languages()
{
    return {
        {QStringLiteral("uk"), QStringLiteral("Українська"), QStringLiteral(":/flags/ua.png")},
        {QStringLiteral("en"), QStringLiteral("English"), QStringLiteral(":/flags/us.png")},
        {QStringLiteral("fr"), QStringLiteral("Français"), QStringLiteral(":/flags/fr.png")},
    };
}

bool isKnown(const QString &code)
{
    for (const Language &language : languages())
        if (language.code == code)
            return true;
    return false;
}

void apply(const QString &code)
{
    const QString lang = isKnown(code) ? code : QStringLiteral("uk");

    QCoreApplication::removeTranslator(&appTranslator());
    QCoreApplication::removeTranslator(&qtTranslator());

    QLocale::setDefault(QLocale(lang));
    if (qtTranslator().load(QStringLiteral("qt_") + lang,
                            QCoreApplication::applicationDirPath() + QStringLiteral("/translations"))
        || qtTranslator().load(QStringLiteral("qt_") + lang,
                               QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        QCoreApplication::installTranslator(&qtTranslator());
    // Українська — мова вихідних рядків, перекладач для неї не потрібен.
    if (lang != QStringLiteral("uk")
        && appTranslator().load(QStringLiteral(":/i18n/wintimer_") + lang))
        QCoreApplication::installTranslator(&appTranslator());

    g_current = lang;
}

QString current()
{
    return g_current;
}

} // namespace I18n
