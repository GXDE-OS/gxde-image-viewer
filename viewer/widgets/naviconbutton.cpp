/*
 * Copyright (C) 2016 ~ 2018 Deepin Technology Co., Ltd.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include "naviconbutton.h"
#include "application.h"
#include "controller/viewerthememanager.h"

#include <QColor>
#include <QEnterEvent>
#include <QEvent>
#include <QIcon>
#include <QPaintEvent>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QStyle>

namespace {

// 使用图标主题中的标准箭头，并以高分辨率位图重新着色，避免依赖
// 自带 SVG 图标中的背景与阴影。
const int ICON_RASTER_SIZE = 128;

// 悬浮切换按钮背景相对图标区域留出的边距（48px 图标对应 60x60 背景）。
const int BACKDROP_PADDING = 6;
const int BACKDROP_RADIUS = 12;

QPixmap tintPixmap(QPixmap pixmap, const QColor &color)
{
    pixmap.setDevicePixelRatio(1.0);

    QPainter painter(&pixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(pixmap.rect(), color);
    painter.end();

    return pixmap;
}

QPixmap themeIconPixmap(const QString &name, const QStyle *style)
{
    QIcon icon = QIcon::fromTheme(name);
    QPixmap pixmap = icon.pixmap(ICON_RASTER_SIZE, ICON_RASTER_SIZE);

    if (pixmap.isNull()) {
        const QStyle::StandardPixmap fallback =
                name == QLatin1String("go-previous") ? QStyle::SP_ArrowLeft
                                                     : QStyle::SP_ArrowRight;
        pixmap = style->standardIcon(fallback).pixmap(ICON_RASTER_SIZE,
                                                      ICON_RASTER_SIZE);
    }

    return pixmap;
}

}

NavIconButton::NavIconButton(Direction direction, QWidget *parent)
    : DIconButton(parent)
    , m_direction(direction)
{
    setFlat(true);
    setFocusPolicy(Qt::NoFocus);
    setCursor(Qt::PointingHandCursor);
    setStyleSheet(QStringLiteral("QPushButton { background: transparent; border: none; }"));

    updateIcon();

    connect(dApp->viewerTheme, &ViewerThemeManager::viewerThemeChanged,
            this, [this](ViewerThemeManager::AppTheme) {
        updateIcon();
    });

    connect(this, &QAbstractButton::pressed, this, [this]() { update(); });
    connect(this, &QAbstractButton::released, this, [this]() { update(); });
}

NavIconButton::Direction NavIconButton::direction() const
{
    return m_direction;
}

void NavIconButton::setBackdropEnabled(bool enabled)
{
    if (m_backdropEnabled == enabled)
        return;

    m_backdropEnabled = enabled;
    update();
}

bool NavIconButton::isBackdropEnabled() const
{
    return m_backdropEnabled;
}

void NavIconButton::setDirection(Direction direction)
{
    if (m_direction == direction)
        return;

    m_direction = direction;
    updateIcon();
}

void NavIconButton::paintEvent(QPaintEvent *event)
{
    if (m_backdropEnabled) {
        QPainter painter(this);
        paintBackdrop(&painter);
    }

    DIconButton::paintEvent(event);
}

void NavIconButton::enterEvent(QEnterEvent *event)
{
    DIconButton::enterEvent(event);
    update();
}

void NavIconButton::leaveEvent(QEvent *event)
{
    DIconButton::leaveEvent(event);
    update();
}

void NavIconButton::paintBackdrop(QPainter *painter) const
{
    painter->setRenderHint(QPainter::Antialiasing, true);

    const bool dark = dApp->viewerTheme->getCurrentTheme() == ViewerThemeManager::Dark;
    const bool hovered = underMouse();
    const bool pressed = isDown();

    QColor background;
    QColor border;
    if (dark) {
        background = pressed ? QColor(0, 0, 0, 210)
                             : hovered ? QColor(0, 0, 0, 184)
                                       : QColor(0, 0, 0, 153);
        border = QColor(255, 255, 255, 51);
    } else {
        background = pressed ? QColor(255, 255, 255, 255)
                             : hovered ? QColor(255, 255, 255, 245)
                                       : QColor(255, 255, 255, 224);
        border = QColor(0, 0, 0, 31);
    }

    const QSize iconSz = iconSize();
    const int iconSide = iconSz.isValid() ? qMax(iconSz.width(), iconSz.height()) : 48;
    const int side = iconSide + BACKDROP_PADDING * 2;
    const QRectF rect((width() - side) / 2.0, (height() - side) / 2.0, side, side);

    painter->setPen(QPen(border, 1));
    painter->setBrush(background);
    painter->drawRoundedRect(rect.adjusted(0.5, 0.5, -0.5, -0.5),
                             BACKDROP_RADIUS, BACKDROP_RADIUS);
}

void NavIconButton::updateIcon()
{
    const bool dark = dApp->viewerTheme->getCurrentTheme() == ViewerThemeManager::Dark;
    const QColor normal = dark ? QColor(220, 220, 220) : QColor(48, 48, 48);
    const QColor active = dark ? QColor(255, 255, 255) : QColor(0, 0, 0);
    const QColor disabled = dark ? QColor(124, 124, 124) : QColor(160, 160, 160);

    const QString name = m_direction == Previous ? QStringLiteral("go-previous")
                                                 : QStringLiteral("go-next");
    const QPixmap base = themeIconPixmap(name, style());

    if (base.isNull())
        return;

    QIcon icon;
    icon.addPixmap(tintPixmap(base, normal), QIcon::Normal, QIcon::Off);
    icon.addPixmap(tintPixmap(base, active), QIcon::Active, QIcon::Off);
    icon.addPixmap(tintPixmap(base, disabled), QIcon::Disabled, QIcon::Off);
    setIcon(icon);
}
