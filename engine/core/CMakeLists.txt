SET(files_core
	random.cc
	random.h
    )
SOURCE_GROUP("core" FILES ${files_core})
	
SET(files_pch ../config.h)
SOURCE_GROUP("pch" FILES ${files_pch})
ADD_LIBRARY(core STATIC ${files_core} ${files_pch})
if(MSVC)
	target_compile_options(core PRIVATE /W4)
endif()
target_precompile_headers(core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../config.h)
ADD_DEPENDENCIES(core glew)
TARGET_LINK_LIBRARIES(core PUBLIC engine exts glew soloud)