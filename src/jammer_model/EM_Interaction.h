#pragma once
#include "Trans.h"
#include "Receiver.h"
#include "Target.h"
#include "DataStructure.hpp"
#include "BlakeAttenuation.h"


class EM_Interaction
{
public:
	EM_Interaction()=default;
	~EM_Interaction() = default;


    enum Geometry
    {
        cXMTR_TO_TARGET,
        cTARGET_TO_RCVR,
        cXMTR_TO_RCVR
    };

    //! Represents the location of a platform or device.
    struct LocationData
    {
        vector3 mPos{ 0.0, 0.0, 0.0 };     //!< Position 经纬高
        vector3 mPosWCS{ 0.0, 0.0, 0.0 };     //!< Position (meters)

        double mLat{ 0.0 };                 //!< Latitude (decimal degrees)
        double mLon{ 0.0 };                 //!< Longitude (decimal degrees)
        double mAlt{ 0.0 };                 //!< Altitude (meters)
    };

    //! Represents the relative location of one object with respect to another.
    //! @note The azimuth and elevation angle are with respect to the CUED orientation of the source object.
    //!
    //! @note This data may not be valid if the Begin<>Interaction methods returned early due to a failed
    //! constraint check (they exit as soon as possible to eliminate unnecessary computations). Observers
    //! using this data (e.g.: WsfEventOutput) should call ComputeUndefinedGeometry prior to using this data.
    struct    RelativeData
    {
        double mRange{ -1.0 }; //!< Range to the other object (meters).

        vector3 mRelPos{ 0.0, 0.0, 0.0 }; //!< Relative position vector (meters).

        double mAz{ 0.0 };                      //!< The apparent azimuth of the other object (radians)
        double mEl{ 0.0 };                      //!< The apparent elevation of the other object (radians)
    };

    //! Represents the antenna gain lookup.
    struct BeamData
    {
        //! Azimuth of the target with respect to the beam (radians).
        //! This is valid only if mGain >= 0.0.
        double mAz{ 0.0 };

        //! Elevation of the target with respect to the beam (radians).
        //! This is valid only if mGain >= 0.0.
        double mEl{ 0.0 };

        //! Gain at the specified az/el (absolute, not dB).
        //! This is valid only if it is >= 0.0.  The special value of 0 indicates that
        //! the gain has not yet been defined, but that the az/el values are valid.
        double mGain{ -1.0 };

        //! The azimuth of the beam with respect to the antenna face (radians).
        //! This is valid only if mGain >= 0.0.
        double mEBS_Az{ 0.0 };

        //! The elevation of the beam with respect to the antenna face (radians).
        //! This is valid only if mGain >= 0.0.
        double mEBS_El{ 0.0 };
    };
    //预备计算和处理
    void BeginTwoWayInteraction(Trans* aTrans,Recei* aRecei,Target* aTarget);
    void BeginOneWayInteraction(Trans* aTrans, Recei* aRecei);


    double ComputeAttenuationFactor(Geometry aGeometry);
    void GetRangeAzElAltitude(vector3 aSrc, vector3 aDes, double& range,double &azimuth, double& elevation, double& altitude);

    void GetRangeAzElAltitude(double &range, double& azimuth, double &elevation,double& altitude);



    void ComputeMaskingFactor();

    void ComputeRadarSigAzEl();

    //主要用于干扰机信号单向传播
    double ComputeRF_OneWayPower();

    double ComputeRF_TwoWayPower(double aCrossSection);

    double ComputeRF_ReceivedPower(double aPowerDensity);

    double ComputeRF_TransmittedPower();


    //! Return the pointer to the receiver.
    //!
    //! @returns The pointer to the receiver.
    Recei* GetReceiver() const { return mRecei; }

    //! Return the pointer to the transmitter.
    //!
    //! @returns The pointer to the transmitter or 0 if the interaction does not
    //!          involve a transmitter.
    Trans* GetTransmitter() const { return mTrans; }

    //! Return the pointer to the target platform.
    //!
    //! @returns The pointer to the target platform or 0 if the interaction is
    //!          one that doesn't involve a target platform.
    Target* GetTarget() const { return mTarget; }

    void SetReceiverBeamPosition();

    void SetReceiverBeamPosition(const BeamData& aBeamData);

    void SetTransmitterBeamPosition();

    void SetTransmitterBeamPosition(const BeamData& aBeamData);

    bool WithinFieldOfView(myAntenna* aAntennaPtr,
        LocationData& aSrcLoc,
        LocationData& aTgtLoc,
        RelativeData& aSrcToTgt,
        RelativeData& aTgtToSrc,
        bool           aIgnoreLimits = false);


    //! 'true' if a two-way interaction is 'bistatic'.
//! (i.e.: the transmitter and receiver are not at the same location)
    bool mBistatic{ false };

    //! Location of the transmitter.
    //! @note This is valid only if the interaction involves a transmitter.
    LocationData mTransLoc;

    //! Location of the receiver.
    //! @note This is valid only if the interaction involves a receiver.
    LocationData mReceiLoc;

    //! Location of the target.
    //! @note This is valid only if the interaction involves a target platform.
    LocationData mTargetLoc;

    //! Receiver-to-target relative data.
    //! @note This is valid only if the interaction involves a target platform.
    RelativeData mReceiToTgt;

    //! Target-to-receiver relative data.
    //! @note This is valid only if the interaction involves a target platform.
    RelativeData mTgtToRecei;

