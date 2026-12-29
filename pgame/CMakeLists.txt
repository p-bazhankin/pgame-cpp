# CMakeList.txt: проект CMake для pgame; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.

add_executable (pgame 
	"page/engine/Entity.cpp" "page/engine/Entity.h" 
	"page/engine/GameObject.cpp" "page/engine/GameObject.h" 
	"page/engine/physics/Collider.cpp" "page/engine/physics/Collider.h" 
	"page/engine/PhysObject.cpp" "page/engine/PhysObject.h"
	"page/engine/ObjectManager.cpp" "page/engine/ObjectManager.h"
	"page/input.cpp" "page/input.h" 
	"io/Stream.h"
	"io/MemStream.h" "io/MemStream.cpp"
    "TypeDef.h" 
	"PGame.cpp"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET pgame PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(pgame PUBLIC raylib)

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
