#pragma once 

#include "Datastructure.hpp"
#include "antenna.h"
#include "antennaPattern.h"
#include "EM_Types.hpp"
class XmtrRcvr {
    public:
    //! Vector of pairs of antenna pattern pointer and associated lower frequency bounds
    //typedef std::vector< std::pair<antennaPattern*, double> >  AntennaPatternList;
    XmtrRcvr() = default;
    //XmtrRcvr(myAntenna* aAntennaPtr=nullptr);
    //XmtrRcvr(const XmtrRcvr& aSrc, myAntenna* aAntennaPtr);
    ~XmtrRcvr() = default;

    myAntenna* GetAntenna() const { return mAntennaPtr; }
    void SetAntenna(myAntenna* aAntenna) { mAntennaPtr = aAntenna; }
    //antennaPattern* GetAntennaPattern(EM_Types::Polarization aPolarization, double                    aFrequency) const;

    //bool SetAntennaPattern(antennaPattern* aAntennaPatternPtr, EM_Types::Polarization aPolarization, double                    aFrequency);

    //bool AddAntennaPattern(antennaPattern* aAntennaPatternPtr, EM_Types::Polarization aPolarization, double                    aFrequency);

    //const AntennaPatternList* GetAntennaPatternList(EM_Types::Polarization aPolarization) const;
    //! Get the angle of the boresight of the antenna gain pattern above/below (+/-) the antenna boresight.
    //! Note that this is used primarily to model stacked beam radar systems.
    double GetBeamTilt() const { return mBeamTilt; }

    //! Set the angle of the boresight of the antenna gain pattern above/below (+/-) the antenna boresight.
    void SetBeamTilt(double aBeamTilt) { mBeamTilt = aBeamTilt; }

    bool CheckMasking() const { return mCheckMasking; }

    //! enable/disable checking of horizon masking
    void SetCheckMasking(bool aCheckMasking) { mCheckMasking = aCheckMasking; }

    //! disables the checking of horizon masking (retained for compatibility)
    void DisableMaskingCheck() { mCheckMasking = false; }
    //! @name Mode Association and Index methods.
      //!
      //! The use of these methods is completely optional. Complex systems may use these to identify the
      //! context in which a a specific xmtr/rcvr exists (e.g.: a particular xmtr/rcvr may represent 'beam x'
      //! in 'mode y'). Some observers (the DIS observer in particular) make use of the information if it
      //! is available.
      //!
      //! @note These are purely optional! Users of the 'Get' methods should be careful!

      //@{
      //! Get the mode with which this xmtr/rcvr is associated.
      //! @note This may be zero (association is optional).
      //! @note This is valid only after initialization.
     // WsfMode* GetMode() const                             { return mModePtr; }

      //! Set the mode with which this xmtr/rcvr is associated.
      //! @note The caller retains ownership of the mode.
      //! @note The value is not propagate across copy construction.
      //void SetMode(WsfMode* aModePtr)                      { mModePtr = aModePtr; }

      //! Get the index of the xmtr/rcvr in the complex assembly.
    size_t GetIndex() const { return mIndex; }

    //! Set the index of the xmtr/rcvr in the complex assembly.
    void SetIndex(size_t aIndex) { mIndex = aIndex; }
    //@}

   // WsfSimulation* GetSimulation() const;

   // WsfEM_Manager* GetEM_Manager() const;

    //! Get the earth radius multiplier (to account for diffraction).
    //! @return The earth radius multiplier (default 1)
    //! @note This is only for passive systems where there is not a corresponding transmitter object.
    double GetEarthRadiusMultiplier() const { return mEarthRadiusMultiplier; }

    //! Get the EM operating frequency.
    //! @return The current operating frequency (Hz).
    double GetFrequency() const { return mFrequency; }

    //! Get the EM operating bandwidth.
    //! @return The operating bandwidth (Hz).
    double GetBandwidth() const { return mBandwidth; }

