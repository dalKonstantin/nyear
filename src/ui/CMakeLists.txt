add_library(nyear_ui
  progress_line.cpp
  main_window.cpp
  winter_scene.cpp
  ${PROJECT_SOURCE_DIR}/include/nyear/ui/progress_line.hpp
  ${PROJECT_SOURCE_DIR}/include/nyear/ui/main_window.hpp
  ${PROJECT_SOURCE_DIR}/include/nyear/ui/winter_scene.hpp)


  target_include_directories(nyear_ui
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
  )

  target_link_libraries(nyear_ui
  PUBLIC
    Qt6::Widgets
  )
