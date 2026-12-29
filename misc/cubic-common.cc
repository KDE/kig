// SPDX-FileCopyrightText: 2003 Dominique Devriese <devriese@kde.org>

// SPDX-License-Identifier: GPL-2.0-or-later

#include "cubic-common.h"
#include "kignumerics.h"
#include "kigtransform.h"

#include <config-kig.h>

#ifdef HAVE_IEEEFP_H
#include <ieeefp.h>
#endif

/*
 * coefficients of the cartesian equation for cubics
 */

CubicCartesianData::CubicCartesianData()
{
    std::fill(coeffs, coeffs + 10, 0);
}

CubicCartesianData::CubicCartesianData(const double incoeffs[10])
{
    std::copy(incoeffs, incoeffs + 10, coeffs);
    normalize();
}

CubicCartesianData::CubicCartesianData(const double incoeffs[10], const bool donormalize)
{
    std::copy(incoeffs, incoeffs + 10, coeffs);
    if (donormalize) normalize();
}

void CubicCartesianData::normalize()
{
    double norm = 0.0;
    for (int i = 0; i < 10; ++i) {
        if (std::fabs(coeffs[i]) > norm)
            norm = std::fabs(coeffs[i]);
    }
    if (norm < 1e-8)
        return;
    for (int i = 0; i < 10; ++i) {
        coeffs[i] /= norm;
    }
}

CubicInvariantsSJ CubicInvariantsSJ::invalidData ()
{
    return CubicInvariantsSJ (nan("0x0"), nan("0x0"));  // this could be a way to signal an invalid object
}

bool CubicInvariantsSJ::valid() const
{
    return (!(std::isnan(getS()) || std::isnan(getJ())));
}

/*
 * computation of the invariants S and J is taken from
 *
 * Falai Chen, Wenping Wang: Computing real inflection points of cubic algebraic curves
 *  in Computer aided geometric design
 */

