SET(files_misc
	ConfigLoader.cc
	temp.h
    )
SOURCE_GROUP("misc" FILES ${files_misc})
	
SET(files_pch ../config.h)
SOURCE_GROUP("pch" FILES ${files_pch})
ADD_LIBRARY(misc STATIC ${files_misc} ${files_pch})
if(MSVC)
	target_compile_options(misc PRIVATE /W4)
endif()
target_precompile_headers(misc PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../config.h)
ADD_DEPENDENCIES(misc glew)
TARGET_LINK_LIBRARIES(misc PUBLIC engine exts glew soloud)