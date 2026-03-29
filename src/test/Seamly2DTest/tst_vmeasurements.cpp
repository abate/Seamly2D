/******************************************************************************
 *   @file   tst_vmeasurements.cpp
 **  @author Douglas S Caskey
 **  @date   14 Jul, 2023
 **
 **  @brief
 **  @copyright
 **  This source code is part of the Seamly2D project, a pattern making
 **  program to create and model patterns of clothing.
 **  Copyright (C) 2017-2023 Seamly2D project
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

/************************************************************************
 **
 **  @file   tst_vmeasurements.cpp
 **  @author Roman Telezhynskyi <dismine(at)gmail.com>
 **  @date   16 10, 2015
 **
 **  @brief
 **  @copyright
 **  This source code is part of the Valentina project, a pattern making
 **  program, whose allow create and modeling patterns of clothing.
 **  Copyright (C) 2015 Valentina project
 **  <https://bitbucket.org/dismine/valentina> All Rights Reserved.
 **
 **  Valentina is free software: you can redistribute it and/or modify
 **  it under the terms of the GNU General Public License as published by
 **  the Free Software Foundation, either version 3 of the License, or
 **  (at your option) any later version.
 **
 **  Valentina is distributed in the hope that it will be useful,
 **  but WITHOUT ANY WARRANTY; without even the implied warranty of
 **  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 **  GNU General Public License for more details.
 **
 **  You should have received a copy of the GNU General Public License
 **  along with Valentina.  If not, see <http://www.gnu.org/licenses/>.
 **
 *************************************************************************/

#include "tst_vmeasurements.h"

#include "../ifc/xml/multi_size_converter.h"
#include "../ifc/xml/individual_size_converter.h"
#include "../vformat/measurements.h"
#include "../vpatterndb/pmsystems.h"
#include "../vpatterndb/variables/measurement_variable.h"

#include <QtTest>

