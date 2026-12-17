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
#ifndef NAVICONBUTTON_H
#define NAVICONBUTTON_H

#include <DIconButton>

class NavIconButton : public Dtk::Widget::DIconButton
{
    Q_OBJECT

public:
    enum Direction {
        Previous,
        Next
    };

    explicit NavIconButton(Direction direction, QWidget *parent = nullptr);

    Direction direction() const;
    void setDirection(Direction direction);

private:
    void updateIcon();

    Direction m_direction;
};

#endif // NAVICONBUTTON_H