CubicInvariantsSJ CubicCartesianData::invariantsSJ() const
{
    CubicCartesianData Hf = calcHessian (false);
    CubicCartesianData bundle0, bundle1, bundle2, bundle3;
    CubicCartesianData hess0, hess1, hess2, hess3;
    double v0[2], v1[2], v01[2];
    double hv0[2], hv1[2], hv2[2], hv3[2], hv01[2], hv12[2], hv23[2], hv012[2], hv123[2], hv0123[2];
    Coordinate x[2];
    double t0, t1, t2, t3;
    double coeff0, coeff1, coeff2, coeff3, coeff4;
    int i, sign;

    if (isReducible ()) return CubicInvariantsSJ::invalidData();  // this could be a way to signal an invalid object
    t0 = 0.0; t1 = 1.0; t2 = 2.0; t3 = 3.0;

    bundle0 = calcCubicBundle (*this, Hf, t0, 6.0);
    bundle1 = calcCubicBundle (*this, Hf, t1, 6.0);
    bundle2 = calcCubicBundle (*this, Hf, t2, 6.0);
    bundle3 = calcCubicBundle (*this, Hf, t3, 6.0);

    hess0 = bundle0.calcHessian(false);
    hess1 = bundle1.calcHessian(false);
    hess2 = bundle2.calcHessian(false);
    hess3 = bundle3.calcHessian(false);

    /* two projective points A and B are two random points */

    x[0] = Coordinate (1.66686371674838634351319382802422638684669374417523, 2.72664658449165854633215225265153894151473146446498);
    x[1] = Coordinate (2.92110392153405988241573221968598370490478683994855, 1.58050512612710362594994819396673327003249228189742);

    for (i = 0; i < 2; i++) {
        //v0[i] = calcCubicValue (bundle0, x[i]);
        //v1[i] = calcCubicValue (bundle1, x[i]);
        v0[i] = bundle0.calcValue (x[i]);
        v1[i] = bundle1.calcValue (x[i]);

        //hv0[i] = calcCubicValue (hess0, x[i]);
        //hv1[i] = calcCubicValue (hess1, x[i]);
        //hv2[i] = calcCubicValue (hess2, x[i]);
        //hv3[i] = calcCubicValue (hess3, x[i]);
        hv0[i] = hess0.calcValue (x[i]);
        hv1[i] = hess1.calcValue (x[i]);
        hv2[i] = hess2.calcValue (x[i]);
        hv3[i] = hess3.calcValue (x[i]);

        /*
         * computing divided differences
         * so that the polinomials in t (= alpha) can
         * be written in Newton form as
         *
         *   pa(t) = va0 + va01*(t-t0)
         *   hpa(t) = hva0 + hva01*(t-t0) + hva012*(t-t0)*(t-t1) + hva0123*(t-t0)*(t-t1)*(t-t2)
         *
         *   pb(t) = vb0 + vb01*(t-t0)
         *   hpb(t) = hvb0 + hvb01*(t-t0) + hvb012*(t-t0)*(t-t1) + hvb0123*(t-t0)*(t-t1)*(t-t2)
         *
         * point A: index i=0
         * point B: index i=1
         */

        v01[i] = (v0[i] - v1[i])/(t0-t1);

        hv01[i] = (hv0[i] - hv1[i])/(t0-t1);
        hv12[i] = (hv1[i] - hv2[i])/(t1-t2);
        hv23[i] = (hv2[i] - hv3[i])/(t2-t3);
        hv012[i] = (hv01[i] - hv12[i])/(t0-t2);
        hv123[i] = (hv12[i] - hv23[i])/(t1-t3);
        hv0123[i] = (hv012[i] - hv123[i])/(t0-t3);
    }

    /* now we need to impose the identities
     *
     *   hpa(t) = gamma*pa(t)
     *   hpb(t) = gamma*pb(t)
     *
     * leading to (after eliminating gamma):
     *
     * [hvb0 + hvb01(t-t0) + hvb012(t-t0)(t-t1) + hvb0123(t-t0)(t-t1)(t-t2)]*[va0 + va01(t-t0)] =
     * [hva0 + hva01(t-t0) + hva012(t-t0)(t-t1) + hva0123(t-t0)(t-t1)(t-t2)]*[vb0 + vb01(t-t0)]
     *
     * equating terms of same degree we should arrive at:
     *
     *   coeff4*t^4 + coeff3*t^3 + coeff2*t^2 + coeff1*t + coeff0 = 0
     *
     * to be compared to (eq12) in the paper cited above:
     *
     *   t^4 - 24 S t^2 - 8Jt - 48S^2 = 0
     *
     */

    coeff4 = coeff3 = coeff2 = coeff1 = coeff0 = 0.0;

    for (i = 0, sign = 1; i < 2; i++, sign = -sign) {
        coeff4 += sign*hv0123[1-i]*v01[i];

        coeff3 += sign*hv0123[i]*v01[1-i]* (t2 + t1 + 2*t0);
        coeff3 += sign*hv012[1-i]*v01[i];
        coeff3 += sign*hv0123[1-i]*v0[i];

        coeff2 += sign*hv0123[1-i]*v01[i]* ( t1*t2 + 2*t0*t2 + 2*t0*t1 + t0*t0 );
        coeff2 += sign*hv0123[i]*v0[1-i]* (t0 + t1 + t2);
        coeff2 += sign*hv012[i]*v01[1-i]* (t1 + 2*t0);
        coeff2 += sign*hv012[1-i]*v0[i];
        coeff2 += sign*hv01[1-i]*v01[i];

        coeff1 += sign*hv0123[i]*v01[1-i]* (2*t0*t1*t2 + t0*t0*t2 + t0*t0*t1);
        coeff1 += sign*hv0123[1-i]*v0[i]* (t1*t2 + t0*t2 + t0*t1);
        coeff1 += sign*hv012[1-i]*v01[i]* (2*t0*t1 + t0*t0);
        coeff1 += sign*hv012[i]*v0[1-i]* (t0 + t1);
        coeff1 += sign*hv01[i]*v01[1-i]* 2*t0;
        coeff1 += sign*hv01[1-i]*v0[i];
        coeff1 += sign*hv0[1-i]*v01[i];

        coeff0 += sign*hv0123[1-i]*v01[i]* (t0*t0*t1*t2);
        coeff0 += sign*hv0123[i]*v0[1-i]* (t0*t1*t2);
        coeff0 += sign*hv012[i]*v01[1-i]* (t0*t0*t1);
        coeff0 += sign*hv012[1-i]*v0[i]* (t0*t1);
        coeff0 += sign*hv01[1-i]*v01[i]* (t0*t0);
        coeff0 += sign*hv01[i]*v0[1-i]* (t0);
        coeff0 += sign*hv0[i]*v01[1-i]* (t0);
        coeff0 += sign*hv0[1-i]*v0[i];
    }

    if (fabs(coeff3)/fabs(coeff4) > 1e-6) {
        qWarning() << "WARNING: coefficient of degree 3 should be zero";
        qWarning() << "coeff3:" << coeff3 << "vs coeff4:" << coeff4;
    }
    double S = -coeff2/(24*coeff4);
    double J = -coeff1/(8*coeff4);
    double Ssq = -coeff0/(48*coeff4);
    if (fabs(Ssq - S*S)/fabs(Ssq) > 1e-5) {
        qWarning() << "WARNING: coefficients 0 and 2 do not represent the same invariant S";
        qWarning() << "S =" << S << "with square" << S*S << ";  coeff0 gives a square value of" << Ssq;
        //printf ("WARNING: coefficients 0 and 2 do not represent the same invariant S\n");
        //printf ("S = %lg with square %16.13lg; coeff0 gives a square value of %16.13lg\n", S, S*S, Ssq);
    }

    return CubicInvariantsSJ (S, J);
}

