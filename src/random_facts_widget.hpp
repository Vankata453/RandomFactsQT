//  RandomFactsQT
//  Copyright (C) 2025 provigz (Vankata453)
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/>.

#pragma once

#include <QWidget>

class QLabel;

class RandomFactsWidget final : public QWidget
{
private:
  static RandomFactsWidget* s_current;

public:
  static inline RandomFactsWidget* current() { return s_current; }

public:
  RandomFactsWidget(QWidget* parent = nullptr);
  ~RandomFactsWidget() override;

protected:
  void enterEvent(QEvent* event) override;
  void leaveEvent(QEvent* event) override;

  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;

private:
  void update_cursor(const QPoint& mouse_pos);

private:
  QWidget* const m_head_widget;
  QLabel* const m_head_label;
  QWidget* const m_content_widget;

  bool m_dragging;
  QPoint m_drag_start_pos;

  enum ResizeDir { RESIZE_NONE = 0, RESIZE_LEFT, RESIZE_RIGHT };
  ResizeDir m_resizing;
  int m_resize_start_width;
  int m_resize_start_x;
  int m_resize_start_cursor_x;

private:
  RandomFactsWidget(const RandomFactsWidget&) = delete;
  RandomFactsWidget& operator=(const RandomFactsWidget&) = delete;
};
