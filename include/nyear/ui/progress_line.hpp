#pragma once

#include <QProgressBar>

namespace nyear::ui {

// Progress bar drawn as a hairline with a glowing point at the current value.
class ProgressLine : public QProgressBar {
  Q_OBJECT

public:
  explicit ProgressLine(QWidget *parent = nullptr);

protected:
  void paintEvent(QPaintEvent *event) override;
};

} // namespace nyear::ui
