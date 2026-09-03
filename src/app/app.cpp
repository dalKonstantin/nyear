#include <nyear/app/app.hpp>

namespace nyear::app {
App::App(int &argc, char **argv) : QApplication(argc, argv) {}
App::~App(){};
} // namespace nyear::app
