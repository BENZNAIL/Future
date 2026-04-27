#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QDateTime>
#include <QStandardPaths>
#include <QDebug>
#include <QDir>
#include <QFileInfo>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_centralWidget(nullptr)
    , m_mainLayout(nullptr)
    , m_leftPanel(nullptr)
    , m_leftLayout(nullptr)
    , m_templateLabel(nullptr)
    , m_templateCombo(nullptr)
    , m_centerPanel(nullptr)
    , m_centerLayout(nullptr)
    , m_formLabel(nullptr)
    , m_scrollArea(nullptr)
    , m_formGenerator(nullptr)
    , m_rightPanel(nullptr)
    , m_rightLayout(nullptr)
    , m_previewLabel(nullptr)
    , m_previewText(nullptr)
    , m_buttonPanel(nullptr)
    , m_buttonLayout(nullptr)
    , m_generateBtn(nullptr)
    , m_clearBtn(nullptr)
    , m_saveTxtBtn(nullptr)
    , m_saveHtmlBtn(nullptr)
    , m_openEditorBtn(nullptr) {
    
    setupUi();
    loadTemplates();
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUi() {
    setWindowTitle("Генератор Документов");
    setMinimumSize(1200, 800);
    
    // Создаем центральный виджет
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setSpacing(10);
    m_mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // === ВЕРХНЯЯ ПАНЕЛЬ С КНОПКАМИ ===
    m_buttonPanel = new QWidget(m_centralWidget);
    m_buttonLayout = new QHBoxLayout(m_buttonPanel);
    m_buttonLayout->setContentsMargins(0, 0, 0, 10);
    
    m_generateBtn = new QPushButton("📄 Сгенерировать");
    m_generateBtn->setToolTip("Подставить данные в шаблон");
    m_generateBtn->setMinimumHeight(35);
    m_buttonLayout->addWidget(m_generateBtn);
    
    m_clearBtn = new QPushButton("🗑 Очистить");
    m_clearBtn->setToolTip("Очистить все поля формы");
    m_clearBtn->setMinimumHeight(35);
    m_buttonLayout->addWidget(m_clearBtn);
    
    m_buttonLayout->addStretch();
    
    m_saveTxtBtn = new QPushButton("💾 Сохранить в TXT");
    m_saveTxtBtn->setToolTip("Сохранить документ в текстовый файл");
    m_saveTxtBtn->setMinimumHeight(35);
    m_buttonLayout->addWidget(m_saveTxtBtn);
    
    m_saveHtmlBtn = new QPushButton("🌐 Сохранить в HTML");
    m_saveHtmlBtn->setToolTip("Сохранить документ в HTML формат");
    m_saveHtmlBtn->setMinimumHeight(35);
    m_buttonLayout->addWidget(m_saveHtmlBtn);
    
    m_openEditorBtn = new QPushButton("✏️ Открыть в редакторе");
    m_openEditorBtn->setToolTip("Открыть последний сгенерированный документ");
    m_openEditorBtn->setMinimumHeight(35);
    m_buttonLayout->addWidget(m_openEditorBtn);
    
    m_mainLayout->addWidget(m_buttonPanel);
    
    // === ОСНОВНАЯ ОБЛАСТЬ С ТРЕМЯ КОЛОНКАМИ ===
    auto* mainContent = new QWidget(m_centralWidget);
    auto* contentLayout = new QHBoxLayout(mainContent);
    contentLayout->setSpacing(15);
    
    // ЛЕВАЯ КОЛОНКА - ВЫБОР ШАБЛОНА
    m_leftPanel = new QWidget(mainContent);
    m_leftPanel->setMaximumWidth(250);
    m_leftLayout = new QVBoxLayout(m_leftPanel);
    m_leftLayout->setContentsMargins(0, 0, 0, 0);
    
    m_templateLabel = new QLabel("<b>Выберите шаблон:</b>");
    m_templateLabel->setWordWrap(true);
    m_leftLayout->addWidget(m_templateLabel);
    
    m_templateCombo = new QComboBox();
    m_templateCombo->setMinimumHeight(35);
    m_templateCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_leftLayout->addWidget(m_templateCombo);
    
    m_leftLayout->addStretch();
    
    contentLayout->addWidget(m_leftPanel);
    
    // ЦЕНТРАЛЬНАЯ КОЛОНКА - ФОРМА
    m_centerPanel = new QWidget(mainContent);
    m_centerLayout = new QVBoxLayout(m_centerPanel);
    m_centerLayout->setContentsMargins(0, 0, 0, 0);
    
    m_formLabel = new QLabel("<b>Заполните поля:</b>");
    m_formLabel->setWordWrap(true);
    m_centerLayout->addWidget(m_formLabel);
    
    m_scrollArea = new QScrollArea();
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollArea->setFrameShape(QFrame::StyledPanel);
    
    m_formGenerator = new FormGenerator();
    m_scrollArea->setWidget(m_formGenerator);
    
    m_centerLayout->addWidget(m_scrollArea);
    
    contentLayout->addWidget(m_centerPanel, 1);
    
    // ПРАВАЯ КОЛОНКА - ПРЕДПРОСМОТР
    m_rightPanel = new QWidget(mainContent);
    m_rightLayout = new QVBoxLayout(m_rightPanel);
    m_rightLayout->setContentsMargins(0, 0, 0, 0);
    
    m_previewLabel = new QLabel("<b>Предпросмотр:</b>");
    m_previewLabel->setWordWrap(true);
    m_rightLayout->addWidget(m_previewLabel);
    
    m_previewText = new QTextEdit();
    m_previewText->setReadOnly(true);
    m_previewText->setFont(QFont("Consolas", 10));
    m_previewText->setPlaceholderText("Здесь появится предпросмотр документа после генерации...");
    m_rightLayout->addWidget(m_previewText);
    
    contentLayout->addWidget(m_rightPanel, 1);
    
    m_mainLayout->addWidget(mainContent);
    
    // Подключаем сигналы к слотам
    connect(m_templateCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onTemplateSelected);
    connect(m_generateBtn, &QPushButton::clicked, this, &MainWindow::onGenerateClicked);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(m_saveTxtBtn, &QPushButton::clicked, this, &MainWindow::onSaveTxtClicked);
    connect(m_saveHtmlBtn, &QPushButton::clicked, this, &MainWindow::onSaveHtmlClicked);
    connect(m_openEditorBtn, &QPushButton::clicked, this, &MainWindow::onOpenInEditorClicked);
    connect(m_formGenerator, &FormGenerator::formChanged, this, &MainWindow::updatePreview);
}

void MainWindow::loadTemplates() {
    // Определяем путь к шаблонам
    QString templatesPath;
    
    // Сначала ищем в директории сборки
    QDir buildDir(QCoreApplication::applicationDirPath());
    if (buildDir.exists("templates")) {
        templatesPath = buildDir.absoluteFilePath("templates");
    }
    // Затем ищем в относительном пути от рабочей директории
    else if (QDir("templates").exists()) {
        templatesPath = QDir("templates").absolutePath();
    }
    // Ищем рядом с исполняемым файлом
    else {
        templatesPath = QCoreApplication::applicationDirPath() + "/templates";
    }
    
    qDebug() << "Поиск шаблонов в:" << templatesPath;
    
    if (m_templateLoader.loadFromDirectory(templatesPath)) {
        const auto& templates = m_templateLoader.getTemplates();
        
        m_templateCombo->clear();
        for (const auto& tmpl : templates) {
            QString displayText = QString("%1 [%2]").arg(tmpl.name, tmpl.category);
            m_templateCombo->addItem(displayText);
        }
        
        if (!templates.isEmpty()) {
            m_templateCombo->setCurrentIndex(0);
        }
        
        showInfo(QString("Загружено шаблонов: %1").arg(templates.size()));
    } else {
        showError(m_templateLoader.getLastError());
        m_templateCombo->addItem("Нет доступных шаблонов");
        m_templateCombo->setEnabled(false);
    }
}

void MainWindow::onTemplateSelected(int index) {
    const auto& templates = m_templateLoader.getTemplates();
    
    if (index < 0 || index >= templates.size()) {
        return;
    }
    
    m_currentTemplate = templates[index];
    
    if (m_currentTemplate.has_value()) {
        m_formGenerator->generateForm(m_currentTemplate.value());
        m_previewText->clear();
        m_lastGeneratedDocument.clear();
        
        qDebug() << "Выбран шаблон:" << m_currentTemplate.value().name;
    }
}

void MainWindow::onGenerateClicked() {
    if (!m_currentTemplate.has_value()) {
        showError("Сначала выберите шаблон документа");
        return;
    }
    
    // Получаем значения из формы
    QMap<QString, QString> values = m_formGenerator->getFieldValues();
    
    // Проверяем обязательные поля
    QStringList missingFields = m_renderer.validateRequiredFields(m_currentTemplate.value(), values);
    
    if (!missingFields.isEmpty()) {
        QString msg = "Не заполнены обязательные поля:\n\n";
        for (const auto& field : missingFields) {
            msg += "• " + field + "\n";
        }
        showError(msg);
        return;
    }
    
    // Рендерим документ
    m_lastGeneratedDocument = m_renderer.render(m_currentTemplate.value().templateText, values);
    
    // Показываем в предпросмотре
    m_previewText->setText(m_lastGeneratedDocument);
    
    showInfo("Документ успешно сгенерирован!");
}

void MainWindow::onClearClicked() {
    if (!m_currentTemplate.has_value()) {
        return;
    }
    
    m_formGenerator->clearForm();
    m_previewText->clear();
    m_lastGeneratedDocument.clear();
}

void MainWindow::onSaveTxtClicked() {
    if (m_lastGeneratedDocument.isEmpty()) {
        showError("Сначала сгенерируйте документ");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Сохранить документ в TXT",
        QString("document_%1.txt").arg(QDate::currentDate().toString("yyyyMMdd")),
        "Текстовые файлы (*.txt);;Все файлы (*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << m_lastGeneratedDocument;
        file.close();
        
        showInfo("Файл сохранен:\n" + fileName);
    } else {
        showError("Не удалось сохранить файл:\n" + file.errorString());
    }
}

void MainWindow::onSaveHtmlClicked() {
    if (m_lastGeneratedDocument.isEmpty()) {
        showError("Сначала сгенерируйте документ");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Сохранить документ в HTML",
        QString("document_%1.html").arg(QDate::currentDate().toString("yyyyMMdd")),
        "HTML файлы (*.html);;Все файлы (*)"
    );
    
    if (fileName.isEmpty()) {
        return;
    }
    
    // Экранируем HTML и оборачиваем в базовую структуру
    QString escapedContent = DocumentRenderer::escapeHtml(m_lastGeneratedDocument);
    
    QString htmlContent = QString(R"(<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>%1</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            line-height: 1.6;
            max-width: 800px;
            margin: 40px auto;
            padding: 20px;
            background-color: #f9f9f9;
        }
        .document {
            background: white;
            padding: 40px;
            border-radius: 8px;
            box-shadow: 0 2px 10px rgba(0,0,0,0.1);
        }
        pre {
            white-space: pre-wrap;
            word-wrap: break-word;
        }
    </style>
</head>
<body>
    <div class="document">
        <pre>%2</pre>
    </div>
</body>
</html>)")
        .arg(m_currentTemplate.has_value() ? m_currentTemplate.value().name : "Документ")
        .arg(escapedContent);
    
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << htmlContent;
        file.close();
        
        showInfo("HTML файл сохранен:\n" + fileName);
    } else {
        showError("Не удалось сохранить файл:\n" + file.errorString());
    }
}

void MainWindow::onOpenInEditorClicked() {
    if (m_lastGeneratedDocument.isEmpty()) {
        showError("Сначала сгенерируйте документ");
        return;
    }
    
    // Сохраняем во временный файл и открываем
    QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QString fileName = tempPath + "/document_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".txt";
    
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << m_lastGeneratedDocument;
        file.close();
        
        // Открываем в системном редакторе
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    } else {
        showError("Не удалось создать временный файл");
    }
}

void MainWindow::updatePreview() {
    // Авто-обновление предпросмотра при изменении формы (опционально)
    // Раскомментируйте, если нужно живое обновление
    /*
    if (!m_currentTemplate.has_value() || m_lastGeneratedDocument.isEmpty()) {
        return;
    }
    
    QMap<QString, QString> values = m_formGenerator->getFieldValues();
    QString preview = m_renderer.render(m_currentTemplate.value().templateText, values);
    m_previewText->setText(preview);
    */
}

void MainWindow::showError(const QString& message) {
    QMessageBox::critical(this, "Ошибка", message);
    qWarning() << "Ошибка:" << message;
}

void MainWindow::showInfo(const QString& message) {
    QMessageBox::information(this, "Информация", message);
    qDebug() << "Информация:" << message;
}