    //! Transmitter-to-target relative data.
    //! @note This is valid only if the interaction involves a transmitter and a
    //! target platform.
    RelativeData mTransToTgt;

    //! Target-to-transmitter relative data.
    //! @note This is valid only if the interaction involves a transmitter and a
    //! target platform.
    RelativeData mTgtToTrans;

    //! Transmitter-to-receiver relative data.
    //! @note This is only valid for one-way transmitter-receiver interactions.
    RelativeData mTransToRecei;

    //! Receiver-to-transmitter relative data.
    //! @note This is only valid for one-way transmitter-receiver interactions.
    RelativeData mRceveiToTrans;

    //! Antenna gain lookup data for the receiver.
    BeamData mRcvrBeam;

    //! Antenna gain lookup data for the transmitter.
    BeamData mXmtrBeam;

    //! The masking factor.
    //! A factor in the range [0..1] that accounts for blockage or attenuation by structure.
    //! A value of 1 indicates there no blockage or attenuation by structure while a value of
    //! zero indicates blockage or attenuation.
    //!
    //! @note This includes the effects of both the transmitter and receiver sides.
    double mMaskingFactor{ 1.0 };

    //! Infrared signature (radiant intensity) (watts/steradian)
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mInfraredSig{ -1.0 };

    //! Azimuth used for infrared signature determination (radians).
    //! @note This is valid only if mInfraredSig > 0.
    double mInfraredSigAz{ 0.0 };

    //! Elevation used for infrared signature determination (radians).
    //! @note This is valid only if mInfraredSig > 0.
    double mInfraredSigEl{ 0.0 };

    //! Radar signature (cross section) (m^2)
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mRadarSig{ -1.0 };

    //! Azimuth used for radar signature determination (radians).
    //! @note This is valid only if mRadarSig > 0.
    //! 雷达观测视线对于目标的角度，正俯视是为0，到Pi，正侧视为0，正机头为Pi/2，正机尾为-Pi/2
    double mRadarSigAz{ 0.0 };

    //! Elevation used for radar signature determination (radians).
    //! @note This is valid only if mRadarSig > 0.
    double mRadarSigEl{ 0.0 };

    //! Transmitted power (watts).
    //! The transmitted power at the antenna face.
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mXmtdPower{ 0.0 };

    //! Power density at the target (Watts/meter^2)
    //! This is the power density at the target body (for a two-way interaction) or at the
    //! face of the receiver antenna (one-way interaction).
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mPowerDensityAtTarget{ 0.0 };

    //! Received power (watts).
    //! The received power at the input to the detector.
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mRcvdPower{ 0.0 };

    //! Receiver noise power (watts)
    //! The internal receiver noise.
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mRcvrNoisePower{ 0.0 };

    //! Clutter power (watts)
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mClutterPower{ 0.0 };

    //! Interference power (watts)
    //! @note This is valid only if it is greater than zero.
    double mInterferencePower{ 0.0 };

    //! The interference effect factor [0..1]
    //! A value of 0 indicates there was no effects-based interference.
    //! A value of 1 indicates the signal was total blocked by effects-based interference.
    //! The default value is 0.0 (no interference).
    double mInterferenceFactor{ 0.0 };

    //! Absolute signal to noise ratio (not dB).
    //! This should probably be called signal-to-interference ratio, where the interference
    //! is the sum of the receiver noise, clutter power and other interfering effects.
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mSignalToNoise{ 0.0 };

    //! The pattern propagation factor.
    //! This is typically called 'F40' and represents the gains and losses due to things
    //! like multipath interference.
    //! @note This value is invalid unless > 0.0.
    double mPropagationFactor{ 1.0 };

    //! The atmospheric absorption factor (0-1).
    //! Typically called the atmospheric attenuation or transmittance, this represents the
    //! fraction of the transmitted signal that is NOT blocked by the atmosphere.
    //! A value of 1 indicates the atmosphere did not absorb (attenuate) the signal while a
    //! a value of 0 indicates the atmosphere absorbed ALL the signal.
    //! @note This value is invalid unless > 0.0.
    double mAbsorptionFactor{ 0.0 };

    //! Infrared background radiant intensity (watts/steradian)
    //! @note This value is invalid unless mSignalToNoise > 0.0.
    double mBackgroundRadiantIntensity{ 0.0 };

    //! Infrared contrast radiant intensity (watts/steradian)
    //! @note This value is invalid unless mSignalToNoise > 0.0.
    double mContrastRadiantIntensity{ 0.0 };

    //! The nominal detection threshold.
    //! The signal-to-noise ratio above which a detection is nominally declared. Note that even though the
    //! signal-to-noise may exceed this value, a detection may not be declared because of probabilistic effects.
    //! @note If the value is less than or equal to zero then it hasn't been determined.
    double mDetectionThreshold{ 0.0 };

    //! The approximate number of pixels the target occupies in the image.
    //! (For imaging sensors only)
    //! @note If the value is zero then it hasn't been determined.
    double mPixelCount{ 0.0 };

    //! The scale factor used to determine the EFFECTS of atmospheric refraction.
    //! This is typically 4/3 for RF and 1 for optical.
    double mEarthRadiusScale{ 0.0 };


    //! The computed zone-based attenuation factor.
    double mZoneAttenuationValue{ 0.0 };

    


    Trans* mTrans;
    Recei* mRecei;
    Target* mTarget;
    Geometry mGeometry;
    BlakeAttenuation* mBlakeAttenuation;
};

