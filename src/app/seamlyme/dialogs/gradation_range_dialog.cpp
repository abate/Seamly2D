/******************************************************************************
 *   @file   gradation_range_dialog.cpp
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

#include "gradation_range_dialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

//---------------------------------------------------------------------------------------------------------------------
GradationRangeDialog::GradationRangeDialog(const QStringList &allSizes,
                                           const QStringList &allHeights,
                                           int currentSizeMin, int currentSizeMax,
                                           int currentHeightMin, int currentHeightMax,
                                           int baseSize, int baseHeight,
                                           QWidget *parent)
    : QDialog(parent)
    , m_sizeFrom(new QComboBox(this))
    , m_sizeTo(new QComboBox(this))
    , m_heightFrom(new QComboBox(this))
    , m_heightTo(new QComboBox(this))
    , m_allSizes(allSizes)
    , m_allHeights(allHeights)
    , m_baseSize(baseSize)
    , m_baseHeight(baseHeight)
    , m_buttonBox(nullptr)
{
    setWindowTitle(tr("Gradation Range"));
    setupUI();

    // Set current values
    int idx = m_sizeFrom->findText(QString::number(currentSizeMin));
    if (idx != -1)
    {
        m_sizeFrom->setCurrentIndex(idx);
    }

    idx = m_sizeTo->findText(QString::number(currentSizeMax));
    if (idx != -1)
    {
        m_sizeTo->setCurrentIndex(idx);
    }

    idx = m_heightFrom->findText(QString::number(currentHeightMin));
    if (idx != -1)
    {
        m_heightFrom->setCurrentIndex(idx);
    }

    idx = m_heightTo->findText(QString::number(currentHeightMax));
    if (idx != -1)
    {
        m_heightTo->setCurrentIndex(idx);
    }

    constrainComboBoxes();

    connect(m_sizeFrom, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &GradationRangeDialog::sizeFromChanged);
    connect(m_sizeTo, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &GradationRangeDialog::sizeToChanged);
    connect(m_heightFrom, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &GradationRangeDialog::heightFromChanged);
    connect(m_heightTo, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &GradationRangeDialog::heightToChanged);
}

//---------------------------------------------------------------------------------------------------------------------
GradationRangeDialog::~GradationRangeDialog()
{
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::sizeMin() const
{
    return m_sizeFrom->currentText().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::sizeMax() const
{
    return m_sizeTo->currentText().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::heightMin() const
{
    return m_heightFrom->currentText().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::heightMax() const
{
    return m_heightTo->currentText().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::sizeFromChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::sizeToChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::heightFromChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::heightToChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::validate()
{
    const int sMin = sizeMin();
    const int sMax = sizeMax();
    const int hMin = heightMin();
    const int hMax = heightMax();

    const bool valid = (sMin <= m_baseSize && sMax >= m_baseSize &&
                        hMin <= m_baseHeight && hMax >= m_baseHeight &&
                        sMin <= sMax && hMin <= hMax);

    m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(valid);
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Sizes group
    QGroupBox *sizeGroup = new QGroupBox(tr("Sizes"), this);
    QFormLayout *sizeLayout = new QFormLayout(sizeGroup);

    m_sizeFrom->addItems(m_allSizes);
    m_sizeTo->addItems(m_allSizes);

    sizeLayout->addRow(tr("From:"), m_sizeFrom);
    sizeLayout->addRow(tr("To:"), m_sizeTo);

    mainLayout->addWidget(sizeGroup);

    // Heights group
    QGroupBox *heightGroup = new QGroupBox(tr("Heights"), this);
    QFormLayout *heightLayout = new QFormLayout(heightGroup);

    m_heightFrom->addItems(m_allHeights);
    m_heightTo->addItems(m_allHeights);

    heightLayout->addRow(tr("From:"), m_heightFrom);
    heightLayout->addRow(tr("To:"), m_heightTo);

    mainLayout->addWidget(heightGroup);

    // Button box
    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(m_buttonBox);

    setLayout(mainLayout);
    resize(300, 250);
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::constrainComboBoxes()
{
    // Ensure From <= To for sizes
    const int sFromVal = m_sizeFrom->currentText().toInt();
    const int sToVal = m_sizeTo->currentText().toInt();
    if (sFromVal > sToVal)
    {
        // Adjust To to match From
        const int idx = m_sizeTo->findText(m_sizeFrom->currentText());
        if (idx != -1)
        {
            m_sizeTo->blockSignals(true);
            m_sizeTo->setCurrentIndex(idx);
            m_sizeTo->blockSignals(false);
        }
    }

    // Ensure From <= To for heights
    const int hFromVal = m_heightFrom->currentText().toInt();
    const int hToVal = m_heightTo->currentText().toInt();
    if (hFromVal > hToVal)
    {
        const int idx = m_heightTo->findText(m_heightFrom->currentText());
        if (idx != -1)
        {
            m_heightTo->blockSignals(true);
            m_heightTo->setCurrentIndex(idx);
            m_heightTo->blockSignals(false);
        }
    }

    validate();
}
