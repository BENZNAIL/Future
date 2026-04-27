#ifndef DOCUMENTRENDERER_H
#define DOCUMENTRENDERER_H

#include <QString>
#include <QMap>
#include "templateloader.h"

/**
 * @brief Класс рендеринга документов
 * Выполняет подстановку значений полей в текст шаблона
 */
class DocumentRenderer {
public:
    DocumentRenderer();
    
    /**
     * @brief Подставить значения в шаблон
     * @param templateText Текст шаблона с плейсхолдерами {{field_id}}
     * @param values Карта значений полей (id -> значение)
     * @return Рендеренный текст документа
     */
    QString render(const QString& templateText, const QMap<QString, QString>& values);
    
    /**
     * @brief Проверить заполненность обязательных полей
     * @param template Шаблон документа
     * @param values Карта значений полей
     * @return Список незаполненных обязательных полей
     */
    QStringList validateRequiredFields(const DocumentTemplate& tmpl, 
                                        const QMap<QString, QString>& values);
    
    /**
     * @brief Экранировать HTML-спецсимволы для сохранения в HTML
     */
    static QString escapeHtml(const QString& text);
    
    /**
     * @brief Получить последнее сообщение об ошибке
     */
    QString getLastError() const;

private:
    /**
     * @brief Заменить один плейсхолдер в тексте
     */
    QString replacePlaceholder(QString text, 
                               const QString& placeholderId, 
                               const QString& value);
    
    QString m_lastError;
};

#endif // DOCUMENTRENDERER_H