    //! Return the source of the bandwidth
    //! @return true if bandwidth was defined in the input file
    bool IsBandwidthExplicit() const { return mExplicitBandwidth; }

    //! Get the internal loss.
    //! @return Internal loss (absolute ratio, NOT dB)
    //! @note This is a LOSS FACTOR (which is 1/GAIN). Therefore it should be greater than 1.
    double GetInternalLoss() const { return mInternalLoss; }

    //! Get the polarization of the EM system.
    EM_Types::Polarization GetPolarization() const { return mPolarization; }
    //! Set the earth radius multiplier (to account for diffraction).
         //! @param aMultiplier The new earth radius multiplier.
         //! @note This is only for passive systems where there is not a corresponding transmitter object.
    void   SetEarthRadiusMultiplier(double aMultiplier) { mEarthRadiusMultiplier = aMultiplier; }

    void SetAttenuationInputEnabled(bool aEnabled) { mAttenuationInputEnabled = aEnabled; }
    //! Enable or disable 'propagation_model' input
    void SetPropagationInputEnabled(bool aEnabled) { mPropagationInputEnabled = aEnabled; }
    //@}

    myAntenna* mAntennaPtr;
    antennaPattern* mAntennaPatternPtr;
    std::string mAttenauationType;
    std::string mPropagationType;
    bool isInFov;
    //! Pointer to the atmospheric attenuation model.
      //WsfEM_Attenuation*               mAttenuationPtr;

      //! Pointer to the propagation object.
      //WsfEM_Propagation*               mPropagationPtr;

      //! The mode with which the xmtr/rcvr is associated.
      //! This may be zero. (association is optional).
      //WsfMode*                         mModePtr;
            //! Array of the polarization possibilities each containing a vector of Antenna pattern
      //! pointer/frequency pairs. If vector is empty, then there is no gain pattern and
      //! any gain is assumed to be 1.0
      //AntennaPatternList               mPatternTables[WsfEM_Types::cPOL_COUNT];

      //! Pointer to the transmitter/receiver which is associated to this receiver/transmitter.
      //! If two systems are linked then some unassigned values in one system will be implied from the
      //! other system. This makes user configuration a little easier.
      //WsfEM_XmtrRcvr*                  mAssociatePtr;

      //! Pointer to 'aux_data' (may be zero if no data exists)
      //mutable WsfAttributeContainer*   mAuxDataPtr;

      //! The tilt angle of the boresight of the antenna gain pattern above/below (+/-) the antenna boresight.
      //! Note that this is primarily intended for modeling stack-beam radars. Other uses have not been examined.
    double                           mBeamTilt;

    double                           mEarthRadiusMultiplier;
    double                           mFrequency;
    double                           mBandwidth;
    double                           mInternalLoss;
    double                           mMultipliers = 1646018;
    EM_Types::Polarization           mPolarization;
    //! The index of this xmtr/rcvr in a system which may be composed of multiple xmtr/rcvrs.
     //! See GetIndex/SetIndex for more information.
    size_t                           mIndex;

    //! Array used to keep track of which explicitly declared patterns were loaded in the
    //! mPatternTables array
    bool                             mUsedExplicitPolarization[EM_Types::cPOL_COUNT];

    bool                             mDebugEnabled;

    bool                             mCheckMasking;      //!< true if horizon masking enabled.
    bool                             mExplicitBandwidth; //!< true if explicit 'bandwidth' specified

    vector3 position;//经纬高
    vector3 velocityWCS;//速度
    vector3 positionWCS;//世界坐标系下的位置

    private:

    //! If true, the object will accept 'attenuation_model' and 'propagation_model' inputs.
    //! The default is true for transmitters and false for receivers. Some receivers will set
    //! this to true because the signal source is not a WsfEM_Xmtr.
    bool                             mAttenuationInputEnabled;
    bool                             mPropagationInputEnabled;


};

//calculate the antenna gain