#include "documentrenderer.h"

#include <QRegularExpression>
#include <QDebug>
#include <Qt>

DocumentRenderer::DocumentRenderer() {}

QString DocumentRenderer::render(const QString& templateText, const QMap<QString, QString>& values) {
    QString result = templateText;
    
    // Находим все плейсхолдеры формата {{field_id}}
    QRegularExpression re(R"(\{\{([a-zA-Z_][a-zA-Z0-9_]*)\}\})");
    QRegularExpressionMatchIterator it = re.globalMatch(templateText);
    
    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        QString placeholderId = match.captured(1);
        
        // Ищем значение в карте
        if (values.contains(placeholderId)) {
            QString value = values[placeholderId];
            // Заменяем плейсхолдер на значение
            result.replace(match.capturedStart(), match.capturedLength(), value);
        } else {
            // Если значение не найдено, оставляем пустым или можно оставить плейсхолдер
            result.replace(match.capturedStart(), match.capturedLength(), "");
            qWarning() << "Не найдено значение для поля:" << placeholderId;
        }
    }
    
    return result;
}

QStringList DocumentRenderer::validateRequiredFields(const DocumentTemplate& tmpl, 
                                                      const QMap<QString, QString>& values) {
    QStringList missingFields;
    
    for (const auto& field : tmpl.fields) {
        if (field.required) {
            if (!values.contains(field.id) || values[field.id].trimmed().isEmpty()) {
                missingFields.append(field.label);
            }
        }
    }
    
    return missingFields;
}

QString DocumentRenderer::escapeHtml(const QString& text) {
    QString html = text;
    html.replace("&", "&amp;");
    html.replace("<", "&lt;");
    html.replace(">", "&gt;");
    html.replace("\"", "&quot;");
    html.replace("'", "&#39;");
    html.replace("\n", "<br>\n");
    return html;
}

QString DocumentRenderer::getLastError() const {
    return m_lastError;
}

QString DocumentRenderer::replacePlaceholder(QString text, 
                                              const QString& placeholderId, 
                                              const QString& value) {
    QString placeholder = "{{" + placeholderId + "}}";
    return text.replace(placeholder, value);
}