bool CubicCartesianData::isReducible() const
{
    CubicCartesianData chessian = calcHessian();

    /*
     * both cubic and hessian should be normalized!
     */

    for (int i = 0; i < 10; i++)
    {
        if (fabs (coeffs[i]-chessian.coeffs[i]) > 1e-8) return false;
    }

    return true;
}

bool CubicCartesianData::isSingular() const
{
    CubicInvariantsSJ SJ = invariantsSJ ();
    if (! SJ.valid()) return false;
    return isSingular (SJ);
}

bool CubicCartesianData::isSingular(const CubicInvariantsSJ &SJ) const
{
    double S, J, delta;

    S = SJ.getS();
    J = SJ.getJ();
    delta = SJ.getDelta();

    // printf ("S = %lf, J = %lf, delta = %lf\n", S, J, delta);
    // printf ("error: %lg\n", fabs(delta)/J/J);
    if (fabs (J) < 1e-8 && fabs(S) < 1e-8) return (true);
    if (fabs (J) < 1e-8) return (false);
    if (fabs(delta)/J/J < 1e-8) return (true);
    return false;
}

const CubicCartesianData calcCubicThroughPoints(const std::vector<Coordinate> &points)
{
    // points is a vector of at most 9 points through which the cubic is
    // constrained.
    // this routine should compute the coefficients in the cartesian equation
    // they are defined up to a multiplicative factor.
    // since we don't know (in advance) which one of them is nonzero, we
    // simply keep all 10 parameters, obtaining a 9x10 linear system which
    // we solve using gaussian elimination with complete pivoting
    // If there are too few, then we choose some cool way to fill in the
    // empty parts in the matrix according to the LinearConstraints
    // given..

    // 9 rows, 10 columns..
    double row0[10];
    double row1[10];
    double row2[10];
    double row3[10];
    double row4[10];
    double row5[10];
    double row6[10];
    double row7[10];
    double row8[10];
    double *matrix[9] = {row0, row1, row2, row3, row4, row5, row6, row7, row8};
    double solution[10];
    int scambio[10];

    int numpoints = points.size();
    int numconstraints = 9;

    // fill in the matrix elements
    for (int i = 0; i < numpoints; ++i) {
        double xi = points[i].x;
        double yi = points[i].y;
        matrix[i][0] = 1.0;
        matrix[i][1] = xi;
        matrix[i][2] = yi;
        matrix[i][3] = xi * xi;
        matrix[i][4] = xi * yi;
        matrix[i][5] = yi * yi;
        matrix[i][6] = xi * xi * xi;
        matrix[i][7] = xi * xi * yi;
        matrix[i][8] = xi * yi * yi;
        matrix[i][9] = yi * yi * yi;
    }

    for (int i = 0; i < numconstraints; i++) {
        if (numpoints >= 9)
            break; // don't add constraints if we have enough
        for (int j = 0; j < 10; ++j)
            matrix[numpoints][j] = 0.0;
        bool addedconstraint = true;
        switch (i) {
        case 0:
            matrix[numpoints][7] = 1.0;
            matrix[numpoints][8] = -1.0;
            break;
        case 1:
            matrix[numpoints][7] = 1.0;
            break;
        case 2:
            matrix[numpoints][9] = 1.0;
            break;
        case 3:
            matrix[numpoints][4] = 1.0;
            break;
        case 4:
            matrix[numpoints][5] = 1.0;
            break;
        case 5:
            matrix[numpoints][3] = 1.0;
            break;
        case 6:
            matrix[numpoints][1] = 1.0;
            break;

        default:
            addedconstraint = false;
            break;
        }

        if (addedconstraint)
            ++numpoints;
    }

    if (!GaussianElimination(matrix, numpoints, 10, scambio))
        return CubicCartesianData::invalidData();
    // fine della fase di eliminazione
    BackwardSubstitution(matrix, numpoints, 10, scambio, solution);

    // now solution should contain the correct coefficients..
    return CubicCartesianData(solution);
}

