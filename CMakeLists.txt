cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

include (FetchContent)
FetchContent_Declare (
	IHTACMakeCommon
	GIT_REPOSITORY https://git.rwth-aachen.de/ihta/cmake/ihtacmakecommon.git
	GIT_TAG main
)
FetchContent_MakeAvailable (IHTACMakeCommon)

project (
	propagation_path_list
	LANGUAGES CXX
	VERSION 0.0.1
)

init_project ()

# ---Options---

option (DEVELOPER_MODE "Build in developer mode" OFF)

# ---End: Options---

# ---Dependencies---

CPMAddPackage (
	NAME poly-scribe
	GITHUB_REPOSITORY pingelit/poly-scribe
	GIT_TAG main
)

set_target_properties (cereal PROPERTIES FOLDER "external_libs")
set_target_properties (poly-scribe PROPERTIES FOLDER "external_libs")

# ---Library---

add_library (${PROJECT_NAME} INTERFACE)
add_library (IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories (
	${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<INSTALL_INTERFACE:include>
)

# ---Generate Data Structures---

# generate_data_structures (
# 	${PROJECT_NAME}
# 	DEV_MODE
# 	${DEVELOPER_MODE}
# 	IDL_FILE
# 	idl/propagation_path_list.webidl
# 	OUTPUT_FILE
# 	"propagation_path_list.hpp"
# 	AUTHOR_NAME
# 	"Pascal Palenda"
# 	AUTHOR_MAIL
# 	"ppa@akustik.rwth-aachen.de"
# 	NAMESPACE
# 	"propagation_path_list"
# 	LICENCE
# 	"Apache License 2.0"
# 	OUTPUT_HEADER_DIR
# 	"propagation_path_list"
# 	IN_SOURCE_PATH
# 	${CMAKE_CURRENT_SOURCE_DIR}/include
# )

# ---Installation---

# TODO

# ---Documentation---

set (doc_folder doc include)

set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_LANDED})
if (DOXYGEN_FOUND)
	option (DOXYGEN_RWTH_THEME "Use RWTH theme for doxygen doc" OFF)
	option (DOXYGEN_ADD_DEV_DOC "Add the deveopment documentation to doxygen doc" OFF)

	if (DOXYGEN_RWTH_THEME)
		set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_RWTH})
	endif ()

	build_doc (
		ADD_DEV_SECTION ${DOXYGEN_ADD_DEV_DOC}
		README_MAINPAGE ${CMAKE_CURRENT_SOURCE_DIR}/README.md
		COLOR_STYLE ${DOXY_THEME}
		SOURCES ${doc_folder}
	)
endif ()
