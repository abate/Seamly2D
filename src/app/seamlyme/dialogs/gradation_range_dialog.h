/******************************************************************************
 *   @file   gradation_range_dialog.h
 **  @author Claude Code
 **  @date   29 Mar, 2026
 **
 **  @brief  Dialog for restricting the active size and height range in a
 **          multisize measurement file.
 **  @copyright
 **  This source code is part of the Seamly2D project, a pattern making
 **  program to create and model patterns of clothing.
 **  Copyright (C) 2017-2026 Seamly2D project
 **  <https://github.com/fashionfreedom/seamly2d> All Rights Reserved.
 **
 **  Seamly2D is free software: you can redistribute it and/or modify
 **  it under the terms of the GNU General Public License as published by
 **  the Free Software Foundation, either version 3 of the License, or
 **  (at your option) any later version.
 **
 **  Seamly2D is distributed in the hope that it will be useful,
 **  but WITHOUT ANY WARRANTY; without even the implied warranty of
 **  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 **  GNU General Public License for more details.
 **
 **  You should have received a copy of the GNU General Public License
 **  along with Seamly2D.  If not, see <http://www.gnu.org/licenses/>.
 **
 *************************************************************************/

#ifndef GRADATION_RANGE_DIALOG_H
#define GRADATION_RANGE_DIALOG_H

#include <QDialog>

class QComboBox;

class GradationRangeDialog : public QDialog
{
    Q_OBJECT

public:
    GradationRangeDialog(const QStringList &allSizes,
                         const QStringList &allHeights,
                         int currentSizeMin, int currentSizeMax,
                         int currentHeightMin, int currentHeightMax,
                         int baseSize, int baseHeight,
                         QWidget *parent = nullptr);
    ~GradationRangeDialog();

    int sizeMin() const;
    int sizeMax() const;
    int heightMin() const;
    int heightMax() const;

private slots:
    void sizeFromChanged(int index);
    void sizeToChanged(int index);
    void heightFromChanged(int index);
    void heightToChanged(int index);
    void validate();

private:
    Q_DISABLE_COPY(GradationRangeDialog)

    QComboBox *m_sizeFrom;
    QComboBox *m_sizeTo;
    QComboBox *m_heightFrom;
    QComboBox *m_heightTo;

    QStringList m_allSizes;
    QStringList m_allHeights;
    int         m_baseSize;
    int         m_baseHeight;

    class QDialogButtonBox *m_buttonBox;

    void setupUI();
    void constrainComboBoxes();
};

#endif // GRADATION_RANGE_DIALOG_H