const CubicCartesianData calcCubicCuspThroughPoints(const std::vector<Coordinate> &points)
{
    // points is a vector of at most 4 points through which the cubic is
    // constrained. Moreover the cubic is required to have a cusp at the
    // origin.

    // 9 rows, 10 columns..
    double row0[10];
    double row1[10];
    double row2[10];
    double row3[10];
    double row4[10];
    double row5[10];
    double row6[10];
    double row7[10];
    double row8[10];
    double *matrix[9] = {row0, row1, row2, row3, row4, row5, row6, row7, row8};
    double solution[10];
    int scambio[10];

    int numpoints = points.size();
    int numconstraints = 9;

    // fill in the matrix elements
    for (int i = 0; i < numpoints; ++i) {
        double xi = points[i].x;
        double yi = points[i].y;
        matrix[i][0] = 1.0;
        matrix[i][1] = xi;
        matrix[i][2] = yi;
        matrix[i][3] = xi * xi;
        matrix[i][4] = xi * yi;
        matrix[i][5] = yi * yi;
        matrix[i][6] = xi * xi * xi;
        matrix[i][7] = xi * xi * yi;
        matrix[i][8] = xi * yi * yi;
        matrix[i][9] = yi * yi * yi;
    }

    for (int i = 0; i < numconstraints; i++) {
        if (numpoints >= 9)
            break; // don't add constraints if we have enough
        for (int j = 0; j < 10; ++j)
            matrix[numpoints][j] = 0.0;
        bool addedconstraint = true;
        switch (i) {
        case 0:
            matrix[numpoints][0] = 1.0; // through the origin
            break;
        case 1:
            matrix[numpoints][1] = 1.0;
            break;
        case 2:
            matrix[numpoints][2] = 1.0; // no first degree term
            break;
        case 3:
            matrix[numpoints][3] = 1.0; // a011 (x^2 coeff) = 0
            break;
        case 4:
            matrix[numpoints][4] = 1.0; // a012 (xy coeff) = 0
            break;
        case 5:
            matrix[numpoints][7] = 1.0;
            matrix[numpoints][8] = -1.0;
            break;
        case 6:
            matrix[numpoints][7] = 1.0;
            break;
        case 7:
            matrix[numpoints][9] = 1.0;
            break;
        case 8:
            matrix[numpoints][6] = 1.0;
            break;

        default:
            addedconstraint = false;
            break;
        }

        if (addedconstraint)
            ++numpoints;
    }

    if (!GaussianElimination(matrix, numpoints, 10, scambio))
        return CubicCartesianData::invalidData();
    // fine della fase di eliminazione
    BackwardSubstitution(matrix, numpoints, 10, scambio, solution);

    // now solution should contain the correct coefficients..
    return CubicCartesianData(solution);
}

const CubicCartesianData calcCubicNodeThroughPoints(const std::vector<Coordinate> &points)
{
    // points is a vector of at most 6 points through which the cubic is
    // constrained. Moreover the cubic is required to have a node at the
    // origin.

    // 9 rows, 10 columns..
    double row0[10];
    double row1[10];
    double row2[10];
    double row3[10];
    double row4[10];
    double row5[10];
    double row6[10];
    double row7[10];
    double row8[10];
    double *matrix[9] = {row0, row1, row2, row3, row4, row5, row6, row7, row8};
    double solution[10];
    int scambio[10];

    int numpoints = points.size();
    int numconstraints = 9;

    // fill in the matrix elements
    for (int i = 0; i < numpoints; ++i) {
        double xi = points[i].x;
        double yi = points[i].y;
        matrix[i][0] = 1.0;
        matrix[i][1] = xi;
        matrix[i][2] = yi;
        matrix[i][3] = xi * xi;
        matrix[i][4] = xi * yi;
        matrix[i][5] = yi * yi;
        matrix[i][6] = xi * xi * xi;
        matrix[i][7] = xi * xi * yi;
        matrix[i][8] = xi * yi * yi;
        matrix[i][9] = yi * yi * yi;
    }

    for (int i = 0; i < numconstraints; i++) {
        if (numpoints >= 9)
            break; // don't add constraints if we have enough
        for (int j = 0; j < 10; ++j)
            matrix[numpoints][j] = 0.0;
        bool addedconstraint = true;
        switch (i) {
        case 0:
            matrix[numpoints][0] = 1.0;
            break;
        case 1:
            matrix[numpoints][1] = 1.0;
            break;
        case 2:
            matrix[numpoints][2] = 1.0;
            break;
        case 3:
            matrix[numpoints][7] = 1.0;
            matrix[numpoints][8] = -1.0;
            break;
        case 4:
            matrix[numpoints][7] = 1.0;
            break;
        case 5:
            matrix[numpoints][9] = 1.0;
            break;
        case 6:
            matrix[numpoints][4] = 1.0;
            break;
        case 7:
            matrix[numpoints][5] = 1.0;
            break;
        case 8:
            matrix[numpoints][3] = 1.0;
            break;

        default:
            addedconstraint = false;
            break;
        }

        if (addedconstraint)
            ++numpoints;
    }

    if (!GaussianElimination(matrix, numpoints, 10, scambio))
        return CubicCartesianData::invalidData();
    // fine della fase di eliminazione
    BackwardSubstitution(matrix, numpoints, 10, scambio, solution);

    // now solution should contain the correct coefficients..
    return CubicCartesianData(solution);
}

