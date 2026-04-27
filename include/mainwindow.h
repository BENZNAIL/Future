#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QComboBox>
#include <QScrollArea>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "templateloader.h"
#include "formgenerator.h"
#include "documentrenderer.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief Главное окно приложения
 * Содержит выбор шаблонов, форму ввода и предпросмотр документа
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief Обработчик выбора шаблона из списка
     */
    void onTemplateSelected(int index);
    
    /**
     * @brief Обработчик кнопки "Сгенерировать"
     */
    void onGenerateClicked();
    
    /**
     * @brief Обработчик кнопки "Очистить"
     */
    void onClearClicked();
    
    /**
     * @brief Обработчик кнопки "Сохранить в TXT"
     */
    void onSaveTxtClicked();
    
    /**
     * @brief Обработчик кнопки "Сохранить в HTML"
     */
    void onSaveHtmlClicked();
    
    /**
     * @brief Обработчик кнопки "Открыть в редакторе"
     */
    void onOpenInEditorClicked();

private:
    /**
     * @brief Инициализация UI компонентов
     */
    void setupUi();
    
    /**
     * @brief Загрузка шаблонов при старте
     */
    void loadTemplates();
    
    /**
     * @brief Обновление предпросмотра документа
     */
    void updatePreview();
    
    /**
     * @brief Показать сообщение об ошибке
     */
    void showError(const QString& message);
    
    /**
     * @brief Показать информационное сообщение
     */
    void showInfo(const QString& message);

    // Компоненты UI
    QWidget* m_centralWidget;
    QVBoxLayout* m_mainLayout;
    
    // Левая панель - выбор шаблона
    QWidget* m_leftPanel;
    QVBoxLayout* m_leftLayout;
    QLabel* m_templateLabel;
    QComboBox* m_templateCombo;
    
    // Центральная панель - форма
    QWidget* m_centerPanel;
    QVBoxLayout* m_centerLayout;
    QLabel* m_formLabel;
    QScrollArea* m_scrollArea;
    FormGenerator* m_formGenerator;
    
    // Правая панель - предпросмотр
    QWidget* m_rightPanel;
    QVBoxLayout* m_rightLayout;
    QLabel* m_previewLabel;
    QTextEdit* m_previewText;
    
    // Панель кнопок
    QWidget* m_buttonPanel;
    QHBoxLayout* m_buttonLayout;
    QPushButton* m_generateBtn;
    QPushButton* m_clearBtn;
    QPushButton* m_saveTxtBtn;
    QPushButton* m_saveHtmlBtn;
    QPushButton* m_openEditorBtn;
    
    // Бизнес-логика
    TemplateLoader m_templateLoader;
    DocumentRenderer m_renderer;
    
    // Текущий выбранный шаблон
    std::optional<DocumentTemplate> m_currentTemplate;
    
    // Последний сгенерированный документ
    QString m_lastGeneratedDocument;
};

#endif // MAINWINDOW_H
