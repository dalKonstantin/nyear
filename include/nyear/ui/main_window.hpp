#pragma once
#include <QMainWindow>
#include <QDateTime>
#include <QLabel>
#include <QProgressBar>

namespace nyear::ui {
class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private:
    QDateTime* new_year_;
    QLabel* label_;
    QProgressBar* bar_;

    void update_time();
};

} // namespace nyear::ui
