#include "nyear/app/app.hpp"
#include "nyear/ui/main_window.hpp"

int main(int argc, char **argv) {
    nyear::app::App app(argc, argv);
    nyear::ui::MainWindow w;
    w.show();
    return app.exec();
}
