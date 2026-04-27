#include "formgenerator.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDateEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QFormLayout>
#include <QDateTime>
#include <QDebug>

FormGenerator::FormGenerator(QWidget* parent) 
    : QWidget(parent) {
    
    // Устанавливаем layout для формы
    auto* layout = new QFormLayout(this);
    layout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    layout->setLabelAlignment(Qt::AlignRight);
    setLayout(layout);
}

void FormGenerator::generateForm(const DocumentTemplate& tmpl) {
    m_currentTemplate = tmpl;
    m_fieldWidgets.clear();
    
    // Очищаем существующий layout
    QLayoutItem* item;
    while ((item = layout()->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    
    auto* formLayout = qobject_cast<QFormLayout*>(layout());
    if (!formLayout) {
        formLayout = new QFormLayout(this);
        formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        setLayout(formLayout);
    }
    
    // Создаем поля формы на основе шаблона
    for (const auto& field : tmpl.fields) {
        QLabel* label = new QLabel(field.label + (field.required ? " *" : ""));
        
        QWidget* widget = createWidgetForType(field);
        
        // Устанавливаем значение по умолчанию, если есть
        if (!field.defaultValue.isEmpty()) {
            if (field.type == "checkbox") {
                QCheckBox* checkBox = qobject_cast<QCheckBox*>(widget);
                if (checkBox) {
                    checkBox->setChecked(field.defaultValue.toLower() == "true" || field.defaultValue == "1");
                }
            } else {
                // Для текстовых, числовых и дат устанавливаем значение
                if (field.type == "date") {
                    QDateEdit* dateEdit = qobject_cast<QDateEdit*>(widget);
                    if (dateEdit) {
                        QDate defaultDate = QDate::fromString(field.defaultValue, Qt::ISODate);
                        if (defaultDate.isValid()) {
                            dateEdit->setDate(defaultDate);
                        }
                    }
                } else if (field.type == "number") {
                    QSpinBox* spinBox = qobject_cast<QSpinBox*>(widget);
                    if (spinBox) {
                        spinBox->setValue(field.defaultValue.toInt());
                    }
                } else {
                    QLineEdit* lineEdit = qobject_cast<QLineEdit*>(widget);
                    if (lineEdit) {
                        lineEdit->setText(field.defaultValue);
                    }
                }
            }
        }
        
        formLayout->addRow(label, widget);
        m_fieldWidgets[field.id] = widget;
        
        // Подключаем сигнал об изменении
        connect(widget, &QWidget::destroyed, this, [this, fieldId = field.id]() {
            m_fieldWidgets.remove(fieldId);
        });
        
        // Отправляем сигнал при изменении любого поля
        if (auto* lineEdit = qobject_cast<QLineEdit*>(widget)) {
            connect(lineEdit, &QLineEdit::textChanged, this, &FormGenerator::formChanged);
        } else if (auto* dateEdit = qobject_cast<QDateEdit*>(widget)) {
            connect(dateEdit, &QDateEdit::dateChanged, this, &FormGenerator::formChanged);
        } else if (auto* spinBox = qobject_cast<QSpinBox*>(widget)) {
            connect(spinBox, &QSpinBox::valueChanged, this, &FormGenerator::formChanged);
        } else if (auto* checkBox = qobject_cast<QCheckBox*>(widget)) {
            connect(checkBox, &QCheckBox::stateChanged, this, &FormGenerator::formChanged);
        }
    }
    
    // Добавляем распорку внизу
    formLayout->addItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));
}

QWidget* FormGenerator::createWidgetForType(const FieldDefinition& field) {
    if (field.type == "date") {
        auto* dateEdit = new QDateEdit();
        dateEdit->setCalendarPopup(true);
        dateEdit->setDate(QDate::currentDate());
        dateEdit->setDisplayFormat("dd.MM.yyyy");
        return dateEdit;
    } 
    else if (field.type == "number") {
        auto* spinBox = new QSpinBox();
        spinBox->setRange(-1000000, 1000000);
        spinBox->setValue(0);
        return spinBox;
    } 
    else if (field.type == "checkbox") {
        auto* checkBox = new QCheckBox();
        checkBox->setText("");
        return checkBox;
    } 
    else {
        // По умолчанию text
        auto* lineEdit = new QLineEdit();
        lineEdit->setPlaceholderText("Введите " + field.label);
        return lineEdit;
    }
}

QString FormGenerator::getWidgetValue(QWidget* widget, const QString& type) const {
    if (!widget) return "";
    
    if (type == "date") {
        if (auto* dateEdit = qobject_cast<QDateEdit*>(widget)) {
            return dateEdit->date().toString(Qt::ISODate);
        }
    } 
    else if (type == "number") {
        if (auto* spinBox = qobject_cast<QSpinBox*>(widget)) {
            return QString::number(spinBox->value());
        }
    } 
    else if (type == "checkbox") {
        if (auto* checkBox = qobject_cast<QCheckBox*>(widget)) {
            return checkBox->isChecked() ? "да" : "нет";
        }
    } 
    else {
        if (auto* lineEdit = qobject_cast<QLineEdit*>(widget)) {
            return lineEdit->text();
        }
    }
    
    return "";
}

QMap<QString, QString> FormGenerator::getFieldValues() const {
    QMap<QString, QString> values;
    
    for (const auto& field : m_currentTemplate.fields) {
        if (m_fieldWidgets.contains(field.id)) {
            values[field.id] = getWidgetValue(m_fieldWidgets[field.id], field.type);
        }
    }
    
    return values;
}

void FormGenerator::clearForm() {
    for (auto it = m_fieldWidgets.begin(); it != m_fieldWidgets.end(); ++it) {
        const QString& fieldId = it.key();
        QWidget* widget = it.value();
        
        // Находим определение поля для определения типа
        auto fieldIt = std::find_if(m_currentTemplate.fields.begin(), 
                                     m_currentTemplate.fields.end(),
                                     [&fieldId](const FieldDefinition& f) { 
                                         return f.id == fieldId; 
                                     });
        
        if (fieldIt != m_currentTemplate.fields.end()) {
            const auto& field = *fieldIt;
            
            if (field.type == "checkbox") {
                if (auto* checkBox = qobject_cast<QCheckBox*>(widget)) {
                    checkBox->setChecked(false);
                }
            } else if (field.type == "date") {
                if (auto* dateEdit = qobject_cast<QDateEdit*>(widget)) {
                    dateEdit->setDate(QDate::currentDate());
                }
            } else if (field.type == "number") {
                if (auto* spinBox = qobject_cast<QSpinBox*>(widget)) {
                    spinBox->setValue(0);
                }
            } else {
                if (auto* lineEdit = qobject_cast<QLineEdit*>(widget)) {
                    lineEdit->clear();
                }
            }
        }
    }
    
    emit formChanged();
}

void FormGenerator::setDefaultValues(const DocumentTemplate& tmpl) {
    generateForm(tmpl);
}
