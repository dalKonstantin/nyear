#include <nyear/ui/main_window.hpp>

#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <QVBoxLayout>

namespace nyear::ui {
MainWindow::MainWindow(QWidget *parent) {
  setWindowTitle("nyear");
  this->setMinimumSize(500, 500);

  // QColor background_color("#BE132D");

  auto *central = new QWidget(this);
  central->setStyleSheet("background-color: #781714");
  auto *layout = new QVBoxLayout(central);

  auto *timer = new QTimer(this);

  label_ = new QLabel();
  auto font = QFont("Georgia", 20, QFont::Bold);
  label_->setFont(font);
  label_->setAlignment(Qt::AlignCenter);

  bar_ = new QProgressBar();
  bar_->setRange(0, 364);
  bar_->setAlignment(Qt::AlignCenter);
  bar_->setValue(25);
  //bar_->setFixedHeight(200);
  bar_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  bar_->setStyleSheet(
      "QProgressBar {"
      "   border: 1px solid #18503C;"
      "   border-radius: 10px;"
      "   background-color: #B7D1B7;"
      "}"
      "QProgressBar::chunk {"
      "   background-color: #007c25;"
      "   border-radius: 5px;"
      "}"
  );
  bar_->setTextVisible(false);


  layout->addWidget(label_);
  layout->addWidget(bar_);
  setCentralWidget(central);

  // - - - - - - - - - -
  new_year_ =
      new QDateTime(QDate(QDateTime::currentDateTime().date().year() + 1, 1, 1),
                    QTime(0, 0, 0));

  update_time();
  connect(timer, &QTimer::timeout, this, &MainWindow::update_time);
  timer->start(1000);
};
MainWindow::~MainWindow() {};

void MainWindow::update_time() {
  const auto now = QDateTime::currentDateTime();
  auto remaining = now.secsTo(*new_year_);

  auto days = remaining / 86400;
  auto hours = (remaining % 86400) / 3600;
  auto minutes = (remaining % 3600) / 60;
  auto seconds = remaining % 60;
  label_->setText(QString("%1 days, %2 hours, %3 minutes, %4 seconds")
                      .arg(days)
                      .arg(hours)
                      .arg(minutes)
                      .arg(seconds));
  bar_->setValue(364 - days);
}
} // namespace nyear::ui
