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
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QStyle>

namespace {

// 使用图标主题中的标准箭头，并以高分辨率位图重新着色，避免依赖
// 自带 SVG 图标中的背景与阴影。
const int ICON_RASTER_SIZE = 128;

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
}

NavIconButton::Direction NavIconButton::direction() const
{
    return m_direction;
}

void NavIconButton::setDirection(Direction direction)
{
    if (m_direction == direction)
        return;

    m_direction = direction;
    updateIcon();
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
