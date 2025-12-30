#pragma once

#include <string>
#include <vector>

#include "datastructure.hpp"
#include "XmtrRcvr.h"
//#include "Component.h"
#include "EM_Types.hpp"
#include "Trans.h"

class Recei : public XmtrRcvr
{
    public:
    //! @name Definitions to support the component list on the receiver.
    //@{
    //! Even though this isn't a component, it must have a role in order to use component factories.

    //using Component = WsfEM_RcvrComponent;
    //using ComponentList = WsfComponentListT<WsfEM_RcvrComponent>;
    //@}

    //! RcvrFunction defines the intended purpose of the receiver.
    enum RcvrFunction
    {
        cRF_UNDEFINED,                //!< Undefined
        cRF_COMM,                     //!< Communications
        cRF_SENSOR,                   //!< Active or Semi-Active Sensing (narrowband or matched frequency sensing, e.g. radar)
        cRF_PASSIVE_SENSOR,           //!< Passive Sensing (wideband sensing, etc.)
        cRF_INTERFERER                //!< Interfering system
    };
    Recei()=default;
    ~Recei()=default;

    Recei(RcvrFunction   aFunction, myAntenna* aAntennaPtr = nullptr);

    Recei(const Recei& aSrc, myAntenna* aAntennaPtr = nullptr);

    //~Recei() override;

    //! Required to display error messages in WsfComponentFactoryList.
    std::string GetName() const { return "receiver"; }

    double ComputeReceivedPower(double                    aSourceAz,
        double                    aSourceEl,
        double                    aEBS_Az,
        double                    aEBS_El,
        double                    aReceivedPowerDensity,
        EM_Types::Polarization aPolarization,
        double                    aFrequency);

    double ComputeSignalToNoise(double aReceivedSignalPower, double aClutterPower);

    double GetBandwidthEffect(double aSignalFreq,
        double aSignalBW) const;

    //! Get the minimum detectable signal-to-noise ratio
    //! @return the minimum detection signal-to-noise (absolute ratio, NOT dB)
    double GetDetectionThreshold() const { return mDetectionThreshold; }

    //! Get the intended function of the receiver.
    //! @returns The intended function of the receiver.
    RcvrFunction GetFunction() const { return mFunction; }

    //! Get the receiver bandwidth.
    //! @return The receiver bandwidth (Hz).
    double GetInstantaneousBandwidth() const { return mInstantaneousBandwidth; }

    //! Get the noise power level
    //! @return Noise power (Watts)
    double GetNoisePower() const { return mNoisePower; }

    //! Return the source of the noise power
    //! @return true if noise power was defined in the input file
    bool IsNoisePowerExplicit() const { return mExplicitNoisePower; }

    //! Get the noise figure
    //! @return Noise figure (Linear)
    double GetNoiseFigure() const { return mNoiseFigure; }

    //! Get the noise power level
    //! @return The current noise multiplier  (absolute ratio, NOT dB)
    //! @note This is the multiplier that is used in SNR calculations.
    double GetNoiseMultiplier() const { return mNoiseMultiplier; }

    //! Set the noise multiplier
    //! @param aNoiseMultiplier The noise multiplier (absolute ratio, NOT dB)
    void SetNoiseMultiplier(double aNoiseMultiplier) { mNoiseMultiplier = aNoiseMultiplier; }

    double GetPolarizationEffect(EM_Types::Polarization aPolarization) const;

    void SetAntennaOhmicLoss(double aAntennaOhmicLoss);

    double GetAntennaOhmicLoss() { return mAntennaOhmicLoss; }

    //! Set the threshold required for detection.
    //! @param aDetectionThreshold The minimum detectable signal-to-noise (absolute ratio, NOT dB)
    void   SetDetectionThreshold(double aDetectionThreshold) { mDetectionThreshold = aDetectionThreshold; }

    void SetPolarizationEffect(EM_Types::Polarization aPolarization,
        double                    aFraction);

    void SetReceiveLineLoss(double aReceiveLineLoss);

    double GetReceiveLineLoss() const { return aReceiveLineLoss; }


    //! @name Internal utility functions.
    //@{
    void UpdateNoisePower(double aPulseWidth = 0.0);

    static double ComputeSystemNoiseTemperature(double aElevation,
        double aAntennaOhmicLoss,
        double aReceiveLineLoss,
        double aNoiseFigure,
        double aFrequency);
    //@}

    //! Check for transmitter masking, includes terrain check flag also
    //! Transmitter flag utilized primarily for bistatic interactions.
    bool CheckXmtrMasking() { return mCheckXmtrMasking && CheckMasking(); }
    myAntenna mAntenna;
    antennaPattern mAntennaPattern;
    double internalLoss;


    protected:

    //void UpdateIndices();

    //typedef std::vector<Trans*> InteractorList;
    //! @name Lists of transmitters that can potentially interact with this receiver.
    //! This is used by interferers and passive sensors to speed up processing.
    //@{
    //InteractorList mCommInteractors;
    //InteractorList mSensorInteractors;
    //InteractorList mInterferenceInteractors;
    //@}

    private:

    void UpdatePolarizationEffects();


    //@}

    RcvrFunction   mFunction;
    float          mPolarizationEffects[EM_Types::cPOL_COUNT];
    float          mExplicitPolarizationEffects[EM_Types::cPOL_COUNT];
    double         mInstantaneousBandwidth;
    double         mNoisePower;
    double         mNoiseFigure=0.5e15;
    double         mNoiseMultiplier=1;
    double         mAntennaOhmicLoss;
    double         aReceiveLineLoss;
    double         mDetectionThreshold;
    bool           mExplicitInstantaneousBandwidth;
    bool           mExplicitNoisePower;

    bool           mCheckXmtrMasking;
};