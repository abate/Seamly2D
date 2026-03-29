/******************************************************************************
 *   @file   gradation_range_dialog.cpp
 **  @author Claude Code
 **  @date   29 Mar, 2026
 **
 **  @brief  Dialog for restricting the active size and height range in a
 **          multisize measurement file, and for editing optional display
 **          labels for each size/height value.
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
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTabWidget>
#include <QVBoxLayout>

//---------------------------------------------------------------------------------------------------------------------
GradationRangeDialog::GradationRangeDialog(const QStringList &allSizes,
                                           const QStringList &allHeights,
                                           int currentSizeMin, int currentSizeMax,
                                           int currentHeightMin, int currentHeightMax,
                                           int baseSize, int baseHeight,
                                           const QMap<int, QString> &sizeLabels,
                                           const QMap<int, QString> &heightLabels,
                                           QWidget *parent)
    : QDialog(parent)
    , m_tabWidget(new QTabWidget(this))
    , m_sizeFrom(new QComboBox(this))
    , m_sizeTo(new QComboBox(this))
    , m_heightFrom(new QComboBox(this))
    , m_heightTo(new QComboBox(this))
    , m_sizeLabelsTable(new QTableWidget(this))
    , m_heightLabelsTable(new QTableWidget(this))
    , m_allSizes(allSizes)
    , m_allHeights(allHeights)
    , m_baseSize(baseSize)
    , m_baseHeight(baseHeight)
    , m_sizeLabels(sizeLabels)
    , m_heightLabels(heightLabels)
    , m_buttonBox(nullptr)
{
    setWindowTitle(tr("Gradation Range"));
    setupUI();

    // Set current values using data (numeric values stored in UserRole)
    int idx = m_sizeFrom->findData(currentSizeMin);
    if (idx != -1)
    {
        m_sizeFrom->setCurrentIndex(idx);
    }

    idx = m_sizeTo->findData(currentSizeMax);
    if (idx != -1)
    {
        m_sizeTo->setCurrentIndex(idx);
    }

    idx = m_heightFrom->findData(currentHeightMin);
    if (idx != -1)
    {
        m_heightFrom->setCurrentIndex(idx);
    }

    idx = m_heightTo->findData(currentHeightMax);
    if (idx != -1)
    {
        m_heightTo->setCurrentIndex(idx);
    }

    constrainComboBoxes();
    rebuildLabelsTab();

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
    return m_sizeFrom->currentData().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::sizeMax() const
{
    return m_sizeTo->currentData().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::heightMin() const
{
    return m_heightFrom->currentData().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
int GradationRangeDialog::heightMax() const
{
    return m_heightTo->currentData().toInt();
}

//---------------------------------------------------------------------------------------------------------------------
QMap<int, QString> GradationRangeDialog::sizeLabels() const
{
    QMap<int, QString> map;
    for (int row = 0; row < m_sizeLabelsTable->rowCount(); ++row)
    {
        QLineEdit *edit = qobject_cast<QLineEdit *>(m_sizeLabelsTable->cellWidget(row, 1));
        if (edit && !edit->text().trimmed().isEmpty())
        {
            QTableWidgetItem *item = m_sizeLabelsTable->item(row, 0);
            if (item)
            {
                map.insert(item->data(Qt::UserRole).toInt(), edit->text().trimmed());
            }
        }
    }
    return map;
}

//---------------------------------------------------------------------------------------------------------------------
QMap<int, QString> GradationRangeDialog::heightLabels() const
{
    QMap<int, QString> map;
    for (int row = 0; row < m_heightLabelsTable->rowCount(); ++row)
    {
        QLineEdit *edit = qobject_cast<QLineEdit *>(m_heightLabelsTable->cellWidget(row, 1));
        if (edit && !edit->text().trimmed().isEmpty())
        {
            QTableWidgetItem *item = m_heightLabelsTable->item(row, 0);
            if (item)
            {
                map.insert(item->data(Qt::UserRole).toInt(), edit->text().trimmed());
            }
        }
    }
    return map;
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::sizeFromChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
    rebuildLabelsTab();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::sizeToChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
    rebuildLabelsTab();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::heightFromChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
    rebuildLabelsTab();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::heightToChanged(int index)
{
    Q_UNUSED(index)
    constrainComboBoxes();
    rebuildLabelsTab();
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
void GradationRangeDialog::clearSizeLabels()
{
    for (int row = 0; row < m_sizeLabelsTable->rowCount(); ++row)
    {
        QLineEdit *edit = qobject_cast<QLineEdit *>(m_sizeLabelsTable->cellWidget(row, 1));
        if (edit)
        {
            edit->clear();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::clearHeightLabels()
{
    for (int row = 0; row < m_heightLabelsTable->rowCount(); ++row)
    {
        QLineEdit *edit = qobject_cast<QLineEdit *>(m_heightLabelsTable->cellWidget(row, 1));
        if (edit)
        {
            edit->clear();
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // --- Range tab ---
    QWidget *rangeTab = new QWidget(this);
    QVBoxLayout *rangeLayout = new QVBoxLayout(rangeTab);

    // Sizes group
    QGroupBox *sizeGroup = new QGroupBox(tr("Sizes"), rangeTab);
    QFormLayout *sizeLayout = new QFormLayout(sizeGroup);

    for (const QString &s : m_allSizes)
    {
        const int val = s.toInt();
        m_sizeFrom->addItem(s, val);
        m_sizeTo->addItem(s, val);
    }

    sizeLayout->addRow(tr("From:"), m_sizeFrom);
    sizeLayout->addRow(tr("To:"), m_sizeTo);

    rangeLayout->addWidget(sizeGroup);

    // Heights group
    QGroupBox *heightGroup = new QGroupBox(tr("Heights"), rangeTab);
    QFormLayout *heightLayout = new QFormLayout(heightGroup);

    for (const QString &s : m_allHeights)
    {
        const int val = s.toInt();
        m_heightFrom->addItem(s, val);
        m_heightTo->addItem(s, val);
    }

    heightLayout->addRow(tr("From:"), m_heightFrom);
    heightLayout->addRow(tr("To:"), m_heightTo);

    rangeLayout->addWidget(heightGroup);

    m_tabWidget->addTab(rangeTab, tr("Range"));

    // --- Labels tab ---
    QWidget *labelsTab = new QWidget(this);
    QVBoxLayout *labelsLayout = new QVBoxLayout(labelsTab);

    // Size labels
    QGroupBox *sizeLabelGroup = new QGroupBox(tr("Size Labels"), labelsTab);
    QVBoxLayout *sizeLabelLayout = new QVBoxLayout(sizeLabelGroup);
    m_sizeLabelsTable->setColumnCount(2);
    m_sizeLabelsTable->setHorizontalHeaderLabels(QStringList() << tr("Value") << tr("Label"));
    m_sizeLabelsTable->horizontalHeader()->setStretchLastSection(true);
    m_sizeLabelsTable->verticalHeader()->setVisible(false);
    m_sizeLabelsTable->setSelectionMode(QAbstractItemView::NoSelection);
    sizeLabelLayout->addWidget(m_sizeLabelsTable);

    QPushButton *clearSizeBtn = new QPushButton(tr("Clear All"), sizeLabelGroup);
    connect(clearSizeBtn, &QPushButton::clicked, this, &GradationRangeDialog::clearSizeLabels);
    sizeLabelLayout->addWidget(clearSizeBtn);

    labelsLayout->addWidget(sizeLabelGroup);

    // Height labels
    QGroupBox *heightLabelGroup = new QGroupBox(tr("Height Labels"), labelsTab);
    QVBoxLayout *heightLabelLayout = new QVBoxLayout(heightLabelGroup);
    m_heightLabelsTable->setColumnCount(2);
    m_heightLabelsTable->setHorizontalHeaderLabels(QStringList() << tr("Value") << tr("Label"));
    m_heightLabelsTable->horizontalHeader()->setStretchLastSection(true);
    m_heightLabelsTable->verticalHeader()->setVisible(false);
    m_heightLabelsTable->setSelectionMode(QAbstractItemView::NoSelection);
    heightLabelLayout->addWidget(m_heightLabelsTable);

    QPushButton *clearHeightBtn = new QPushButton(tr("Clear All"), heightLabelGroup);
    connect(clearHeightBtn, &QPushButton::clicked, this, &GradationRangeDialog::clearHeightLabels);
    heightLabelLayout->addWidget(clearHeightBtn);

    labelsLayout->addWidget(heightLabelGroup);

    m_tabWidget->addTab(labelsTab, tr("Labels"));

    mainLayout->addWidget(m_tabWidget);

    // Button box
    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(m_buttonBox);

    setLayout(mainLayout);
    resize(400, 450);
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::constrainComboBoxes()
{
    // Ensure From <= To for sizes
    const int sFromVal = m_sizeFrom->currentData().toInt();
    const int sToVal = m_sizeTo->currentData().toInt();
    if (sFromVal > sToVal)
    {
        // Adjust To to match From
        const int idx = m_sizeTo->findData(sFromVal);
        if (idx != -1)
        {
            m_sizeTo->blockSignals(true);
            m_sizeTo->setCurrentIndex(idx);
            m_sizeTo->blockSignals(false);
        }
    }

    // Ensure From <= To for heights
    const int hFromVal = m_heightFrom->currentData().toInt();
    const int hToVal = m_heightTo->currentData().toInt();
    if (hFromVal > hToVal)
    {
        const int idx = m_heightTo->findData(hFromVal);
        if (idx != -1)
        {
            m_heightTo->blockSignals(true);
            m_heightTo->setCurrentIndex(idx);
            m_heightTo->blockSignals(false);
        }
    }

    validate();
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::rebuildLabelsTab()
{
    // Save any in-progress edits before rebuilding
    QMap<int, QString> currentSizeEdits = sizeLabels();
    QMap<int, QString> currentHeightEdits = heightLabels();

    // Merge saved labels with in-progress edits (edits take precedence)
    QMap<int, QString> mergedSizeLabels = m_sizeLabels;
    for (auto it = currentSizeEdits.constBegin(); it != currentSizeEdits.constEnd(); ++it)
    {
        mergedSizeLabels.insert(it.key(), it.value());
    }

    QMap<int, QString> mergedHeightLabels = m_heightLabels;
    for (auto it = currentHeightEdits.constBegin(); it != currentHeightEdits.constEnd(); ++it)
    {
        mergedHeightLabels.insert(it.key(), it.value());
    }

    populateLabelTable(m_sizeLabelsTable, m_allSizes, mergedSizeLabels,
                       sizeMin(), sizeMax());
    populateLabelTable(m_heightLabelsTable, m_allHeights, mergedHeightLabels,
                       heightMin(), heightMax());
}

//---------------------------------------------------------------------------------------------------------------------
void GradationRangeDialog::populateLabelTable(QTableWidget *table, const QStringList &values,
                                              const QMap<int, QString> &labels,
                                              int rangeMin, int rangeMax)
{
    table->setRowCount(0);

    for (const QString &s : values)
    {
        const int val = s.toInt();
        if (val < rangeMin || val > rangeMax)
        {
            continue;
        }

        const int row = table->rowCount();
        table->insertRow(row);

        // Column 0: numeric value (read-only)
        QTableWidgetItem *valueItem = new QTableWidgetItem(s);
        valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable);
        valueItem->setData(Qt::UserRole, val);
        table->setItem(row, 0, valueItem);

        // Column 1: label (editable line edit)
        QLineEdit *edit = new QLineEdit(table);
        edit->setText(labels.value(val));
        edit->setPlaceholderText(s);
        table->setCellWidget(row, 1, edit);
    }
}
