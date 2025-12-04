project(geomath)

if(CMAKE_COMPILER_IS_GNUCXX)
    add_definitions( -Wall -Wl,--no-as-needed -pthread -lpthread -std=gnu++11 -DGL_GLEXT_PROTOTYPES )
elseif (MSVC)
endif()

file(GLOB lib_src
	"*.cpp"
	"*.h"
)

add_library(${PROJECT_NAME} 
	STATIC
		${lib_src}
)

target_include_directories(${PROJECT_NAME}
	PUBLIC
		./
)