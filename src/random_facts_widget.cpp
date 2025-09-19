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

#include "random_facts_widget.hpp"

#include "fact_manager.hpp"

#include <QBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMouseEvent>
#include <QScreen>

#define WIDGET_MIN_SIZE       300
#define HEAD_WIDGET_HEIGHT    50
#define CONTENT_WIDGET_HEIGHT 300

RandomFactsWidget* RandomFactsWidget::s_current = nullptr;

RandomFactsWidget::RandomFactsWidget(QWidget* parent) :
  QWidget(parent),
  m_head_widget(new QWidget(this)),
  m_head_label(new QLabel("Sleeping", m_head_widget)),
  m_content_widget(new QWidget(this)),
  m_dragging(false),
  m_drag_start_pos(0, 0),
  m_resizing(RESIZE_NONE),
  m_resize_start_width(0),
  m_resize_start_x(0),
  m_resize_start_cursor_x(0)
{
  setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
  setAttribute(Qt::WA_DeleteOnClose);
  setAttribute(Qt::WA_TranslucentBackground);
  setMinimumWidth(300);
  setMaximumHeight(HEAD_WIDGET_HEIGHT);
  setStyleSheet("color: white; font-size: 14px; padding: 10px;");

  // Move to top-right
  move(screen()->geometry().topRight() - QPoint(WIDGET_MIN_SIZE - 1, 0));

  m_head_widget->setFixedHeight(HEAD_WIDGET_HEIGHT);
  m_head_widget->setStyleSheet("background-color: rgba(30, 30, 30, 100);");
  m_head_widget->setCursor(Qt::PointingHandCursor);

  QLabel* moon_icon_label = new QLabel(m_head_widget);
  QPixmap moon_pixmap("data/images/icons/moon.png");
  moon_icon_label->setPixmap(moon_pixmap.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
  moon_icon_label->setFixedWidth(50);
  moon_icon_label->setStyleSheet("padding-right: 0px;");

  m_head_label->setStyleSheet("padding-left: 0px;");

  m_content_widget->setFixedHeight(0);
  m_content_widget->setStyleSheet("background-color: rgba(30, 30, 30, 200);");

  QHBoxLayout* head_layout = new QHBoxLayout(m_head_widget);
  head_layout->addWidget(moon_icon_label);
  head_layout->addWidget(m_head_label);
  head_layout->setContentsMargins(0, 0, 0, 0);
  head_layout->setSpacing(0);

  QVBoxLayout* content_layout = new QVBoxLayout(m_content_widget);

  QVBoxLayout* layout = new QVBoxLayout(this);
  layout->addWidget(m_head_widget, 0);
  layout->addWidget(m_content_widget, 1);
  layout->setContentsMargins(0, 0, 0, 0);
  layout->setSpacing(0);

  setMouseTracking(true);
  m_head_widget->setMouseTracking(true);
  m_head_widget->setAttribute(Qt::WA_TransparentForMouseEvents, true);
  m_content_widget->setMouseTracking(true);
  m_content_widget->setAttribute(Qt::WA_TransparentForMouseEvents, true);
  moon_icon_label->setMouseTracking(true);
  m_head_label->setMouseTracking(true);

  s_current = this;
}

RandomFactsWidget::~RandomFactsWidget()
{
  s_current = nullptr;
}

void
RandomFactsWidget::enterEvent(QEvent* event)
{
  const QPoint mouse_pos = mapFromGlobal(QCursor::pos());
  if (mouse_pos.y() > m_head_widget->height())
    return;

  setMaximumHeight(HEAD_WIDGET_HEIGHT + CONTENT_WIDGET_HEIGHT);
  m_content_widget->setFixedHeight(CONTENT_WIDGET_HEIGHT);
}

void
RandomFactsWidget::leaveEvent(QEvent* event)
{
  setMaximumHeight(HEAD_WIDGET_HEIGHT);
  m_content_widget->setFixedHeight(0);
}

void
RandomFactsWidget::mousePressEvent(QMouseEvent* event)
{
  if (event->button() == Qt::LeftButton)
  {
    if (event->pos().x() < 5) // Resize (left)
    {
      m_resizing = RESIZE_LEFT;
      m_resize_start_width = width();
      m_resize_start_x = geometry().x();
      m_resize_start_cursor_x = event->globalPos().x();
    }
    else if (event->pos().x() > width() - 5) // Resize (right)
    {
      m_resizing = RESIZE_RIGHT;
      m_resize_start_width = width();
      m_resize_start_cursor_x = event->globalPos().x();
    }
    else if (event->pos().y() <= m_head_widget->height())
    {
      m_dragging = true;
      m_drag_start_pos = event->globalPos() - geometry().topLeft();
    }
  }
}

void
RandomFactsWidget::mouseMoveEvent(QMouseEvent* event)
{
  if (event->buttons() & Qt::LeftButton)
  {
    if (m_dragging)
    {
      move(event->globalPos() - m_drag_start_pos);
      setCursor(Qt::DragMoveCursor);
      return;
    }

    if (m_resizing == RESIZE_LEFT)
    {
      const int resize_factor = m_resize_start_cursor_x - event->globalPos().x();
      if (resize_factor >= 0 || width() + resize_factor > minimumWidth()) // Prevent just moving widget if minimum width reached
      {
        setGeometry(QRect(m_resize_start_x - resize_factor, geometry().y(),
                          m_resize_start_width + resize_factor, height()));
      }
    }
    else if (m_resizing == RESIZE_RIGHT)
    {
      resize(m_resize_start_width + (event->globalPos().x() - m_resize_start_cursor_x), height());
    }
  }

  update_cursor(event->pos());
}

void
RandomFactsWidget::mouseReleaseEvent(QMouseEvent* event)
{
  if (event->button() == Qt::LeftButton)
  {
    m_dragging = false;
    m_resizing = RESIZE_NONE;
  }

  update_cursor(event->pos());
}

void
RandomFactsWidget::update_cursor(const QPoint& mouse_pos)
{
  setCursor(m_resizing || mouse_pos.x() < 5 || mouse_pos.x() > width() - 5
    ? Qt::SizeHorCursor
    : (mouse_pos.y() <= m_head_widget->height() ? Qt::PointingHandCursor : Qt::ArrowCursor));
}
