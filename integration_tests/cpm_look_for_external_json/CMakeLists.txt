cmake_minimum_required ( VERSION 3.26 )

include ( get_cpm.cmake )

project ( test-cpm VERSION 0.0.1 )

CPMAddPackage("gh:nlohmann/json@3.12.0")
CPMAddPackage(
    NAME dgm-lib
    GITHUB_REPOSITORY nerudaj/dgm-lib
    GIT_TAG ${GIT_BRANCH}
    OPTIONS
        DGM_DONT_FETCH_JSON ON
)

add_executable ( ${PROJECT_NAME} Main.cpp )

target_link_libraries ( ${PROJECT_NAME} PRIVATE dgm::dgm-lib )
target_compile_features( ${PROJECT_NAME} PRIVATE cxx_std_23 )
