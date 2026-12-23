#include <nyear/ui/winter_scene.hpp>

#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <QRandomGenerator>
#include <QTimerEvent>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace nyear::ui {
namespace {
constexpr double kPi = std::numbers::pi;
constexpr int kFlakeCount = 110;
constexpr int kSpiralLights = 330;
constexpr int kInnerLights = 170;
constexpr double kSpiralTurns = 7;
constexpr int kFrameMs = 33;
constexpr int kGlowSize = 64;

QPixmap make_glow() {
  QPixmap sprite(kGlowSize, kGlowSize);
  sprite.fill(Qt::transparent);
  const double c = kGlowSize / 2.0;
  QRadialGradient g(c, c, c);
  g.setColorAt(0.0, QColor(255, 248, 230, 255));
  g.setColorAt(0.14, QColor(255, 226, 170, 235));
  g.setColorAt(0.32, QColor(255, 190, 105, 70));
  g.setColorAt(1.0, QColor(255, 170, 80, 0));
  QPainter p(&sprite);
  p.setPen(Qt::NoPen);
  p.setBrush(g);
  p.drawEllipse(QPointF(c, c), c, c);
  return sprite;
}

// Jagged silhouette of a single fir.
void add_fir(QPainterPath &path, double x, double base, double height,
             QRandomGenerator &rng) {
  constexpr int kTiers = 9;
  const double half = height * 0.19;
  QPolygonF left, right;
  for (int i = 1; i <= kTiers; ++i) {
    const double t = double(i) / kTiers;
    const double y = base - height * (1 - t);
    const double reach = half * t * (0.8 + 0.4 * rng.generateDouble());
    const double reach2 = half * t * (0.8 + 0.4 * rng.generateDouble());
    left << QPointF(x - reach, y) << QPointF(x - reach * 0.5, y - height * 0.015);
    right << QPointF(x + reach2, y)
          << QPointF(x + reach2 * 0.5, y - height * 0.015);
  }
  QPolygonF fir;
  fir << QPointF(x, base - height);
  fir << right;
  for (auto it = left.crbegin(); it != left.crend(); ++it)
    fir << *it;
  path.addPolygon(fir);
  path.closeSubpath();
}

// Four-pointed sparkle with concave sides.
QPainterPath sparkle_path(QPointF c, double w, double h) {
  QPainterPath path(c + QPointF(0, -h));
  path.quadTo(c, c + QPointF(w, 0));
  path.quadTo(c, c + QPointF(0, h));
  path.quadTo(c, c + QPointF(-w, 0));
  path.quadTo(c, c + QPointF(0, -h));
  return path;
}
} // namespace

WinterScene::WinterScene(QWidget *parent)
    : QWidget(parent), glow_(make_glow()) {
  setAttribute(Qt::WA_OpaquePaintEvent);

  auto *rng = QRandomGenerator::global();
  const auto rnd = [rng] { return rng->generateDouble(); };

  flakes_.reserve(kFlakeCount);
  for (int i = 0; i < kFlakeCount; ++i) {
    const double depth = std::pow(rnd(), 2.5); // mostly small distant flakes
    flakes_.push_back({rnd(), rnd(), 0.6 + 1.9 * depth, 0.02 + 0.05 * depth,
                       rnd() * 2 * kPi, 0.25 + 0.45 * rnd()});
  }

  lights_.reserve(kSpiralLights + kInnerLights);
  for (int i = 0; i < kSpiralLights; ++i) {
    // The square root spaces lights evenly along the widening spiral.
    const double level = std::sqrt((i + 0.5) / kSpiralLights);
    lights_.push_back({level, level * kSpiralTurns * 2 * kPi, 1.0,
                       0.75 + 0.5 * rnd(), rnd() * 2 * kPi});
  }
  for (int i = 0; i < kInnerLights; ++i) {
    lights_.push_back({std::sqrt(rnd()), rnd() * 2 * kPi, 0.3 + 0.65 * rnd(),
                       0.3 + 0.35 * rnd(), rnd() * 2 * kPi});
  }
}

void WinterScene::set_insets(int top, int bottom) {
  top_inset_ = top;
  bottom_inset_ = bottom;
  update();
}

void WinterScene::showEvent(QShowEvent *event) {
  QWidget::showEvent(event);
  clock_.start();
  timer_.start(kFrameMs, this);
}

void WinterScene::hideEvent(QHideEvent *event) {
  timer_.stop();
  QWidget::hideEvent(event);
}

void WinterScene::timerEvent(QTimerEvent *event) {
  if (event->timerId() != timer_.timerId()) {
    QWidget::timerEvent(event);
    return;
  }
  // Clamp so the snow does not jump after the machine sleeps.
  const double dt = std::min(clock_.restart() / 1000.0, 0.1);
  time_ += dt;
  for (auto &f : flakes_) {
    f.y += f.speed * dt;
    if (f.y > 1.02) {
      f.y = -0.02;
      f.x = QRandomGenerator::global()->generateDouble();
    }
  }
  update();
}

