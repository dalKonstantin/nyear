#pragma once

#include <QBasicTimer>
#include <QElapsedTimer>
#include <QPixmap>
#include <QWidget>

#include <vector>

namespace nyear::ui {

// Animated background: a misty night forest, snowfall and a tree of lights.
class WinterScene : public QWidget {
  Q_OBJECT

public:
  explicit WinterScene(QWidget *parent = nullptr);

  // Vertical space taken by the widgets on top; the tree is fitted between.
  void set_insets(int top, int bottom);

protected:
  void paintEvent(QPaintEvent *event) override;
  void timerEvent(QTimerEvent *event) override;
  void showEvent(QShowEvent *event) override;
  void hideEvent(QHideEvent *event) override;

private:
  // Positions are fractions of the widget size, so resizing keeps them valid.
  struct Flake {
    double x, y;
    double radius;
    double speed; // screen heights per second
    double phase;
    double opacity;
  };

  // A point on the tree's cone.
  struct Light {
    double level; // 0 at the top, 1 at the bottom
    double angle;
    double spread; // distance from the axis, 1 is the cone's surface
    double size;
    double phase;
  };

  void render_background();
  void draw_tree(QPainter &p) const;
  void draw_snow(QPainter &p) const;

  std::vector<Flake> flakes_;
  std::vector<Light> lights_;
  QPixmap background_;
  QPixmap glow_; // shared sprite, much cheaper than a gradient per light
  QBasicTimer timer_;
  QElapsedTimer clock_;
  double time_ = 0; // seconds of animation
  int top_inset_ = 0;
  int bottom_inset_ = 0;
};

} // namespace nyear::ui
