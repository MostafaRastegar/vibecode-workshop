cmake_minimum_required(VERSION 3.16)

project(QtTodoApp
    VERSION 0.3.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup(REQUIRES 6.8)

set(DOMAIN_SOURCES
    src/domain/task.h
    src/domain/task_board.cpp
    src/domain/task_board.h
    src/domain/task_filter.cpp
    src/domain/task_filter.h
    src/domain/task_repository.h
)

set(INFRASTRUCTURE_SOURCES
    src/infrastructure/json_task_repository.cpp
    src/infrastructure/json_task_repository.h
    src/infrastructure/task_json.cpp
    src/infrastructure/task_json.h
)

set(UI_SOURCES
    src/ui/boardwidget.cpp
    src/ui/boardwidget.h
    src/ui/sidebar.cpp
    src/ui/sidebar.h
    src/ui/task_presentation.cpp
    src/ui/task_presentation.h
    src/ui/taskcard.cpp
    src/ui/taskcard.h
    src/ui/taskcolumn.cpp
    src/ui/taskcolumn.h
    src/ui/taskdialog.cpp
    src/ui/taskdialog.h
    src/ui/toast.cpp
    src/ui/toast.h
)

qt_add_executable(qt-todo-app
    src/main.cpp
    src/app/mainwindow.cpp
    src/app/mainwindow.h
    src/app/style.h
    ${DOMAIN_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
    ${UI_SOURCES}
)

qt_add_resources(qt-todo-app "assets"
    PREFIX "/"
    FILES
        assets/chevron-down.png
)

target_include_directories(qt-todo-app PRIVATE
    src/app
    src/domain
    src/infrastructure
    src/ui
)

target_link_libraries(qt-todo-app PRIVATE Qt6::Widgets)

set_target_properties(qt-todo-app PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

enable_testing()

qt_add_executable(qt-todo-domain-tests
    tests/domain_tests.cpp
    ${DOMAIN_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
)

target_include_directories(qt-todo-domain-tests PRIVATE
    src/domain
    src/infrastructure
)

target_link_libraries(qt-todo-domain-tests PRIVATE Qt6::Core)
add_test(NAME domain-tests COMMAND qt-todo-domain-tests)
