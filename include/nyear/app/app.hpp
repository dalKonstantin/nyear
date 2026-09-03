#pragma once

#include <QApplication>

namespace nyear::app {
class App : public QApplication {
  Q_OBJECT

public:
  App(int &argc, char **argv);
  ~App() override;
};
} // namespace nyar::app
