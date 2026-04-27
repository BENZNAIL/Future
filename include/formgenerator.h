#ifndef FORMGENERATOR_H
#define FORMGENERATOR_H

#include <QWidget>
#include <QMap>
#include <QString>
#include "templateloader.h"

/**
 * @brief Класс генерации динамической формы на основе шаблона
 * Создает QLabel + QLineEdit/QDateEdit/QSpinBox/QCheckBox для каждого поля
 */
class FormGenerator : public QWidget {
    Q_OBJECT
    
public:
    explicit FormGenerator(QWidget* parent = nullptr);
    
    /**
     * @brief Сгенерировать форму на основе шаблона
     * @param template Шаблон документа
     */
    void generateForm(const DocumentTemplate& tmpl);
    
    /**
     * @brief Получить значения всех полей формы
     * @return Карта id -> значение
     */
    QMap<QString, QString> getFieldValues() const;
    
    /**
     * @brief Очистить все поля формы
     */
    void clearForm();
    
    /**
     * @brief Установить значения по умолчанию из шаблона
     */
    void setDefaultValues(const DocumentTemplate& tmpl);

signals:
    /**
     * @brief Сигнал об изменении значения в форме
     */
    void formChanged();

private:
    /**
     * @brief Создать виджет для поля определенного типа
     */
    QWidget* createWidgetForType(const FieldDefinition& field);
    
    /**
     * @brief Получить значение из виджета
     */
    QString getWidgetValue(QWidget* widget, const QString& type) const;
    
    // Храним указатели на виджеты для каждого поля
    QMap<QString, QWidget*> m_fieldWidgets;
    
    // Текущий шаблон
    DocumentTemplate m_currentTemplate;
};

#endif // FORMGENERATOR_H
