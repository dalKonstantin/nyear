#include <nyear/ui/progress_line.hpp>

#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>

namespace nyear::ui {

ProgressLine::ProgressLine(QWidget *parent) : QProgressBar(parent) {
  setTextVisible(false);
  setFixedHeight(20);
}

void ProgressLine::paintEvent(QPaintEvent *) {
  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);
  p.setPen(Qt::NoPen);

  const double margin = height() / 2.0; // room for the glow at both ends
  const double y = height() / 2.0;
  const double length = width() - 2 * margin;
  const int range = maximum() - minimum();
  const double done = range > 0 ? double(value() - minimum()) / range : 0;
  const QPointF tip(margin + length * done, y);

  p.fillRect(QRectF(margin, y - 0.5, length, 1), QColor(255, 255, 255, 45));

  QLinearGradient line(margin, 0, tip.x(), 0);
  line.setColorAt(0, QColor(255, 214, 150, 40));
  line.setColorAt(1, QColor(255, 222, 170, 255));
  p.fillRect(QRectF(margin, y - 0.75, length * done, 1.5), line);

  QRadialGradient glow(tip, margin);
  glow.setColorAt(0, QColor(255, 205, 130, 190));
  glow.setColorAt(1, QColor(255, 205, 130, 0));
  p.setBrush(glow);
  p.drawEllipse(tip, margin, margin);
  p.setBrush(QColor("#fff3dc"));
  p.drawEllipse(tip, 2.5, 2.5);
}

} // namespace nyear::ui
