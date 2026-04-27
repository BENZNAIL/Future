cmake_minimum_required(VERSION 3.16)
project(DocumentGenerator VERSION 1.0.0 LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Поиск пакетов
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(nlohmann_json QUIET)

# Если nlohmann_json не найден, загружаем через FetchContent
if(NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz
    )
    FetchContent_MakeAvailable(json)
endif()

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/templateloader.cpp
    src/documentrenderer.cpp
    src/formgenerator.cpp
)

set(HEADERS
    include/mainwindow.h
    include/templateloader.h
    include/documentrenderer.h
    include/formgenerator.h
)

# Создаем исполняемый файл
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Подключаем заголовочные файлы
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Линкуем библиотеки
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Qt6::Widgets
    nlohmann_json::nlohmann_json
)

# Копируем шаблоны в директорию сборки
file(COPY ${CMAKE_SOURCE_DIR}/templates DESTINATION ${CMAKE_BINARY_DIR})

# Установка
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(DIRECTORY templates DESTINATION share/${PROJECT_NAME})
