#pragma once
#include <QMainWindow>
#include <QDateTime>
#include <QLabel>
#include <QProgressBar>

#include <array>

namespace nyear::ui {
class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private:
    QDateTime new_year_;
    QLabel* title_;
    std::array<QLabel*, 4> numbers_; // days, hours, minutes, seconds
    QProgressBar* bar_;

    void update_time();
};

} // namespace nyear::ui
