add_library(nyear_app
  app.cpp
  ${PROJECT_SOURCE_DIR}/include/nyear/app/app.hpp)


  target_include_directories(nyear_app
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
  )

  target_link_libraries(nyear_app
  PUBLIC
    Qt6::Widgets
  )
