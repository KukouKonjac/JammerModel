#pragma once

#include "Datastructure.hpp"

class myAntenna {
    public:
    myAntenna()=default;
    //myAntenna(const myAntenna &aAtenna);
    ~myAntenna() = default;

    enum ScanMode {
        cSCAN_FIXED = 0, //<! The beam is fixed
        cSCAN_AZ = 1,    //<! The beam scans only in azimuth
        cSCAN_EL = 2,    //<! The beam scans only in elevation
        cSCAN_AZ_EL = 3  //<! The beam can scan in both azimuth and elevation
    };

    //! Electronic beam steering capabilities.
    enum EBS_Mode {
        cEBS_NONE = 0,      //!< No electronic beam steering
        cEBS_AZIMUTH = 1,   //!< Electronic beam steering in azimuth
        cEBS_ELEVATION = 2, //!< Electronic beam steering in elevation
        cEBS_BOTH = 3       //!< Electronic beam steering in azimuth and elevation
    };

    //! The scan stabilization indicates in which axes scan stabilization is
    //! performed.
    enum ScanStabilization {
        cSS_NONE = 0,  //!< Scan is not stabilization
        cSS_PITCH = 1, //!< Scan is stabilized in pitch
        cSS_ROLL = 2,  //!< Scan is stabilized in roll
        cSS_BOTH = 3   //!< Scan is stabilized in pitch and roll
    };

    void updateMotionState(const vector3& nextpos);
    // set the heigth of the antenna with respect to the platform to which it is
    // attached only for physically scanning radars
    void setHeight(double aHeight);
    double getHeight() const { return offset.z; }

    // set the pitch angle
    void setPitch(double aPitch);
    double getPitch() const { return pitch; }

    // return and set the azimuth field of view
    void setAzimuthFieldOfView(double aMinAzimuth, double aMaxAzimuth);

    void setLongitude(double aLongitude) { longitude = aLongitude; }
    double getLongitude() const { return longitude; }
    void setLatitude(double aLatitude) { latitude = aLatitude; }
    double getLatitude() const { return latitude; }
    void setAltitude(double aAltitude) { altitude = aAltitude; }
    double getAltitude() const { return altitude; }

    // set the elevation field of view
    void setElevationFieldOfView(double aMinElevation, double aMaxElevation);

    // return and set the minimum and maximum range
    void getRangeLimits(double& aMinRange, double& aMaxRange) const {
        aMinRange = mMinRange;
        aMaxRange = mMaxRange;
    }
    // bubblesort

    void setRangeLimits(double aMinRange, double aMaxRange) {
        mMinRange = aMinRange;
        mMaxRange = aMaxRange;
    }

    // return and set the minimum and maximum altitude
    void getAltitudeLimits(double& aMinAltitude, double& aMaxAltitude) const {
        aMinAltitude = mMinAlt;
        aMaxAltitude = mMaxAlt;
    }
    void setAltitudeLimits(double aMinAltitude, double aMaxAltitude) {
        mMinAlt = aMinAltitude;
        mMaxAlt = aMaxAltitude;
    }

    //! Get the electronic beam steering capabilities.
    EBS_Mode GetEBS_Mode() const { return mEBS_Mode; }
    //! Set the electronic beam steering capabilities.
    void SetEBS_Mode(EBS_Mode aEBS_Mode) { mEBS_Mode = aEBS_Mode; }
    //! Get the azimuth specific steering loss exponent.
    double GetEBS_AzLossExponent() const { return mEBS_AzLossExponent; }

    //! Get the elevation specific steering loss exponent.
    double GetEBS_ElLossExponent() const { return mEBS_ElLossExponent; }

    //! Set the electronic beam steering exponent specific to azimuth dropoff.
    void SetEBS_AzLossExponent(double aEBS_LossExponentAz) {
        mEBS_AzLossExponent = aEBS_LossExponentAz;
    }

    //! Set the electronic beam steering exponent specific to elevation dropoff.
    void SetEBS_ElLossExponent(double aEBS_LossExponentEl) {
        mEBS_ElLossExponent = aEBS_LossExponentEl;
    }

    //! Get the azimuth electronic beam steering cosine steering limit.
    //! The cosine steering limit used in computing the electronic steering losses
    //! (cos(steering limit angle))
    double GetEBS_AzCosSteeringLimit() const { return mEBS_AzCosSteeringLimit; }
    //! Get the electronic beam steering cosine steering limit.
    //! The cosine steering limit used in computing the electronic steering losses
    //! (cos(steering limit angle))
    double GetEBS_ElCosSteeringLimit() const { return mEBS_ElCosSteeringLimit; }

