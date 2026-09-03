add_library(nyear_ui
  main_window.cpp
  ${PROJECT_SOURCE_DIR}/include/nyear/ui/main_window.hpp)


  target_include_directories(nyear_ui
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
  )

  target_link_libraries(nyear_ui
  PUBLIC
    Qt6::Widgets
  )
