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
set ( APP_TEST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/AppTests.cpp" ) # requires X server
set ( CAMERA_TEST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/Camera.cpp" ) # requires X server
set ( CONTROLLER_TEST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/Controller.cpp" ) # requires X server
glob_headers_and_sources ( HEADERS SOURCES )
list(REMOVE_ITEM SOURCES "${APP_TEST_FILE}" )
list(REMOVE_ITEM SOURCES "${CAMERA_TEST_FILE}" )
list(REMOVE_ITEM SOURCES "${CAMERA_TCONTROLLER_TEST_FILEEST_FILE}" )

make_test_target ( "unit-tests" "${HEADERS}" "${SOURCES}" )
make_test_target ( "unit-tests-linux-unfriendly" "${HEADERS}" "${APP_TEST_FILE};${CAMERA_TEST_FILE};${CATCH_SRC};${CONTROLLER_TEST_FILE}" )