    //! Set the electronic beam steering cosine steering limit in azimuth.
    void SetEBS_AzCosSteeringLimit(double aEBS_AzCosSteeringLimit) {
        mEBS_AzCosSteeringLimit = aEBS_AzCosSteeringLimit;
    }
    //! Set the electronic beam steering cosine steering limit in elevation.
    void SetEBS_ElCosSteeringLimit(double aEBS_ElCosSteeringLimit) {
        mEBS_ElCosSteeringLimit = aEBS_ElCosSteeringLimit;
    }

    //! Get the beam scanning mode
    ScanMode GetScanMode() const { return mScanMode; }

    //! Set the beam scanning mode.
    void SetScanMode(ScanMode& aScanMode) { mScanMode = aScanMode; }

    //! Get the scan stabilization mode.
    ScanStabilization GetScanStabilization() const { return mScanStabilization; }

    //! Set the scan stabilization mode.
    void SetScanStabilization(ScanStabilization aScanStabilization) {
        mScanStabilization = aScanStabilization;
    }
    //! Get the azimuth scan limits.
    void GetAzimuthScanLimits(double& aMinAzScan, double& aMaxAzScan) const {
        aMinAzScan = mMinAzScan;
        aMaxAzScan = mMaxAzScan;
    }
    void SetAzimuthScanLimits(double aMinAzScan, double aMaxAzScan) {
        mMinAzScan = aMinAzScan;
        mMaxAzScan = aMaxAzScan;
    }

    //! Get the elevation scan limits.
    void GetElevationScanLimits(double& aMinElScan, double& aMaxElScan) const {
        aMinElScan = mMinElScan;
        aMaxElScan = mMaxElScan;
    }
    void SetElevationScanLimits(double aMinElScan, double aMaxElScan) {
        mMinElScan = aMinElScan;
        mMaxElScan = aMaxElScan;
    }
    double mMinRange;
    double mMaxRange;
    // location and aspect methods
    void ComputeAspect(vector3 aTargetPosition);
    // compute the actual beam aspect angle
    void ComputeBeamAspect();

    double ComputeBeamSteeringLoss(double aEBS_Az, double aEBS_El); // To Do

    // calculate whether the target is in the field of view of the antenna
    bool isInFieldOfView(const vector3& aTargetPosition);
    // calculate whether the target is in altitude range limits of the antenna
    bool isInAltitudeRange(double altitude);
    // calculate whether the target is in range limits of the antenna
    bool isInRange(const vector3& aTargetPosition);

    double GetMinimumElevationScanLimit() const { return mMinElScan; }
    double GetMaximumElevationScanLimit() const { return mMaxElScan; }
    double mMinAzScan; // radians
    double mMaxAzScan; // radians
    double mMinElScan; // radians
    double mMaxElScan; // radians
    double longitude;
    double latitude;
    double altitude;
    vector3 mThisToTgtVec;
    vector3 offset; //<! The offset of the antenna with respect to the platform to
    // which it is attached

    vector3 position; //<! The position of the radar in the world coordinate system
    vector3 velocity; //<! The velocity of the radar in the world coordinate system

    double pitch; //<! The pitch angle of the antenna
    //! the cosine of the maximum electronic beam steering angle in azimuth.
    double mEBS_AzCosSteeringLimit;

    //! the cosine of the maximum electronic beam steering angle in elevation.
    double mEBS_ElCosSteeringLimit;

    //! The exponent 'n' of cos(x)^n for azimuth component beam losses.
    //! For the case when azimuth dropoff are not uniform.
    double mEBS_AzLossExponent;

    //! The exponent 'n' of cos(x)^n for elevation component beam losses.
    //! For the case when elevation dropoff are not uniform.
    double mEBS_ElLossExponent;
    //! The degrees-of-freedom for electronic beam steering.
    EBS_Mode mEBS_Mode;

    //! @name Scan limits with respect to the current cue.
    //@{
    //! The degrees-of-freedom for scanning.
    ScanMode mScanMode;
    //! The degrees-of-freedom for scan-stabilization
    ScanStabilization mScanStabilization;


    double mbeamAz;
    double mbeamEl;

    bool isInFOV;
    double mThisToTgtAz;
    double mThisToTgtEl;



    double mMinAlt;
    double mMaxAlt;
};

//! An object that represents the physical location and orientation of the
//! antenna.