/*
 * computation of the y value corresponding to some x value
 */

double calcCubicYvalue(double x, double ymin, double ymax, int root, const CubicCartesianData &data, bool &valid, int &numroots)
{
    valid = true;

    // compute the third degree polinomial:
    double a000 = data.coeffs[0];
    double a001 = data.coeffs[1];
    double a002 = data.coeffs[2];
    double a011 = data.coeffs[3];
    double a012 = data.coeffs[4];
    double a022 = data.coeffs[5];
    double a111 = data.coeffs[6];
    double a112 = data.coeffs[7];
    double a122 = data.coeffs[8];
    double a222 = data.coeffs[9];

    // first the y^3 coefficient, it coming only from a222:
    double a = a222;
    // next the y^2 coefficient (from a122 and a022):
    double b = a122 * x + a022;
    // next the y coefficient (from a112, a012 and a002):
    double c = a112 * x * x + a012 * x + a002;
    // finally the constant coefficient (from a111, a011, a001 and a000):
    double d = a111 * x * x * x + a011 * x * x + a001 * x + a000;

    return calcCubicRoot(ymin, ymax, a, b, c, d, root, valid, numroots);
}

const Coordinate calcCubicLineIntersect(const CubicCartesianData &cu, const LineData &l, int root, bool &valid)
{
    assert(root == 1 || root == 2 || root == 3);

    double a, b, c, d;
    calcCubicLineRestriction(cu, l.a, l.b - l.a, a, b, c, d);
    int numroots;
    double param = calcCubicRoot(-1e10, 1e10, a, b, c, d, root, valid, numroots);
    return l.a + param * (l.b - l.a);
}

/*
 * calculate the cubic polynomial resulting from the restriction
 * of a cubic to a line (defined by two "Coordinates": a point and a
 * direction)
 */

void calcCubicLineRestriction(const CubicCartesianData &data, const Coordinate &p, const Coordinate &v, double &a, double &b, double &c, double &d)
{
    a = b = c = d = 0;

    double a000 = data.coeffs[0];
    double a001 = data.coeffs[1];
    double a002 = data.coeffs[2];
    double a011 = data.coeffs[3];
    double a012 = data.coeffs[4];
    double a022 = data.coeffs[5];
    double a111 = data.coeffs[6];
    double a112 = data.coeffs[7];
    double a122 = data.coeffs[8];
    double a222 = data.coeffs[9];

    // zero degree term
    d += a000;

    // first degree terms
    d += a001 * p.x + a002 * p.y;
    c += a001 * v.x + a002 * v.y;

    // second degree terms
    d += a011 * p.x * p.x + a012 * p.x * p.y + a022 * p.y * p.y;
    c += 2 * a011 * p.x * v.x + a012 * (p.x * v.y + v.x * p.y) + 2 * a022 * p.y * v.y;
    b += a011 * v.x * v.x + a012 * v.x * v.y + a022 * v.y * v.y;

    // third degree terms: a111 x^3 + a222 y^3
    d += a111 * p.x * p.x * p.x + a222 * p.y * p.y * p.y;
    c += 3 * (a111 * p.x * p.x * v.x + a222 * p.y * p.y * v.y);
    b += 3 * (a111 * p.x * v.x * v.x + a222 * p.y * v.y * v.y);
    a += a111 * v.x * v.x * v.x + a222 * v.y * v.y * v.y;

    // third degree terms: a112 x^2 y + a122 x y^2
    d += a112 * p.x * p.x * p.y + a122 * p.x * p.y * p.y;
    c += a112 * (p.x * p.x * v.y + 2 * p.x * v.x * p.y) + a122 * (v.x * p.y * p.y + 2 * p.x * p.y * v.y);
    b += a112 * (v.x * v.x * p.y + 2 * v.x * p.x * v.y) + a122 * (p.x * v.y * v.y + 2 * v.x * v.y * p.y);
    a += a112 * v.x * v.x * v.y + a122 * v.x * v.y * v.y;
}

