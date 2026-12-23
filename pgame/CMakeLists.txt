# CMakeList.txt: проект CMake для pgame; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (pgame "pgame.cpp" )

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET pgame PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(pgame PUBLIC raylib)

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
