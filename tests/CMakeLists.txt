set ( TARGET unit-tests )

configure_file (
	"${CMAKE_CURRENT_SOURCE_DIR}/include/TestDataDir.hpp.in"
	"${CMAKE_CURRENT_SOURCE_DIR}/include/TestDataDir.hpp"
)

function (make_test_target TARGET HEADERS SOURCES)
	message ( "DEBUG: ${TARGET} -> ${SOURCES} " )

	add_executable ( ${TARGET}
		${HEADERS} ${SOURCES}
	)

	target_include_directories( ${TARGET}
		PRIVATE  "${CMAKE_CURRENT_SOURCE_DIR}/include"
	)

	target_link_libraries ( ${TARGET}
		PRIVATE dgm::dgm-lib
	)

	apply_recommended_compile_options ( ${TARGET} )
	enable_autoformatter ( ${TARGET} )

	add_test (
		NAME    ${TARGET}
		COMMAND ${TARGET}
	)
endfunction ()

# This file needs to live in its own binary so I can filter it out on Ubuntu
set ( CATCH_SRC "${CMAKE_CURRENT_SOURCE_DIR}/src/catch_amalgamated.cpp" )
set ( PROBLEMATIC_TESTS # Tests that require X server
	"${CMAKE_CURRENT_SOURCE_DIR}/src/AppTests.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Camera.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Controller.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/ResourceManager.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/TextureAtlas.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/TileMap.cpp"
)

glob_headers_and_sources ( HEADERS SOURCES )

foreach (SRC ${PROBLEMATIC_TESTS} )
	list ( REMOVE_ITEM SOURCES "${SRC}")
endforeach()

make_test_target ( "unit-tests" "${HEADERS}" "${SOURCES}" )
make_test_target ( "unit-tests-linux-unfriendly" "${HEADERS}" "${PROBLEMATIC_TESTS};${CATCH_SRC}" )