const CubicCartesianData calcCubicTransformation(const CubicCartesianData &data, const Transformation &t, bool &valid)
{
    double a[3][3][3];
    double b[3][3][3];
    CubicCartesianData dataout;

    int icount = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = i; j < 3; j++) {
            for (int k = j; k < 3; k++) {
                a[i][j][k] = data.coeffs[icount++];
                if (i < k) {
                    if (i == j) // case aiik
                    {
                        a[i][i][k] /= 3.;
                        a[i][k][i] = a[k][i][i] = a[i][i][k];
                    } else if (j == k) // case aijj
                    {
                        a[i][j][j] /= 3.;
                        a[j][i][j] = a[j][j][i] = a[i][j][j];
                    } else // case aijk  (i<j<k)
                    {
                        a[i][j][k] /= 6.;
                        a[i][k][j] = a[j][i][k] = a[j][k][i] = a[k][i][j] = a[k][j][i] = a[i][j][k];
                    }
                }
            }
        }
    }

    Transformation ti = t.inverse(valid);
    if (!valid)
        return dataout;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                b[i][j][k] = 0.;
                for (int ii = 0; ii < 3; ii++) {
                    for (int jj = 0; jj < 3; jj++) {
                        for (int kk = 0; kk < 3; kk++) {
                            b[i][j][k] += a[ii][jj][kk] * ti.data(ii, i) * ti.data(jj, j) * ti.data(kk, k);
                        }
                    }
                }
            }
        }
    }

    //   assert (fabs(b[0][1][2] - b[1][2][0]) < 1e-8);  // test a couple of cases
    //   assert (fabs(b[0][1][1] - b[1][1][0]) < 1e-8);

    // apparently, the above assertions are wrong ( due to rounding
    // errors, Maurizio and I hope :) ), so since the symmetry is not
    // present, we just take the sum of the parts of the matrix elements
    // that should be symmetric, instead of taking one of them, and
    // multiplying it..

    dataout.coeffs[0] = b[0][0][0];
    dataout.coeffs[1] = b[0][0][1] + b[0][1][0] + b[1][0][0];
    dataout.coeffs[2] = b[0][0][2] + b[0][2][0] + b[2][0][0];
    dataout.coeffs[3] = b[0][1][1] + b[1][0][1] + b[1][1][0];
    dataout.coeffs[4] = b[0][1][2] + b[0][2][1] + b[1][2][0] + b[1][0][2] + b[2][1][0] + b[2][0][1];
    dataout.coeffs[5] = b[0][2][2] + b[2][0][2] + b[2][2][0];
    dataout.coeffs[6] = b[1][1][1];
    dataout.coeffs[7] = b[1][1][2] + b[1][2][1] + b[2][1][1];
    dataout.coeffs[8] = b[1][2][2] + b[2][1][2] + b[2][2][1];
    dataout.coeffs[9] = b[2][2][2];

    return dataout;
}

bool operator==(const CubicCartesianData &lhs, const CubicCartesianData &rhs)
{
    for (int i = 0; i < 10; ++i)
        if (lhs.coeffs[i] != rhs.coeffs[i])
            return false;
    return true;
}

CubicCartesianData CubicCartesianData::invalidData()
{
    CubicCartesianData ret;
    ret.coeffs[0] = double_inf;
    return ret;
}

bool CubicCartesianData::valid() const
{
    return std::isfinite(coeffs[0]);
}

/*
 * compute the Hessian cubic (determinant of the Hessian matrix
 */

CubicCartesianData CubicCartesianData::calcHessian () const
{
    return calcHessian (true);
}

