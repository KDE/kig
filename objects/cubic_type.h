// SPDX-FileCopyrightText: 2003 Dominique Devriese <devriese@kde.org>

// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "object_type.h"

class CubicB9PType : public ArgsParserObjectType
{
    CubicB9PType();
    ~CubicB9PType();

public:
    static const CubicB9PType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class CubicNodeB6PType : public ArgsParserObjectType
{
    CubicNodeB6PType();
    ~CubicNodeB6PType();

public:
    static const CubicNodeB6PType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class CubicCuspB4PType : public ArgsParserObjectType
{
    CubicCuspB4PType();
    ~CubicCuspB4PType();

public:
    static const CubicCuspB4PType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class VerticalCubicB4PType : public ArgsParserObjectType
{
    VerticalCubicB4PType();
    ~VerticalCubicB4PType();

public:
    static const VerticalCubicB4PType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class CubicCubicBundleType : public ArgsParserObjectType
{
    CubicCubicBundleType();
    ~CubicCubicBundleType();

public:
    static const CubicCubicBundleType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class EllipticCurveB2PType : public ArgsParserObjectType
{
    EllipticCurveB2PType();
    ~EllipticCurveB2PType();

public:
    static const EllipticCurveB2PType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};

class EllipticCurveByCoeffsType : public ArgsParserObjectType
{
    EllipticCurveByCoeffsType();
    ~EllipticCurveByCoeffsType();

public:
    static const EllipticCurveByCoeffsType *instance();
    ObjectImp *calc(const Args &parents, const KigDocument &) const override;
    const ObjectImpType *resultId() const override;
};
