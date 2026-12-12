SET(files_physics
	physicsWorld.cc
	physicsWorld.h
	kernels.cc
	kernels.h
    )
SOURCE_GROUP("physics" FILES ${files_physics})
	
SET(files_pch ../config.h)
SOURCE_GROUP("pch" FILES ${files_pch})
ADD_LIBRARY(physics STATIC ${files_physics} ${files_pch})
if(MSVC)
	target_compile_options(physics PRIVATE /W4)
endif()
target_precompile_headers(physics PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../config.h)
ADD_DEPENDENCIES(physics glew)
TARGET_LINK_LIBRARIES(physics PUBLIC engine exts glew soloud)