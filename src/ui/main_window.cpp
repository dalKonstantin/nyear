#include <nyear/ui/main_window.hpp>

#include <nyear/ui/progress_line.hpp>
#include <nyear/ui/winter_scene.hpp>

#include <QHBoxLayout>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>

namespace nyear::ui {
namespace {
// Numbers: a high-contrast serif, with fallbacks outside macOS.
QFont display_font(int size) {
  QFont font;
  font.setFamilies({"Didot", "Bodoni 72", "Playfair Display", "Georgia"});
  font.setPointSize(size);
  return font;
}

// Small widely spaced capitals.
QFont caption_font(int size, double spacing) {
  QFont font;
  font.setFamilies({"Avenir Next", "Helvetica Neue", "Segoe UI", "Arial"});
  font.setPointSize(size);
  font.setWeight(QFont::Medium);
  font.setCapitalization(QFont::AllUppercase);
  font.setLetterSpacing(QFont::AbsoluteSpacing, spacing);
  return font;
}
} // namespace

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle("nyear");
  setMinimumSize(500, 500);
  resize(720, 680);

  auto *scene = new WinterScene(this);
  auto *layout = new QVBoxLayout(scene);
  layout->setContentsMargins(36, 40, 36, 24);
  layout->setSpacing(18);

  title_ = new QLabel();
  title_->setFont(caption_font(13, 5));
  title_->setAlignment(Qt::AlignCenter);
  title_->setStyleSheet("color: #e8cfa0;");
  layout->addWidget(title_);

  auto *columns = new QHBoxLayout();
  columns->setSpacing(0);
  columns->addStretch();
  const std::array<QString, 4> captions = {"days", "hours", "minutes",
                                           "seconds"};
  for (std::size_t i = 0; i < captions.size(); ++i) {
    if (i > 0) {
      auto *divider = new QWidget();
      divider->setFixedSize(1, 44);
      divider->setStyleSheet("background-color: rgba(232, 207, 160, 70);");
      columns->addWidget(divider, 0, Qt::AlignVCenter);
    }

    auto *column = new QVBoxLayout();
    column->setSpacing(4);

    numbers_[i] = new QLabel();
    numbers_[i]->setFont(display_font(50));
    numbers_[i]->setAlignment(Qt::AlignCenter);
    numbers_[i]->setStyleSheet("color: #fbf6ec;");
    numbers_[i]->setFixedWidth(106); // keeps the row still as digits change

    auto *caption = new QLabel(captions[i]);
    caption->setFont(caption_font(10, 2.5));
    caption->setAlignment(Qt::AlignCenter);
    caption->setStyleSheet("color: rgba(214, 224, 240, 170);");

    column->addWidget(numbers_[i]);
    column->addWidget(caption);
    columns->addLayout(column);
  }
  columns->addStretch();
  layout->addLayout(columns);

  layout->addStretch(1);

  bar_ = new ProgressLine();
  bar_->setRange(0, 364);
  layout->addWidget(bar_);
  setCentralWidget(scene);

  // - - - - - - - - - -
  new_year_ = QDateTime(QDate(QDate::currentDate().year() + 1, 1, 1),
                        QTime(0, 0, 0));
  update_time();

  const auto margins = layout->contentsMargins();
  scene->set_insets(margins.top() + title_->sizeHint().height() +
                        layout->spacing() + columns->sizeHint().height(),
                    margins.bottom() + bar_->height());

  auto *timer = new QTimer(this);
  connect(timer, &QTimer::timeout, this, &MainWindow::update_time);
  timer->start(1000);
}

MainWindow::~MainWindow() = default;

void MainWindow::update_time() {
  // Stop at zero: once midnight passes the window shows the greeting.
  const auto remaining =
      std::max<qint64>(0, QDateTime::currentDateTime().secsTo(new_year_));
  const int year = new_year_.date().year();
  title_->setText(remaining > 0 ? QString("Until New Year %1").arg(year)
                                : QString("Happy New Year %1").arg(year));

  const auto days = remaining / 86400;
  const std::array<qint64, 4> parts = {days, (remaining % 86400) / 3600,
                                       (remaining % 3600) / 60, remaining % 60};
  for (std::size_t i = 0; i < parts.size(); ++i)
    numbers_[i]->setText(QString("%1").arg(parts[i], i == 0 ? 1 : 2, 10,
                                           QChar('0')));
  bar_->setValue(364 - static_cast<int>(days));
}
} // namespace nyear::ui
