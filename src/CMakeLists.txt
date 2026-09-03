add_subdirectory(ui)
add_subdirectory(app)


add_executable(${PROJECT_NAME} main.cpp)


target_include_directories(${PROJECT_NAME}
  PUBLIC
  ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
    nyear_ui
    nyear_app
)
