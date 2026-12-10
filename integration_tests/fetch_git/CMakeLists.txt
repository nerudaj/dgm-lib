cmake_minimum_required ( VERSION 3.26 )

project ( test-cpm VERSION 0.0.1 )

include ( FetchContent )

FetchContent_Declare ( LIBDGM_GIT
	GIT_REPOSITORY "https://github.com/nerudaj/dgm-lib"
	GIT_TAG "${GIT_BRANCH}"
)

FetchContent_MakeAvailable ( LIBDGM_GIT )

add_executable ( ${PROJECT_NAME} Main.cpp)

target_link_libraries ( ${PROJECT_NAME} PRIVATE dgm::dgm-lib )
target_compile_features( ${PROJECT_NAME} PRIVATE cxx_std_23 )
