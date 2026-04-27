# Генератор Документов на C++ / Qt6

Приложение для управления шаблонами документов и генерации готовых файлов на основе заполненных данных.

## 📁 Структура проекта

```
/workspace/
├── CMakeLists.txt              # Конфигурация сборки CMake
├── include/
│   ├── mainwindow.h            # Главное окно приложения
│   ├── templateloader.h        # Загрузка и парсинг JSON-шаблонов
│   ├── documentrenderer.h      # Рендеринг документов (подстановка плейсхолдеров)
│   └── formgenerator.h         # Генерация динамических форм
├── src/
│   ├── main.cpp                # Точка входа
│   ├── mainwindow.cpp          # Реализация главного окна
│   ├── templateloader.cpp      # Загрузчик шаблонов
│   ├── documentrenderer.cpp    # Рендерер документов
│   └── formgenerator.cpp       # Генератор форм
└── templates/
    ├── vacation_request.json       # Пример: заявление на отпуск
    └── employment_certificate.json # Пример: справка с работы
```

## 🛠 Технические требования

### Минимальные требования:
- **C++17** совместимый компилятор
- **CMake 3.16+**
- **Qt 6.x** (Widgets)
- **nlohmann/json** (автоматически загружается через FetchContent)

### Поддерживаемые платформы:
- Windows (MSVC 2019+, MinGW-w64)
- Linux (GCC 9+, Clang 10+)
- macOS (Apple Clang, GCC)

---

## 📦 Сборка на Windows

### Вариант 1: С помощью vcpkg (рекомендуется)

```powershell
# 1. Установите vcpkg, если еще не установлен
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# 2. Установите зависимости
.\vcpkg install qt6-base:x64-windows nlohmann-json:x64-windows

# 3. Интегрируйте vcpkg с системой
.\vcpkg integrate install

# 4. Создайте директорию сборки
cd /path/to/project
mkdir build && cd build

# 5. Настройте проект с toolchain от vcpkg
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg-root]/scripts/buildsystems/vcpkg.cmake

# 6. Соберите
cmake --build . --config Release
```

### Вариант 2: С помощью Conan

```powershell
# 1. Установите Conan
pip install conan

# 2. Создайте профиль и установите зависимости
conan profile detect
conan install .. --build=missing -s compiler.cppstd=17

# 3. Соберите
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake
cmake --build build --config Release
```

### Вариант 3: Ручная установка Qt

1. Скачайте Qt Online Installer с https://www.qt.io/download
2. Установите Qt 6.x с компонентом Qt Widgets
3. Добавьте Qt в PATH или укажите CMAKE_PREFIX_PATH:

```powershell
cmake -B build -S . -DCMAKE_PREFIX_PATH="C:\Qt\6.5.0\msvc2019_64"
cmake --build build --config Release
```

---

## 🐧 Сборка на Linux

### Ubuntu / Debian

```bash
# 1. Установите зависимости
sudo apt update
sudo apt install -y cmake g++ qt6-base-dev libqt6widgets6 \
                    qt6-tools-dev nlohmann-json3-dev

# 2. Создайте директорию сборки
mkdir build && cd build

# 3. Настройте и соберите
cmake ..
make -j$(nproc)

# 4. Запустите
./DocumentGenerator
```

### Fedora / RHEL

```bash
# 1. Установите зависимости
sudo dnf install -y cmake gcc-c++ qt6-qtbase-devel qt6-qttools-devel \
                    nlohmann_json-devel

# 2. Соберите
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Arch Linux / Manjaro

```bash
# 1. Установите зависимости
sudo pacman -S cmake gcc qt6-base qt6-tools nlohmann-json

# 2. Соберите
mkdir build && cd build
cmake ..
make -j$(nproc)
```

---

## 🍎 Сборка на macOS

```bash
# 1. Установите Homebrew (если нет)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# 2. Установите зависимости
brew install cmake qt@6 nlohmann-json

