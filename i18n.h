#ifndef I18N_H
#define I18N_H

#include <QList>
#include <QString>

// Мова інтерфейсу. Вихідні рядки українські; англійська й французька беруться з перекладів
// (translations/*.ts, вбудовуються в exe). Після перемикання Qt надсилає всім вікнам
// QEvent::LanguageChange (див. MainWindow::changeEvent).
namespace I18n {

struct Language
{
    QString code;       // "uk", "en", "fr"
    QString nativeName; // назва мови нею самою: "Українська", "English", "Français"
    QString flag;       // шлях до картинки прапора в ресурсах
};

QList<Language> languages();
bool isKnown(const QString &code);

// Встановлює переклади для `code` (невідома мова -> українська).
void apply(const QString &code);
QString current();

} // namespace I18n

#endif // I18N_H
