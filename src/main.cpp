#include <QApplication>
#include <QStyleFactory>
#include "mainwindow.h"

/**
 * @brief Точка входа в приложение Генератор Документов
 * 
 * Приложение позволяет:
 * - Загружать шаблоны документов из JSON файлов
 * - Динамически генерировать формы для заполнения
 * - Подставлять данные в шаблоны и сохранять результат
 */
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Устанавливаем современный стиль
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Устанавливаем информацию о приложении
    QCoreApplication::setApplicationName("Генератор Документов");
    QCoreApplication::setApplicationVersion("1.0.0");
    QCoreApplication::setOrganizationName("DocGen");
    
    // Создаем и показываем главное окно
    MainWindow window;
    window.show();
    
    return app.exec();
}