# 3. Соберите
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=$(brew --prefix qt@6)
make -j$(sysctl -n hw.ncpu)
```

---

## 🚀 Использование

### Запуск приложения

После сборки исполняемый файл будет находиться в директории `build/`:

- **Windows**: `build\Release\DocumentGenerator.exe`
- **Linux/macOS**: `build/DocumentGenerator`

### Работа с приложением

1. **Выберите шаблон** из выпадающего списка слева
2. **Заполните поля формы** в центральной панели
   - Обязательные поля помечены звёздочкой (*)
3. **Нажмите "Сгенерировать"** для подстановки данных в шаблон
4. **Предпросмотр** отображается в правой панели
5. **Сохраните результат** в TXT или HTML формате
6. **Откройте в редакторе** для дальнейшего редактирования

---

## 📝 Формат JSON-шаблона

### Структура шаблона

```json
{
  "name": "Название шаблона",
  "category": "Категория",
  "fields": [
    {
      "id": "unique_field_id",
      "label": "Текст метки для пользователя",
      "type": "text|date|number|checkbox",
      "required": true|false,
      "default": "значение по умолчанию"
    }
  ],
  "template_text": "Текст с плейсхолдерами {{field_id}}"
}
```

### Типы полей

| Тип | Описание | Виджет |
|-----|----------|--------|
| `text` | Текстовое поле | QLineEdit |
| `date` | Дата | QDateEdit |
| `number` | Число | QSpinBox |
| `checkbox` | Булево значение | QCheckBox |

### Пример добавления нового шаблона

Создайте файл `templates/my_template.json`:

```json
{
  "name": "Договор оказания услуг",
  "category": "Юридические",
  "fields": [
    {"id": "customer_name", "label": "Заказчик", "type": "text", "required": true},
    {"id": "contract_date", "label": "Дата договора", "type": "date", "required": true},
    {"id": "amount", "label": "Сумма (руб.)", "type": "number", "required": true},
    {"id": "is_urgent", "label": "Срочный заказ", "type": "checkbox", "required": false}
  ],
  "template_text": "ДОГОВОР № ___\n\nЗаказчик: {{customer_name}}\nДата: {{contract_date}}\nСумма: {{amount}} руб.\n{{#if is_urgent}}Срок выполнения: 3 рабочих дня{{else}}Срок выполнения: 10 рабочих дней{{/if}}"
}
```

---

## 🔧 Расширение функциональности

### Добавление генерации .docx

Для генерации DOCX файлов используйте LibreOffice в headless-режиме:

```cpp
// В MainWindow::onSaveDocxClicked()
QString tempTxt = QDir::tempPath() + "/temp_doc.txt";
QFile::write(tempTxt, m_lastGeneratedDocument.toUtf8());

// Конвертация через LibreOffice
QStringList args;
args << "--headless" << "--convert-to" << "docx" 
     << "--outdir" << outputDir << tempTxt;
QProcess::execute("libreoffice", args);
```

**Команда для конвертации вручную:**
```bash
libreoffice --headless --convert-to docx document.txt
```

### Добавление валидации полей

Расширьте `FieldDefinition`:

```cpp
struct FieldDefinition {
    // ... существующие поля ...
    QString validationRegex;  // Регулярное выражение для валидации
    int minLength = 0;        // Минимальная длина
    int maxLength = 0;        // Максимальная длина
};
```

### Добавление поиска по шаблонам

Добавьте `QLineEdit` над `QComboBox` и фильтруйте список:

```cpp
connect(searchEdit, &QLineEdit::textChanged, [this](const QString& text) {
    m_templateCombo->clear();
    for (const auto& tmpl : m_templateLoader.getTemplates()) {
        if (tmpl.name.contains(text, Qt::CaseInsensitive) ||
            tmpl.category.contains(text, Qt::CaseInsensitive)) {
            m_templateCombo->addItem(tmpl.name);
        }
    }
});
```

### Добавление древовидной структуры категорий

Замените `QComboBox` на `QTreeWidget`:

```cpp
QTreeWidget* templateTree = new QTreeWidget();
templateTree->setHeaderLabels({"Шаблон", "Категория"});

QMap<QString, QTreeWidgetItem*> categories;
for (const auto& tmpl : templates) {
    if (!categories.contains(tmpl.category)) {
        categories[tmpl.category] = new QTreeWidgetItem(templateTree, {tmpl.category});
    }
    new QTreeWidgetItem(categories[tmpl.category], {tmpl.name, tmpl.category});
}
```

---

## 🏗 Архитектура приложения

### Классы

| Класс | Ответственность |
|-------|----------------|
| `TemplateLoader` | Загрузка JSON, парсинг, валидация структуры |
| `FormGenerator` | Динамическое создание виджетов формы |
| `DocumentRenderer` | Подстановка значений в плейсхолдеры |
| `MainWindow` | Координация UI и бизнес-логики |

### Поток данных

```
JSON файлы → TemplateLoader → DocumentTemplate
                              ↓
                    FormGenerator → QWidget форма
                              ↓
                    Пользователь вводит данные
                              ↓
                    QMap<QString, QString> значения
                              ↓
                    DocumentRenderer → render()
                              ↓
                    Готовый документ → TXT/HTML
```

---

## ⚠️ Обработка ошибок

Приложение обрабатывает следующие ошибки:

- ❌ Отсутствие директории с шаблонами
- ❌ Некорректный JSON формат
- ❌ Отсутствие обязательных полей в шаблоне
- ❌ Незаполненные обязательные поля пользователем
- ❌ Ошибки записи файлов

Все ошибки выводятся через `QMessageBox` и логируются в консоль через `qWarning()`/`qDebug()`.

---

## 📄 Лицензия

Проект распространяется под лицензией MIT.

---

## 👨‍💻 Автор

Senior C++ Developer © 2024
