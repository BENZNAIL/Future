#ifndef TEMPLATELOADER_H
#define TEMPLATELOADER_H

#include <QString>
#include <QList>
#include <QMap>
#include <QVariant>
#include <optional>

/**
 * @brief Структура поля формы документа
 */
struct FieldDefinition {
    QString id;           // Идентификатор поля для подстановки
    QString label;        // Текст метки для пользователя
    QString type;         // Тип поля: text, date, number, checkbox
    bool required;        // Обязательность заполнения
    QString defaultValue; // Значение по умолчанию
};

/**
 * @brief Структура шаблона документа
 */
struct DocumentTemplate {
    QString name;              // Название шаблона
    QString category;          // Категория для группировки
    QList<FieldDefinition> fields; // Поля для заполнения
    QString templateText;      // Текст шаблона с плейсхолдерами {{field_id}}
};

/**
 * @brief Класс загрузки и управления шаблонами документов
 * Загружает все .json файлы из указанной директории, валидирует структуру
 */
class TemplateLoader {
public:
    TemplateLoader();
    
    /**
     * @brief Загрузить все шаблоны из директории
     * @param templatesDir Путь к директории с шаблонами
     * @return true если загрузка успешна
     */
    bool loadFromDirectory(const QString& templatesDir);
    
    /**
     * @brief Получить список всех загруженных шаблонов
     */
    const QList<DocumentTemplate>& getTemplates() const;
    
    /**
     * @brief Получить шаблон по имени
     */
    std::optional<DocumentTemplate> getTemplateByName(const QString& name) const;
    
    /**
     * @brief Получить список категорий
     */
    QStringList getCategories() const;
    
    /**
     * @brief Получить шаблоны по категории
     */
    QList<DocumentTemplate> getTemplatesByCategory(const QString& category) const;
    
    /**
     * @brief Получить последнее сообщение об ошибке
     */
    QString getLastError() const;

private:
    /**
     * @brief Загрузить один шаблон из JSON файла
     */
    std::optional<DocumentTemplate> loadTemplateFromFile(const QString& filePath);
    
    /**
     * @brief Распарсить поле из JSON
     */
    std::optional<FieldDefinition> parseField(const QVariantMap& fieldMap);
    
    QList<DocumentTemplate> m_templates;
    QString m_lastError;
};

#endif // TEMPLATELOADER_H