//---------------------------------------------------------------------------------------------------------------------
TST_Measurements::TST_Measurements(QObject *parent) :
    QObject(parent)
{
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief CreateEmptyMultisizeFile check if empty multisize measurement file is valid.
 */
void TST_Measurements::CreateEmptyMultisizeFile()
{
    Unit mUnit = Unit::Cm;
    const int height = 176;
    const int size = 50;

    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(height);
    VContainer::setSize(size);

    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, size, height, data.data()));
    m->setSize(VContainer::rsize());
    m->setHeight(VContainer::rheight());

    QTemporaryFile file;
    QString fileName;
    // In Windows we have problems when we try to open QSaveFile when QTemporaryFile with the same name is already open.
    if (file.open())
    {
        // So, before we try to open file in m->SaveDocument function we need to close it and remove.
        // Just closing - is not enough, if we just close QTemporaryFile we get "access denied" in Windows.
        fileName = file.fileName();
        file.close();
        file.remove();
        QString error;
        const bool result = m->SaveDocument(fileName, error);

        QVERIFY2(result, error.toUtf8().constData());
    }
    else
    {
        QFAIL("Can't open temporary file.");
    }

    try
    {
        VDomDocument::ValidateXML(MultiSizeConverter::CurrentSchema, fileName);
    }
    catch (VException &error)
    {
        QFAIL(error.ErrorMessage().toUtf8().constData());
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief CreateEmptyIndividualFile check if empty individual measurement file is valid.
 */
void TST_Measurements::CreateEmptyIndividualFile()
{
    Unit mUnit = Unit::Cm;

    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));

    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, data.data()));

    QTemporaryFile file;
    QString fileName;
    if (file.open())
    {
        fileName = file.fileName();
        file.close();
        file.remove();
        QString error;
        const bool result = m->SaveDocument(fileName, error);

        QVERIFY2(result, error.toUtf8().constData());
    }
    else
    {
        QFAIL("Can't open temporary file.");
    }

    try
    {
        VDomDocument::ValidateXML(IndividualSizeConverter::CurrentSchema, fileName);
    }
    catch (VException &error)
    {
        QFAIL(error.ErrorMessage().toUtf8().constData());
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief ValidPMCodesMultisizeFile helps to check that all current pattern making systems match pattern inside XSD
 * scheme.
 */
void TST_Measurements::ValidPMCodesMultisizeFile()
{
    Unit mUnit = Unit::Cm;
    const int height = 176;
    const int size = 50;

    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(height);
    VContainer::setSize(size);

    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, size, height, data.data()));
    m->setSize(VContainer::rsize());
    m->setHeight(VContainer::rheight());

    const QStringList listSystems = ListPMSystems();
    for (int i = 0; i < listSystems.size(); ++i)
    {
        QString code = listSystems.at(i);
        code.remove(0, 1); // remove 'p'
        m->SetPMSystem(code);

        QTemporaryFile file;
        QString fileName;
        if (file.open())
        {
            fileName = file.fileName();
            file.close();
            file.remove();
            QString error;
            const bool result = m->SaveDocument(fileName, error);

            const QString message = QString("Error: %1 for code=%2").arg(error).arg(listSystems.at(i));
            QVERIFY2(result, qUtf8Printable(message));
        }
        else
        {
            QFAIL("Can't open temporary file.");
        }

        try
        {
            VDomDocument::ValidateXML(MultiSizeConverter::CurrentSchema, fileName);
        }
        catch (VException &error)
        {
            const QString message = QString("Error: %1 for code=%2").arg(error.ErrorMessage()).arg(listSystems.at(i));
            QFAIL(qUtf8Printable(message));
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief ValidPMCodesIndividualFile helps to check that all current pattern making systems match pattern inside XSD
 * scheme.
 */
void TST_Measurements::ValidPMCodesIndividualFile()
{
    Unit mUnit = Unit::Cm;

    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));

    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, data.data()));

    const QStringList listSystems = ListPMSystems();
    for (int i = 0; i < listSystems.size(); ++i)
    {
        QString code = listSystems.at(i);
        code.remove(0, 1); // remove 'p'
        m->SetPMSystem(code);

        QTemporaryFile file;
        QString fileName;
        if (file.open())
        {
            fileName = file.fileName();
            file.close();
            file.remove();
            QString error;
            const bool result = m->SaveDocument(fileName, error);

            const QString message = QString("Error: %1 for code=%2").arg(error).arg(listSystems.at(i));
            QVERIFY2(result, qUtf8Printable(message));
        }
        else
        {
            QFAIL("Can't open temporary file.");
        }

        try
        {
            VDomDocument::ValidateXML(IndividualSizeConverter::CurrentSchema, fileName);
        }
        catch (VException &error)
        {
            const QString message = QString("Error: %1 for code=%2").arg(error.ErrorMessage()).arg(listSystems.at(i));
            QFAIL(qUtf8Printable(message));
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SizeRangeDefaults()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    QCOMPARE(m->SizeMin(), 22);
    QCOMPARE(m->SizeMax(), 72);
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SetSizeRange()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->SetSizeRange(36, 52);
    QCOMPARE(m->SizeMin(), 36);
    QCOMPARE(m->SizeMax(), 52);
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SetSizeRangeRejectsInvalidRange()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    // Base size is 50 — range 22-40 excludes it, should be rejected
    m->SetSizeRange(22, 40);
    QCOMPARE(m->SizeMin(), 22);  // unchanged
    QCOMPARE(m->SizeMax(), 72);  // unchanged
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::HeightRangeDefaults()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    QCOMPARE(m->HeightMin(), 50);
    QCOMPARE(m->HeightMax(), 200);
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SetHeightRange()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->SetHeightRange(146, 188);
    QCOMPARE(m->HeightMin(), 146);
    QCOMPARE(m->HeightMax(), 188);
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SetHeightRangeRejectsInvalidRange()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    // Base height is 176 — range 50-170 excludes it
    m->SetHeightRange(50, 170);
    QCOMPARE(m->HeightMin(), 50);   // unchanged
    QCOMPARE(m->HeightMax(), 200);  // unchanged
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::ActiveSizesFiltered()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->SetSizeRange(36, 52);
    const QStringList active = m->ActiveSizes(Unit::Cm);
    QVERIFY(active.size() < MeasurementVariable::WholeListSizes(Unit::Cm).size());
    QVERIFY(active.contains("36"));
    QVERIFY(active.contains("50"));
    QVERIFY(active.contains("52"));
    QVERIFY(!active.contains("22"));
    QVERIFY(!active.contains("72"));
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::ActiveHeightsFiltered()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->SetHeightRange(146, 188);
    const QStringList active = m->ActiveHeights(Unit::Cm);
    QVERIFY(active.size() < MeasurementVariable::WholeListHeights(Unit::Cm).size());
    QVERIFY(active.contains("146"));
    QVERIFY(active.contains("176"));
    QVERIFY(active.contains("188"));
    QVERIFY(!active.contains("50"));
    QVERIFY(!active.contains("200"));
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::SizeRangeRoundTripThroughFile()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->setSize(VContainer::rsize());
    m->setHeight(VContainer::rheight());
    m->SetSizeRange(36, 52);
    m->SetHeightRange(146, 188);

    QTemporaryFile file;
    QString fileName;
    if (file.open())
    {
        fileName = file.fileName();
        file.close();
        file.remove();
        QString error;
        QVERIFY2(m->SaveDocument(fileName, error), error.toUtf8().constData());
    }
    else
    {
        QFAIL("Can't open temporary file.");
    }

    QSharedPointer<VContainer> data2 = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    QSharedPointer<MeasurementDoc> m2 =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(data2.data()));
    m2->setXMLContent(fileName);
    QCOMPARE(m2->SizeMin(), 36);
    QCOMPARE(m2->SizeMax(), 52);
    QCOMPARE(m2->HeightMin(), 146);
    QCOMPARE(m2->HeightMax(), 188);
}