CubicCartesianData CubicCartesianData::calcHessian (const bool donormalize) const
{

    /*
     * here aijk is the coefficient of the term:
     *
     *  aijk * x^i * y^j * z^k
     *
     * where z is an additional coordinate to get an homogeneous polinomial
     */

    double a003 = coeffs[0];
    double a102 = coeffs[1];
    double a012 = coeffs[2];
    double a201 = coeffs[3];
    double a111 = coeffs[4];
    double a021 = coeffs[5];
    double a300 = coeffs[6];
    double a210 = coeffs[7];
    double a120 = coeffs[8];
    double a030 = coeffs[9];

    double h300, h210, h201, h120, h111, h102, h030, h021, h012, h003;
    double hcoeff[10];

    /* the following expressions where obtained using "maxima" with the following input:

       f: a300*x^3 + a210*x^2*y + a120*x*y^2 + a030*y^3 + a201*x^2*z + a111*x*y*z + a021*y^2*z + a102*x*z^2 + a012*y*z^2 + a003*z^3;
       h11: diff(diff(f,x),x);
       h12: diff(diff(f,x),y);
       h13: diff(diff(f,x),z);
       h21: diff(diff(f,y),x);
       h22: diff(diff(f,y),y);
       h23: diff(diff(f,y),z);
       h31: diff(diff(f,z),x);
       h32: diff(diff(f,z),y);
       h33: diff(diff(f,z),z);
       H: matrix ([h11,h12,h13],[h21,h22,h23],[h31,h32,h33]);
       detH: expand(determinant(H));
       detH300:expand(diff(detH,x,3)/6);
       detH030:expand(diff(detH,y,3)/6);
       detH003:expand(diff(detH,z,3)/6);
       detH210:expand(diff(diff(detH,x,2),y,1)/2);
       detH201:expand(diff(diff(detH,x,2),z,1)/2);
       detH120:expand(diff(diff(detH,x,1),y,2)/2);
       detH102:expand(diff(diff(detH,x,1),z,2)/2);
       detH021:expand(diff(diff(detH,y,2),z,1)/2);
       detH012:expand(diff(diff(detH,y,1),z,2)/2);
       detH111:expand(diff(diff(diff(detH,x),y),z));

       display2d:false;
       linel:200;

       detH300;
       [...]
     */

    h300 = 24*a102*a120*a300
          -6*a111*a111*a300
          -8*a102*a210*a210
          -8*a120*a201*a201
          +8*a111*a201*a210;
    h030 = 24*a012*a030*a210
          -6*a030*a111*a111
          -8*a021*a021*a210
          -8*a012*a120*a120
          +8*a021*a111*a120;
    h003 = 24*a003*a021*a201
          -6*a003*a111*a111
          -8*a012*a012*a201
          -8*a021*a102*a102
          +8*a012*a102*a111;

    h210 =
          +72*a030*a102*a300
          +24*a012*a120*a300
          -24*a021*a111*a300
          -24*a030*a201*a201
          +16*a021*a201*a210
          -8*a012*a210*a210
          -8*a102*a120*a210
          +2*a111*a111*a210;
    h201 =
          +72*a003*a120*a300
          +24*a021*a102*a300
          -24*a012*a111*a300
          -24*a003*a210*a210
          +16*a012*a201*a210
          -8*a021*a201*a201
          -8*a102*a120*a201
          +2*a111*a111*a201;
    h120 =
          +72*a012*a030*a300
          +24*a030*a102*a210
          -24*a021*a021*a300
          -24*a030*a111*a201
          +16*a021*a120*a201
          -8*a012*a120*a210
          -8*a102*a120*a120
          +2*a111*a111*a120;
    h102 =
          +72*a003*a021*a300
          +24*a003*a120*a201
          -24*a012*a012*a300
          -24*a003*a111*a210
          +16*a012*a102*a210
          -8*a021*a102*a201
          -8*a102*a102*a120
          +2*a102*a111*a111;
    h021 =
          +72*a003*a030*a210
          +24*a012*a030*a201
          -24*a003*a120*a120
          -24*a030*a102*a111
          +16*a021*a102*a120
          -8*a021*a021*a201
          -8*a012*a021*a210
          +2*a021*a111*a111;
    h012 =
          +72*a003*a030*a201
          +24*a003*a021*a210
          -24*a003*a111*a120
          -24*a030*a102*a102
          +16*a012*a102*a120
          -8*a012*a012*a210
          -8*a012*a021*a201
          +2*a012*a111*a111;

    h111 =
          +216*a003*a030*a300
          -24*a012*a021*a300
          -24*a003*a120*a210
          -24*a030*a102*a201
          +24*a021*a102*a210
          +24*a012*a120*a201
          -8*a012*a111*a210
          -8*a021*a111*a201
          -8*a102*a111*a120
          +2*a111*a111*a111;

    hcoeff[0] = h003;
    hcoeff[1] = h102;
    hcoeff[2] = h012;
    hcoeff[3] = h201;
    hcoeff[4] = h111;
    hcoeff[5] = h021;
    hcoeff[6] = h300;
    hcoeff[7] = h210;
    hcoeff[8] = h120;
    hcoeff[9] = h030;

    return (CubicCartesianData (hcoeff, donormalize));
}

double CubicCartesianData::calcValue (const Coordinate &p) const
{
    double x, y, z;
    x = p.x;
    y = p.y;
    z = 1.0;

    double a003 = coeffs[0];
    double a102 = coeffs[1];
    double a012 = coeffs[2];
    double a201 = coeffs[3];
    double a111 = coeffs[4];
    double a021 = coeffs[5];
    double a300 = coeffs[6];
    double a210 = coeffs[7];
    double a120 = coeffs[8];
    double a030 = coeffs[9];

    double value = 0.0;
    value += a003*z*z*z;
    value += a012*y*z*z;
    value += a021*y*y*z;
    value += a030*y*y*y;
    value += a102*x*z*z;
    value += a111*x*y*z;
    value += a120*x*y*y;
    value += a201*x*x*z;
    value += a210*x*x*y;
    value += a300*x*x*x;

    return value;
}

Coordinate CubicCartesianData::calcNabla (const Coordinate &p) const
{
    double x, y;
    x = p.x; 
    y = p.y; 
    
    double a102 = coeffs[1];
    double a012 = coeffs[2];
    double a201 = coeffs[3];
    double a111 = coeffs[4];
    double a021 = coeffs[5];
    double a300 = coeffs[6];
    double a210 = coeffs[7];
    double a120 = coeffs[8];
    double a030 = coeffs[9];

    return Coordinate (
        a102 + a111*y + a120*y*y + 2*a201*x + 2*a120*x*y + 3*a300*x*x,
        a012 + a111*x + a210*x*x + 2*a021*y + 2*a210*x*y + 3*a030*y*y
    );

} 

