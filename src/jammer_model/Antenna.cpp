#include "Antenna.h"
#include <cmath>

void myAntenna::updateMotionState(const vector3& nextpos) {
    position = nextpos;
}

void myAntenna::setHeight(double aHeight) {
    offset.z = aHeight;
}
void myAntenna::setPitch(double aPitch) {
    pitch = aPitch;
}

void myAntenna::setAzimuthFieldOfView(double aMinAzimuth, double aMaxAzimuth) {
    mMinAzScan = aMinAzimuth;
    mMaxAzScan = aMaxAzimuth;
}

void myAntenna::setElevationFieldOfView(double aMinElevation, double aMaxElevation) {
    mMinElScan = aMinElevation;
    mMaxElScan = aMaxElevation;
}

void myAntenna::ComputeAspect(vector3 aTargetPosition) {
    // Compute the aspect angle to the target.


    mThisToTgtVec = aTargetPosition - position;
    mThisToTgtAz = atan2(mThisToTgtVec.y, mThisToTgtVec.x);
    if (aTargetPosition.x * aTargetPosition.y != 0) {
        mThisToTgtEl = atan2(mThisToTgtVec.z, sqrt(mThisToTgtVec.x * mThisToTgtVec.x + mThisToTgtVec.y * mThisToTgtVec.y));
    }
    else {
        mThisToTgtEl = UTMath::cPI_OVER_2;
        if (mThisToTgtVec.z > 0) {
            mThisToTgtEl = -UTMath::cPI_OVER_2;
        }
    }
    return;
}


void myAntenna::ComputeBeamAspect() {
    //电子波束可操纵
    if (mEBS_Mode != 0) {
        if (mEBS_Mode == 3) {
            mbeamAz = mThisToTgtAz;
            mbeamEl = mThisToTgtEl;
        }
        else if (mEBS_Mode == 1) {
            mbeamAz = mThisToTgtAz;
        }
        else if (mEBS_Mode == 2) {
            mbeamEl = mThisToTgtEl;
        }
    }
    else {
        if (mScanMode == 1 || mScanMode == 3) {
            mbeamAz = mThisToTgtAz;
            //to do
        }
        else if (mScanMode == 2 || mScanMode == 3) {
            mbeamEl = mThisToTgtEl;

        }
        else {
            mbeamAz = 0;
            mbeamEl = 0;
        }
        //电子波束不可操纵
    }
}

double myAntenna::ComputeBeamSteeringLoss(double aEBS_Az, double aEBS_El) {
    double gainFactor = 1;
    //to do
    if (mEBS_Mode != cEBS_NONE)
    {
        // Compute the solid angle between using the definition of the dot product.
        //
        // The BCS    pointing vector is: [1, 0, 0].
        // The target pointing vector is: [cos(az)*cos(el), sin(az)*cos(el), sin(el)].
        // So the dot product reduces to: cos(az)*cos(el).
        //
        // If fabs(cosTheta) > 0.8 then then it used the definition of the cross product
        // to get the sine of the angle. I extracted this code and did a comparison involving all octants and
        // I couldn't find a case where it was needed.
        //
        // Also, some models clamp the steering angle to a maximum of 89 degrees. We don't want to see behind
        // us and we don't want the loss factor to go to zero because of potential math problems.

        // In the front hemisphere
        double cosAz = cos(aEBS_Az);
        double cosEl = cos(aEBS_El);
        if (cosAz < 0.0) // In the rear hemisphere
        {
            double ebsAz = UTMath::NormalizeAngleMinusPi_Pi(aEBS_Az);
            ebsAz = fabs(ebsAz);

            cosAz = cos(UTMath::cPI - ebsAz);

            double theta = acos(cosAz * cosEl);
            double cosTheta = cos(UTMath::cPI - theta);
            if (cosEl != 0.0)
            {
                cosAz = cosTheta / cosEl;
            }
        }

        // Angles greater than 89.9 are treated as pointing back into the face.
        if (((cosAz * cosEl) > 0.001745328366) && // cos(89.9)
            (cosAz >= mEBS_AzCosSteeringLimit) && (cosEl >= mEBS_ElCosSteeringLimit))
        {
            gainFactor = cosAz * cosEl;
            // Apply the loss exponent if one was specified.
            if ((mEBS_AzLossExponent != 1.0) || (mEBS_ElLossExponent != 1.0))
            {
                gainFactor = pow(cosAz, mEBS_AzLossExponent) * pow(cosEl, mEBS_ElLossExponent);
            }
        }
        else
        {
            // Outside the steering limit. Return a very small gain factor.
            gainFactor = 1.0E-10;
        }
    }





    return gainFactor;
}

bool myAntenna::isInFieldOfView(const vector3& aTargetPosition) {
    ComputeAspect(aTargetPosition);
    if (mThisToTgtAz<mMaxAzScan && mThisToTgtEl < mMaxElScan) {
        return true;
    }
    else {
        return false;
    }

    /*bool inFov = false;
    if ((mThisToTgtAz >= -UTMath::cPI) && (mThisToTgtAz <= UTMath::cPI))
    {
        double              sinAz = sin(mThisToTgtAz);
        double              cosAz = cos(mThisToTgtAz);
        double              sinEl = sin(mThisToTgtEl);
        double              cosEl = cos(mThisToTgtEl);
        double              targetVec[3] = { cosEl * cosAz, cosEl * sinAz, sinEl };
        static const double boresight[3] = { 1.0, 0.0, 0.0 };
        double              targetAngleFromBoresight =
            acos(UTMath::NormalizeSinCosMinusOne_One(targetVec[0]*boresight[0]+targetVec[1]*boresight[1]+targetVec[2]*boresight[2]));
        inFov = (targetAngleFromBoresight <= UTMath::cPI_OVER_2);
    }
        return inFov;*/
}

bool myAntenna::isInAltitudeRange(double altitude) {
    double relTgtAlt = altitude - position.z;
    if (relTgtAlt<mMinAlt || relTgtAlt>mMaxAlt) {
        return false;
    }
    return true;
}

bool myAntenna::isInRange(const vector3& aTargetPosition) {
    double range=ComputeDist::ComputeDist_LLA(LCoord(aTargetPosition.x,aTargetPosition.y,aTargetPosition.z),LCoord(position.x,position.y,position.z));
    
    if (range > mMaxRange || range < mMinRange) {
        return false;
    }
    else {
        return true;
    }
}

