// SPDX-FileCopyrightText: 2003 Dominique Devriese <devriese@kde.org>

// SPDX-License-Identifier: GPL-2.0-or-later

#include "cubic_type.h"

#include "bogus_imp.h"
#include "cubic_imp.h"
#include "point_imp.h"
#include "special_imptypes.h"

static const KLazyLocalizedString cubictpstatement = kli18n("Construct a cubic curve through this point");
static const KLazyLocalizedString cubicselectstatement = kli18n("Select a point for the new cubic to go through...");

static const struct ArgsParser::spec argsspecCubicB9P[] = {{PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                           {PointImp::stype(), cubictpstatement, cubicselectstatement, true}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(CubicB9PType)

CubicB9PType::CubicB9PType()
    : ArgsParserObjectType("CubicB9P", argsspecCubicB9P, 9)
{
}

CubicB9PType::~CubicB9PType()
{
}

const CubicB9PType *CubicB9PType::instance()
{
    static const CubicB9PType t;
    return &t;
}

ObjectImp *CubicB9PType::calc(const Args &os, const KigDocument &) const
{
    if (!margsparser.checkArgs(os, 2))
        return new InvalidImp;

    std::vector<Coordinate> points;
    for (uint i = 0; i < os.size(); ++i)
        points.push_back(static_cast<const PointImp *>(os[i])->coordinate());

    CubicCartesianData d = calcCubicThroughPoints(points);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}

static const ArgsParser::spec argsspecCubicNodeB6P[] = {{PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(CubicNodeB6PType)

CubicNodeB6PType::CubicNodeB6PType()
    : ArgsParserObjectType("CubicNodeB6P", argsspecCubicNodeB6P, 6)
{
}

CubicNodeB6PType::~CubicNodeB6PType()
{
}

const CubicNodeB6PType *CubicNodeB6PType::instance()
{
    static const CubicNodeB6PType t;
    return &t;
}

ObjectImp *CubicNodeB6PType::calc(const Args &parents, const KigDocument &) const
{
    if (!margsparser.checkArgs(parents, 2))
        return new InvalidImp;

    std::vector<Coordinate> points;
    for (Args::const_iterator i = parents.begin(); i != parents.end(); ++i)
        points.push_back(static_cast<const PointImp *>(*i)->coordinate());

    CubicCartesianData d = calcCubicNodeThroughPoints(points);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}

static const ArgsParser::spec argsspecCubicCuspB4P[] = {{PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                        {PointImp::stype(), cubictpstatement, cubicselectstatement, true}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(CubicCuspB4PType)

CubicCuspB4PType::CubicCuspB4PType()
    : ArgsParserObjectType("CubicCuspB4P", argsspecCubicCuspB4P, 4)
{
}

CubicCuspB4PType::~CubicCuspB4PType()
{
}

const CubicCuspB4PType *CubicCuspB4PType::instance()
{
    static const CubicCuspB4PType t;
    return &t;
}

ObjectImp *CubicCuspB4PType::calc(const Args &parents, const KigDocument &) const
{
    if (!margsparser.checkArgs(parents, 2))
        return new InvalidImp;

    std::vector<Coordinate> points;
    for (Args::const_iterator i = parents.begin(); i != parents.end(); ++i)
        points.push_back(static_cast<const PointImp *>(*i)->coordinate());

    CubicCartesianData d = calcCubicCuspThroughPoints(points);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}

static const ArgsParser::spec argsspecVerticalCubicB4P[] = {{PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                            {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                            {PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                            {PointImp::stype(), cubictpstatement, cubicselectstatement, true}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(VerticalCubicB4PType)

VerticalCubicB4PType::VerticalCubicB4PType()
    : ArgsParserObjectType("VerticalCubicB4P", argsspecVerticalCubicB4P, 4)
{
}

VerticalCubicB4PType::~VerticalCubicB4PType()
{
}

const VerticalCubicB4PType *VerticalCubicB4PType::instance()
{
    static const VerticalCubicB4PType t;
    return &t;
}

ObjectImp *VerticalCubicB4PType::calc(const Args &parents, const KigDocument &) const
{
    if (!margsparser.checkArgs(parents, 2))
        return new InvalidImp;

    std::vector<Coordinate> points;
    for (Args::const_iterator i = parents.begin(); i != parents.end(); ++i)
        points.push_back(static_cast<const PointImp *>(*i)->coordinate());

    CubicCartesianData d = calcCubicThroughPoints(points);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}

const ObjectImpType *CubicB9PType::resultId() const
{
    return CubicImp::stype();
}

const ObjectImpType *CubicNodeB6PType::resultId() const
{
    return CubicImp::stype();
}

const ObjectImpType *CubicCuspB4PType::resultId() const
{
    return CubicImp::stype();
}

const ObjectImpType *VerticalCubicB4PType::resultId() const
{
    return CubicImp::stype();
}

static const ArgsParser::spec argsspecCubicCubicBundle[] = {{CubicImp::stype(), "cubic at t=0", "Select the starting cubic (t=0)", false},
                                                            {CubicImp::stype(), "cubic at t=1", "Select the final cubic (t=1)", false},
                                                            {&lengthimptypeinstance, "parameter t", kli18n("Select a number/length as the interpolation parameter"), false}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(CubicCubicBundleType)

CubicCubicBundleType::CubicCubicBundleType()
    : ArgsParserObjectType("CubicCubicBundle", argsspecCubicCubicBundle, 3)
{
}

CubicCubicBundleType::~CubicCubicBundleType()
{
}

const CubicCubicBundleType *CubicCubicBundleType::instance()
{
    static const CubicCubicBundleType t;
    return &t;
}

ObjectImp *CubicCubicBundleType::calc(const Args &parents, const KigDocument &) const
{
    if (!margsparser.checkArgs(parents, 3))
        return new InvalidImp;

    const CubicImp *cubic1 = static_cast<const CubicImp *>(parents[0]);
    const CubicCartesianData mdata1 = cubic1->data();

    const CubicImp *cubic2 = static_cast<const CubicImp *>(parents[1]);
    const CubicCartesianData mdata2 = cubic2->data();

    if (! mdata1.valid()) return new InvalidImp;
    if (! mdata2.valid()) return new InvalidImp;

    bool valid;
    double param = getDoubleFromImp(parents[2], valid);

    if (!valid) return new InvalidImp;

    CubicCartesianData mdata;
    mdata = calcCubicBundle (mdata1, mdata2, param, 1.0-param);
    return new CubicImp(mdata);

    //for (int i = 0; i < 10; i++)
    //{
    //  mdata.coeffs[i] = param*mdata1.coeffs[i] + (1.0 - param)*mdata2.coeffs[i];
    //}
    //return new CubicImp(mdata);
}

const ObjectImpType *CubicCubicBundleType::resultId() const
{
    return CubicImp::stype();
}

/*
 * construct elliptic curve
 *
 *  y^2 = x^3 + a*x + b
 *
 * by two given points
 */

static const ArgsParser::spec argsspecEllipticCurveB2P[] =  {{PointImp::stype(), cubictpstatement, cubicselectstatement, true},
                                                               {PointImp::stype(), cubictpstatement, cubicselectstatement, true}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(EllipticCurveB2PType)

EllipticCurveB2PType::EllipticCurveB2PType()
    : ArgsParserObjectType("EllipticCurveB2P", argsspecEllipticCurveB2P, 2)
{
}

EllipticCurveB2PType::~EllipticCurveB2PType()
{
}

const EllipticCurveB2PType *EllipticCurveB2PType::instance()
{
    static const EllipticCurveB2PType t;
    return &t;
}

const ObjectImpType *EllipticCurveB2PType::resultId() const
{
    return CubicImp::stype();
}

/*
 * find a and b such that the two points P and Q satisfy the equation
 * x^3 - y^2 + a*x + b = 0
 *
 * a is coefficient "1"
 * b is coefficient "0"
 */

ObjectImp *EllipticCurveB2PType::calc(const Args &parents, const KigDocument &) const
{
    double coefficients[10];

    if (!margsparser.checkArgs(parents, 2))
        return new InvalidImp;

    Coordinate pointP = static_cast<const PointImp *>(parents[0])->coordinate();
    Coordinate pointQ = static_cast<const PointImp *>(parents[1])->coordinate();

    double deltax = pointP.x - pointQ.x;
    if (abs (deltax) < 1e-12) return new InvalidImp;

    double f2 = pointP.x * pointP.x + pointP.x * pointQ.x + pointQ.x * pointQ.x;
    double deltaysq = (pointP.y - pointQ.y)*(pointP.y + pointQ.y);

    double a = deltaysq/deltax - f2;
    double b = pointP.y*pointP.y - pointP.x*pointP.x*pointP.x - a*pointP.x;

/*
    double a000 = mdata.coeffs[0]; CONST
    double a001 = mdata.coeffs[1];
    double a002 = mdata.coeffs[2];
    double a011 = mdata.coeffs[3];
    double a012 = mdata.coeffs[4];
    double a022 = mdata.coeffs[5];
    double a111 = mdata.coeffs[6];
    double a112 = mdata.coeffs[7];
    double a122 = mdata.coeffs[8];
    double a222 = mdata.coeffs[9];

    double f =
        a000 + a001 * x + a002 * y + a011 * x * x + a012 * x * y + a022 * y * y + a111 * x * x * x + a112 * x * x * y + a122 * x * y * y + a222 * y * y * y;

    cubic: x^3 - y^2 + a*x + b   =>  a000 = b, a001 = a
 */

    coefficients[0] = b;      // this is the constant term
    coefficients[1] = a;      // this is a*x
    coefficients[5] = -1.0;   // this is -y^2
    coefficients[6] = 1;      // this is x^3
    coefficients[2] = coefficients[3] = coefficients[4] = coefficients[7] = coefficients[8] = coefficients[9] = 0.0;

    CubicCartesianData d = CubicCartesianData (coefficients);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}

/*
 * construct elliptic curve by a and b coefficients (numeric labels)
 * 
 *  y^2 = x^3 + a*x + b
 *
 */

static const ArgsParser::spec argsspecEllipticCurveByCoeffs[] = {
    {&lengthimptypeinstance, "'a' coefficient of equation by number", kli18n("Select a number/length as a coefficient of the curve..."), false},
    {&lengthimptypeinstance, "'b' coefficient of equation by number", kli18n("Select a number/length as b coefficient of the curve..."), false}};

KIG_INSTANTIATE_OBJECT_TYPE_INSTANCE(EllipticCurveByCoeffsType)

EllipticCurveByCoeffsType::EllipticCurveByCoeffsType()
    : ArgsParserObjectType("EllipticCurveByCoeffs", argsspecEllipticCurveByCoeffs, 2)
{
}

EllipticCurveByCoeffsType::~EllipticCurveByCoeffsType()
{
}

const EllipticCurveByCoeffsType *EllipticCurveByCoeffsType::instance()
{
    static const EllipticCurveByCoeffsType t;
    return &t;
}

const ObjectImpType *EllipticCurveByCoeffsType::resultId() const
{
    return CubicImp::stype();
}

ObjectImp *EllipticCurveByCoeffsType::calc(const Args &parents, const KigDocument &) const
{
    double coefficients[10];

    if (!margsparser.checkArgs(parents))
        return new InvalidImp;

    bool valid;
    double a = getDoubleFromImp(parents[0], valid);
    if (!valid)
        return new InvalidImp;
    double b = getDoubleFromImp(parents[1], valid);
    if (!valid)
        return new InvalidImp;

    coefficients[0] = b;      // this is the constant term
    coefficients[1] = a;      // this is a*x
    coefficients[5] = -1.0;   // this is -y^2
    coefficients[6] = 1;      // this is x^3
    coefficients[2] = coefficients[3] = coefficients[4] = coefficients[7] = coefficients[8] = coefficients[9] = 0.0;

    CubicCartesianData d = CubicCartesianData (coefficients);
    if (d.valid())
        return new CubicImp(d);
    else
        return new InvalidImp;
}