/*
 * taken from
 * Falai Chen, Wenping Wang: Computing real inflection points of cubic algebraic curves
 *  in Computer aided geometric design, page 107
 *
 * here gp3s stands for $\gamma + 3S$ of this paper hence: gamma = gp3s - 3*S
 * it goes to 0 when J = 0, causing numeric instability
 */

CubicCartesianData CubicCartesianData::calcDegenerateCubic (int tsign, bool donormalize) const
{
    double tplusorminus;
    double S, J, gps, gamma, gp3s, secondtermsq;
    Coordinate dir;

    CubicCartesianData crit, chessian;

    CubicInvariantsSJ SJ = invariantsSJ();
    S = SJ.getS();
    J = SJ.getJ();

    double cubrootradicand = SJ.getDelta();

    int radsign = 1;
    if (cubrootradicand < 0) radsign = -1;

    gps = 0.5*radsign*pow (fabs(cubrootradicand), 1./3.);
    gamma = gps - S;
    gp3s = gps + 2*S;

    double roottwogammaplus = sqrt(2*gp3s);

    int Jsign = 1;
    if (J < 0) Jsign = -1;

    if (2*gp3s > 2*S) {
        secondtermsq = J*J/(2*gp3s);
    } else {
        /* alternative formulation for "secondtermsq" to avoid instability */
        secondtermsq = 4*(gamma*gamma + 3*S*S);
    }

    tplusorminus = Jsign*roottwogammaplus
               + tsign*sqrt (2*(
                 - gp3s + 6*S
                 + sqrt (secondtermsq)
                 ));

    chessian = calcHessian (false);
    crit = calcCubicBundle (*this, chessian, tplusorminus, 6.0);
    if (donormalize) crit.normalize();

    return (crit);
}

/*
 * data should correspond to a cubic that degenerates into a real line factor
 * tipically obtained by calcDegenerateCubic
 */ 

LineData CubicCartesianData::calcLineComponent () const
{
    Coordinate p0, q0, p, q, dir, pdum;
    LineData line1, line2;
    bool isvalid;
    int i, count1, count2;

    if (! valid()) return LineData (Coordinate::invalidCoord(), Coordinate::invalidCoord());

    /*
     * p0 is just a random point, where confidently the gradient is nonzero
     */
    p0 = Coordinate (1.66686371674838634351319382802422638684669374417523, 2.72664658449165854633215225265153894151473146446498);
    //calcCubicNabla (degcubic, p0, dir);
    dir = calcNabla (p0);

    /*
     * q0 is a point NOT belonging to the descent direction through p0
     */
    q0 = Coordinate (p0.x - dir.y, p0.y + dir.x);

    line1 = LineData(p0, p0+dir);
    line2 = LineData(q0, q0+dir);
        
    count1 = count2 = 0;
    for (i = 1; i <= 3; i++)
    {
        pdum = calcCubicLineIntersect(*this, line1, i, isvalid);
        if (isvalid) {p = pdum; count1++;}
        pdum = calcCubicLineIntersect(*this, line2, i, isvalid);
        if (isvalid) {q = pdum; count2++;}
    }
    if (count1 != 1 || count2 != 1)
    {
        //if (count1 != 1) printf ("ERROR: found %d intersections with first line\n", count1);
        if (count1 != 1) qWarning() << "ERROR: found" << count1 <<  "intersections with first line";
        //if (count2 != 1) printf ("ERROR: found %d intersections with second line\n", count2);
        if (count2 != 1) qWarning() << "ERROR: found" << count2 <<  "intersections with second line";
        return LineData (Coordinate::invalidCoord(), Coordinate::invalidCoord());
    }

    return LineData(p, q);
}

const CubicCartesianData calcCubicBundle (const CubicCartesianData &c1, const CubicCartesianData &c2, double alpha, double beta)
{
    CubicCartesianData result = CubicCartesianData();

    for (int i = 0; i < 10; i++)
    {
      result.coeffs[i] = alpha*c1.coeffs[i] + beta*c2.coeffs[i];
    }
    return result;
}

double CubicInvariantsSJ::getS() const
{
    return invariants[0];
}

double CubicInvariantsSJ::getJ() const
{
    return invariants[1];
}

double CubicInvariantsSJ::getDelta() const
{
    double J = getJ();
    double S = getS();

    return J*J - 64*S*S*S;
}

const QString CubicInvariantsSJ::invariantsSJString() const
{
    QString ret = "S = %1, J = %2, J^2 - 64 S^3 = %3";
    double S = getS();
    double J = getJ();
    ret = ret.arg( S, 0, 'g', 8 );
    ret = ret.arg( J, 0, 'g', 8 );
    ret = ret.arg( getDelta(), 0, 'g', 8 );

    return ret;
}