//---------------------------------------------------------------------------------------------------------------------
void TST_Measurements::MultisizeFileWithRangeValidatesSchema()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->setSize(VContainer::rsize());
    m->setHeight(VContainer::rheight());
    m->SetSizeRange(36, 52);
    m->SetHeightRange(146, 188);

    QTemporaryFile file;
    QString fileName;
    if (file.open())
    {
        fileName = file.fileName();
        file.close();
        file.remove();
        QString error;
        QVERIFY2(m->SaveDocument(fileName, error), error.toUtf8().constData());
    }
    else
    {
        QFAIL("Can't open temporary file.");
    }

    try
    {
        VDomDocument::ValidateXML(MultiSizeConverter::CurrentSchema, fileName);
    }
    catch (VException &error)
    {
        QFAIL(error.ErrorMessage().toUtf8().constData());
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief testSizeLabelsRoundTrip verifies that size labels set on a multisize file survive
 * a save/reload cycle intact.
 */
void TST_Measurements::testSizeLabelsRoundTrip()
{
    Unit mUnit = Unit::Cm;
    QSharedPointer<VContainer> data = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    VContainer::setHeight(176);
    VContainer::setSize(50);
    QSharedPointer<MeasurementDoc> m =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(mUnit, 50, 176, data.data()));
    m->setSize(VContainer::rsize());
    m->setHeight(VContainer::rheight());

    QMap<int, QString> labels;
    labels.insert(36, QStringLiteral("XS"));
    labels.insert(44, QStringLiteral("S"));
    labels.insert(50, QStringLiteral("M"));
    labels.insert(56, QStringLiteral("L"));
    m->SetSizeLabels(labels);

    QTemporaryFile file;
    QString fileName;
    if (file.open())
    {
        fileName = file.fileName();
        file.close();
        file.remove();
        QString error;
        QVERIFY2(m->SaveDocument(fileName, error), error.toUtf8().constData());
    }
    else
    {
        QFAIL("Can't open temporary file.");
    }

    QSharedPointer<VContainer> data2 = QSharedPointer<VContainer>(new VContainer(nullptr, &mUnit));
    QSharedPointer<MeasurementDoc> m2 =
            QSharedPointer<MeasurementDoc>(new MeasurementDoc(data2.data()));
    m2->setXMLContent(fileName);

    const QMap<int, QString> reloaded = m2->SizeLabels();
    QCOMPARE(reloaded.size(), labels.size());
    QCOMPARE(reloaded.value(36), QStringLiteral("XS"));
    QCOMPARE(reloaded.value(44), QStringLiteral("S"));
    QCOMPARE(reloaded.value(50), QStringLiteral("M"));
    QCOMPARE(reloaded.value(56), QStringLiteral("L"));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief testSizeDisplayLabelFallback verifies that sizeDisplayLabel returns the numeric
 * string when no label is present for the given value.
 */
void TST_Measurements::testSizeDisplayLabelFallback()
{
    QMap<int, QString> labels;
    labels.insert(44, QStringLiteral("S"));
    labels.insert(50, QStringLiteral("M"));

    // Known label
    QCOMPARE(MeasurementDoc::sizeDisplayLabel(50, labels), QStringLiteral("M"));

    // Unknown value — should fall back to number string
    QCOMPARE(MeasurementDoc::sizeDisplayLabel(56, labels), QStringLiteral("56"));

    // Empty map — always falls back
    QCOMPARE(MeasurementDoc::sizeDisplayLabel(36, QMap<int, QString>()), QStringLiteral("36"));
}
