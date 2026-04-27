#include "templateloader.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QFileInfo>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

TemplateLoader::TemplateLoader() {}

bool TemplateLoader::loadFromDirectory(const QString& templatesDir) {
    m_templates.clear();
    
    QDir dir(templatesDir);
    if (!dir.exists()) {
        m_lastError = QString("Директория шаблонов не найдена: %1").arg(templatesDir);
        qWarning() << m_lastError;
        return false;
    }
    
    // Ищем все .json файлы в директории
    QStringList jsonFiles = dir.entryList(QStringList() << "*.json", QDir::Files);
    
    if (jsonFiles.isEmpty()) {
        m_lastError = QString("В директории не найдено ни одного JSON файла: %1").arg(templatesDir);
        qWarning() << m_lastError;
        return false;
    }
    
    bool hasSuccess = false;
    
    for (const QString& fileName : jsonFiles) {
        QString filePath = dir.absoluteFilePath(fileName);
        auto templateOpt = loadTemplateFromFile(filePath);
        
        if (templateOpt.has_value()) {
            m_templates.append(templateOpt.value());
            hasSuccess = true;
            qDebug() << "Загружен шаблон:" << templateOpt.value().name;
        } else {
            qWarning() << "Не удалось загрузить шаблон из файла:" << fileName;
        }
    }
    
    if (!hasSuccess) {
        m_lastError = "Не удалось загрузить ни один шаблон";
        return false;
    }
    
    return true;
}

std::optional<DocumentTemplate> TemplateLoader::loadTemplateFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_lastError = QString("Не удалось открыть файл: %1").arg(filePath);
        return std::nullopt;
    }
    
    QByteArray jsonData = file.readAll();
    file.close();
    
    try {
        // Парсим JSON с помощью nlohmann/json
        json j = json::parse(jsonData.toStdString());
        
        DocumentTemplate docTemplate;
        
        // Извлекаем обязательные поля
        if (j.contains("name") && j["name"].is_string()) {
            docTemplate.name = QString::fromStdString(j["name"].get<std::string>());
        } else {
            m_lastError = "Отсутствует поле 'name' в шаблоне";
            return std::nullopt;
        }
        
        if (j.contains("category") && j["category"].is_string()) {
            docTemplate.category = QString::fromStdString(j["category"].get<std::string>());
        } else {
            docTemplate.category = "Разное";
        }
        
        if (j.contains("template_text") && j["template_text"].is_string()) {
            docTemplate.templateText = QString::fromStdString(j["template_text"].get<std::string>());
        } else {
            m_lastError = "Отсутствует поле 'template_text' в шаблоне";
            return std::nullopt;
        }
        
        // Парсим массив полей
        if (j.contains("fields") && j["fields"].is_array()) {
            for (const auto& fieldJson : j["fields"]) {
                if (fieldJson.is_object()) {
                    FieldDefinition field;
                    
                    if (fieldJson.contains("id") && fieldJson["id"].is_string()) {
                        field.id = QString::fromStdString(fieldJson["id"].get<std::string>());
                    } else {
                        continue; // Пропускаем поле без id
                    }
                    
                    if (fieldJson.contains("label") && fieldJson["label"].is_string()) {
                        field.label = QString::fromStdString(fieldJson["label"].get<std::string>());
                    } else {
                        field.label = field.id;
                    }
                    
                    if (fieldJson.contains("type") && fieldJson["type"].is_string()) {
                        field.type = QString::fromStdString(fieldJson["type"].get<std::string>());
                    } else {
                        field.type = "text";
                    }
                    
                    if (fieldJson.contains("required")) {
                        field.required = fieldJson["required"].get<bool>();
                    } else {
                        field.required = false;
                    }
                    
                    if (fieldJson.contains("default") && fieldJson["default"].is_string()) {
                        field.defaultValue = QString::fromStdString(fieldJson["default"].get<std::string>());
                    }
                    
                    docTemplate.fields.append(field);
                }
            }
        }
        
        return docTemplate;
        
    } catch (const json::parse_error& e) {
        m_lastError = QString("Ошибка парсинга JSON: %1").arg(e.what());
        return std::nullopt;
    } catch (const std::exception& e) {
        m_lastError = QString("Ошибка: %1").arg(e.what());
        return std::nullopt;
    }
}

std::optional<FieldDefinition> TemplateLoader::parseField(const QVariantMap& fieldMap) {
    // Этот метод не используется при парсинге через nlohmann/json
    // Оставлен для совместимости
    return std::nullopt;
}

const QList<DocumentTemplate>& TemplateLoader::getTemplates() const {
    return m_templates;
}

std::optional<DocumentTemplate> TemplateLoader::getTemplateByName(const QString& name) const {
    for (const auto& tmpl : m_templates) {
        if (tmpl.name == name) {
            return tmpl;
        }
    }
    return std::nullopt;
}

QStringList TemplateLoader::getCategories() const {
    QMap<QString, bool> categories;
    for (const auto& tmpl : m_templates) {
        categories[tmpl.category] = true;
    }
    return categories.keys();
}

QList<DocumentTemplate> TemplateLoader::getTemplatesByCategory(const QString& category) const {
    QList<DocumentTemplate> result;
    for (const auto& tmpl : m_templates) {
        if (tmpl.category == category) {
            result.append(tmpl);
        }
    }
    return result;
}

QString TemplateLoader::getLastError() const {
    return m_lastError;
}