void WinterScene::render_background() {
  const double dpr = devicePixelRatioF();
  background_ = QPixmap(size() * dpr);
  background_.setDevicePixelRatio(dpr);

  const double w = width();
  const double h = height();
  QPainter p(&background_);
  p.setRenderHint(QPainter::Antialiasing);

  QLinearGradient sky(0, 0, 0, h);
  sky.setColorAt(0, QColor("#070b14"));
  sky.setColorAt(0.5, QColor("#111c2e"));
  sky.setColorAt(0.85, QColor("#2a3b52"));
  p.fillRect(rect(), sky);

  // Fixed seed: the forest stays the same when the window is resized.
  QRandomGenerator rng(2027);
  p.setPen(Qt::NoPen);

  // Forest layers from far to near, each sinking into mist.
  struct Layer {
    double base, height;
    QColor color;
  };
  const Layer layers[] = {{0.84, 0.20, QColor("#22324a")},
                          {0.87, 0.26, QColor("#182538")},
                          {0.90, 0.33, QColor("#0e1726")}};
  for (const auto &layer : layers) {
    QPainterPath forest;
    forest.setFillRule(Qt::WindingFill);
    const double step = h * layer.height * 0.24;
    for (double x = -step; x < w + step;
         x += step * (0.6 + 0.8 * rng.generateDouble())) {
      // Lower towards the centre: a clearing for the tree of lights.
      const double edge = std::abs(x / w - 0.5) * 2;
      const double tall = h * layer.height * (0.45 + 0.55 * edge) *
                          (0.7 + 0.45 * rng.generateDouble());
      add_fir(forest, x, h * layer.base, tall, rng);
    }
    p.setBrush(layer.color);
    p.drawPath(forest);

    QLinearGradient mist(0, h * (layer.base - 0.16), 0, h * layer.base);
    mist.setColorAt(0, QColor(120, 145, 180, 0));
    mist.setColorAt(1, QColor(120, 145, 180, 60));
    p.fillRect(QRectF(0, h * (layer.base - 0.16), w, h * 0.16), mist);
  }

  QPainterPath ground(QPointF(0, h * 0.85));
  ground.cubicTo(w * 0.3, h * 0.80, w * 0.65, h * 0.87, w, h * 0.83);
  ground.lineTo(w, h);
  ground.lineTo(0, h);
  ground.closeSubpath();
  QLinearGradient snow(0, h * 0.82, 0, h);
  snow.setColorAt(0, QColor("#4d617d"));
  snow.setColorAt(1, QColor("#18243a"));
  p.setBrush(snow);
  p.drawPath(ground);
}

void WinterScene::draw_tree(QPainter &p) const {
  const double top = top_inset_ + 44;
  const double base = height() - bottom_inset_ - 34;
  const double full = base - top;
  if (full < 60)
    return;

  const double cx = width() / 2.0;
  const double half = std::min(full * 0.36, width() * 0.3);
  constexpr double kTilt = 0.2; // how much the cone is seen from above

  // Warm light spilled over the snow.
  p.save();
  p.translate(cx, base);
  p.scale(1, 0.2);
  QRadialGradient pool(QPointF(0, 0), half * 2.1);
  pool.setColorAt(0, QColor(255, 196, 120, 120));
  pool.setColorAt(1, QColor(255, 180, 100, 0));
  p.setPen(Qt::NoPen);
  p.setBrush(pool);
  p.drawEllipse(QPointF(0, 0), half * 2.1, half * 2.1);
  p.restore();

  p.save();
  p.setCompositionMode(QPainter::CompositionMode_Plus);
  p.setRenderHint(QPainter::SmoothPixmapTransform);
  const double unit = std::clamp(full * 0.036, 7.0, 18.0);
  const QRectF source(glow_.rect());
  for (const auto &l : lights_) {
    const double a = l.angle + time_ * 0.22;
    const double r = half * l.level * l.spread;
    const double depth = std::sin(a); // 1 faces the viewer
    const QPointF c(cx + r * std::cos(a),
                    top + full * l.level + r * kTilt * (depth - 1) * 0.5);
    const double twinkle = 0.78 + 0.22 * std::sin(time_ * 1.7 + l.phase);
    const double s = unit * l.size * (0.8 + 0.2 * depth);
    p.setOpacity((0.6 + 0.4 * depth) * twinkle);
    p.drawPixmap(QRectF(c.x() - s / 2, c.y() - s / 2, s, s), glow_, source);
  }

  const QPointF star(cx, top - 6);
  const double pulse = 0.85 + 0.15 * std::sin(time_ * 1.3);
  const double halo = unit * 6;
  p.setOpacity(0.55 * pulse);
  p.drawPixmap(QRectF(star.x() - halo / 2, star.y() - halo / 2, halo, halo),
               glow_, source);
  p.restore();

  p.setPen(Qt::NoPen);
  p.setBrush(QColor("#fff6e4"));
  p.drawPath(sparkle_path(star, unit * 0.8, unit * 1.45 * pulse));
}

void WinterScene::draw_snow(QPainter &p) const {
  p.setPen(Qt::NoPen);
  for (const auto &f : flakes_) {
    const double sway = std::sin(time_ * 0.6 + f.phase) * 7 * f.radius;
    p.setBrush(QColor::fromRgbF(0.92f, 0.95f, 1.0f, float(f.opacity)));
    p.drawEllipse(QPointF(f.x * width() + sway, f.y * height()), f.radius,
                  f.radius);
  }
}

void WinterScene::paintEvent(QPaintEvent *) {
  if (background_.isNull() ||
      background_.size() != size() * devicePixelRatioF())
    render_background();

  QPainter p(this);
  p.drawPixmap(0, 0, background_);
  p.setRenderHint(QPainter::Antialiasing);
  draw_tree(p);
  draw_snow(p);
}

} // namespace nyear::ui
