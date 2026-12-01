cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

include (FetchContent)
FetchContent_Declare (
	IHTACMakeCommon
	GIT_REPOSITORY https://github.com/IHTA-RWTH-Aachen-University/ihtacmakecommon.git
	GIT_TAG main
)
FetchContent_MakeAvailable (IHTACMakeCommon)

project (
	propagation_path_list
	LANGUAGES CXX
	VERSION 1.0.1
)

init_project ()

# ---Options---

option (DEVELOPER_MODE "Build in developer mode" OFF)

# ---End: Options---

# ---Dependencies---

CPMAddPackage (
	NAME poly-scribe
	GITHUB_REPOSITORY pingelit/poly-scribe
	GIT_TAG v1.1.0
)

set_target_properties (poly-scribe PROPERTIES FOLDER "external_libs")

# ---Library---

add_library (${PROJECT_NAME} INTERFACE)
add_library (IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories (
	${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<INSTALL_INTERFACE:include>
)

target_compile_features (${PROJECT_NAME} INTERFACE cxx_std_20)

# ---Generate Data Structures---

generate_data_structures (
	${PROJECT_NAME}
	DEV_MODE ${DEVELOPER_MODE}
	IDL_FILE idl/propagation_path_list.webidl
	AUTHOR_NAME "Pascal Palenda"
	AUTHOR_MAIL "ppa@akustik.rwth-aachen.de"
	NAMESPACE "propagation_path_list"
	LICENCE "Apache License 2.0"
	OUTPUT_HEADER_DIR "include/propagation_path_list"
	OUTPUT_CPP "propagation_path_list.hpp"
	IN_SOURCE_PATH ${CMAKE_CURRENT_SOURCE_DIR}
	USE_IN_SOURCE TRUE
	OUTPUT_PYTHON_PKG python/
	OUTPUT_SCHEMA schema/propagation_path_list_schema.json
	OUTPUT_SCHEMA_CLASS PropagationPathList
)

# ---Installation---

# based on cereal's CMakeLists.txt
include (GNUInstallDirs)
include (CMakePackageConfigHelpers)

install (TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME}Targets)
install (DIRECTORY include/propagation_path_list DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

set (configFile ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake)
set (versionFile ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake)
set (configInstallDestination ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})

configure_package_config_file (
	${CMAKE_CURRENT_SOURCE_DIR}/cmake/Config.cmake.in ${configFile} INSTALL_DESTINATION ${configInstallDestination}
)
if (${CMAKE_VERSION} VERSION_GREATER 3.13)
	write_basic_package_version_file ("${versionFile}" COMPATIBILITY SameMajorVersion ARCH_INDEPENDENT)
else ()
	write_basic_package_version_file ("${versionFile}" COMPATIBILITY SameMajorVersion)
endif ()

install (FILES ${configFile} ${versionFile} DESTINATION ${configInstallDestination})
install (
	EXPORT ${PROJECT_NAME}Targets
	NAMESPACE "IHTA::"
	DESTINATION ${configInstallDestination}
)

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
		NAME propagation_path_list_doc
		ADD_DEV_SECTION ${DOXYGEN_ADD_DEV_DOC}
		README_MAINPAGE ${CMAKE_CURRENT_SOURCE_DIR}/README.md
		COLOR_STYLE ${DOXY_THEME}
		SOURCES ${doc_folder}
	)
endif ()
