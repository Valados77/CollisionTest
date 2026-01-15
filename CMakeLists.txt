cmake_minimum_required(VERSION 3.11)
project(CollisionTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Подключаем модуль для скачивания зависимостей
include(FetchContent)

# 2. Описываем, откуда взять SFML 3
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.0.2
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 0af55ccecd98d4e5a8d1fad7de25ba429d60e863
)

# 3. Загружаем и делаем доступным
FetchContent_MakeAvailable(SFML glm)

add_executable(CollisionTest main.cpp
        Ball.cpp
        Ball.h
        Game.cpp
        Game.h
        Timer.cpp
        Timer.h
        Window.cpp
        Window.h
        Phisics.cpp
        Phisics.h
        Renderer.cpp
        Renderer.h
        FPSCounter.h
        KDTree.cpp
        KDTree.h)

# 4. В SFML 3 названия таргетов стали выглядеть так:
target_link_libraries(CollisionTest PRIVATE SFML::Graphics SFML::Audio SFML::Window SFML::System glm::glm-header-only)
