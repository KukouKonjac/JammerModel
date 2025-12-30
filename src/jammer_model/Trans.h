#pragma once

#include <map>
#include <vector>

#include "EM_Types.hpp"
#include "XmtrRcvr.h"
//#include "ComponentRoles.hpp"
#include "receiver.h"


class Trans :public XmtrRcvr {
    public:
    //! @name Definitions to support the component list on the transmitter.
    //@{
    //! Even though this isn't a component, it must have a role in order to use component factories.
    //using ComponentList = WsfComponentListT<TransComponent>;
    //! Type definition for the frequency dependent power
    using PowerList = std::vector< std::pair<double, double> >;
    using FrequencyList = std::map<double, double>;

    //! XmtrFunction defines the intended purpose of the transmitter.
    enum XmtrFunction
    {
        cXF_UNDEFINED,                //!< Undefined
        cXF_COMM,                     //!< Communications
        cXF_SENSOR,                   //!< Sensing
        cXF_INTERFERER                //!< Interfering system
    };

    double peakP;
    double DC;
    double internalLoss;
	Trans() = default;
	~Trans() = default;
    Trans(XmtrFunction   aFunction, myAntenna* aAntennaPtr, FrequencyList afrequencyList);
    pair<double, double> GetAlternateFrequency(double aFrequency);

    PowerList GetPowerList() const { return mPowerList; }
    void SetPowerList(const PowerList& aPowerList) { mPowerList = aPowerList; }
    FrequencyList GetFrequencyList() const { return mFrequencyList; }
    void SetFrequencyList(const FrequencyList& aFrequencyList) { mFrequencyList = aFrequencyList; }
    double GetPulseCompressionRatio(){return mPulseCompressionRatio;}
    void SetPulseCompressionRatio(double aPulseCompressionRatio){mPulseCompressionRatio = aPulseCompressionRatio;}
    double GetPulseWidth() const { return mPulseWidth; }
    void SetPulseWidth(double aPulseWidth) { mPulseWidth = aPulseWidth; }
    double GetDutyCycle() const { return mDutyCycle; }
    void SetDutyCycle(double aDutyCycle) { mDutyCycle = aDutyCycle; }
    double GetTransmissionEndTime() const { return aTransmissionEndTime; }
    void SetTransmissionEndTime(double aTransmissionEndTime) { aTransmissionEndTime = aTransmissionEndTime; }
    XmtrFunction GetFunction() const { return mFunction; }
    void SetFunction(XmtrFunction aFunction) { mFunction = aFunction; }
    unsigned int GetCurrentAltFreqId() const { return mCurrentAltFreqId; }
    void SetCurrentAltFreqId(unsigned int aCurrentAltFreqId) { mCurrentAltFreqId = aCurrentAltFreqId; }
    bool GetExplicitFrequencyList() const { return mExplicitFrequencyList; }
    void SetExplicitFrequencyList(bool aExplicitFrequencyList) { mExplicitFrequencyList = aExplicitFrequencyList; }
    bool GetUseDefaultFrequency() const { return mUseDefaultFrequency; }
    void SetUseDefaultFrequency(bool aUseDefaultFrequency) { mUseDefaultFrequency = aUseDefaultFrequency; }
    bool GetAllowZeroFrequencyInput() const { return mAllowZeroFrequencyInput; }
    void SetAllowZeroFrequencyInput(bool aAllowZeroFrequencyInput) { mAllowZeroFrequencyInput = aAllowZeroFrequencyInput; }

    /*Trans(const XmtrRcvr& aSrc,
               myAntenna*    aAntennaPtr = nullptr);

    ~Trans() override;*/
    double ComputeTransPower(double EBS_AZ, double EBS_El ,double tgtAz, double tgtEl,double aFrequency);
    //! Required to display error messages in WsfComponentFactoryList.
    std::string GetName() const { return "transmitter"; };

    //! @name Component list methods.
    //!@{
   // ComponentList& GetComponents()                              { return mComponents; }
    //const ComponentList& GetComponents() const                  { return mComponents; }
    //@}






    //! List of the alternate frequencies sorted by Id for preference order.
    //FrequencyList                    mAlternateFrequencyList;

    PowerList                        mPowerList;
    FrequencyList					 mFrequencyList;
    double                           mPulseCompressionRatio;
    double              mPulseRepetitionFrequencies;   //! 1-based indexing, 0 index is the average PRF
    double              mPulseRepetitionIntervals;     //! 1-based indexing, 0 index is the average PRI
    double                           mPulseWidth;
    double                           mDutyCycle;

    //! The simulation time when the current transmission will complete.
    //! (used by RF comm devices to indicate when the current transmission will end).
    double                           aTransmissionEndTime;

    //using Listeners = std::vector<Recei*>;
    //! The list of receivers that want to be informed when this transmitter emits.
    //Listeners                        mListeners;
    //! The list of receivers that want to be informed when this transmitter changes parameters.
    //Listeners                        mChangeListeners;

    XmtrFunction                     mFunction;

    //! The current frequency Id that is being used.
    unsigned int                     mCurrentAltFreqId;
    myAntenna mAntenna;
    antennaPattern mAntennaPattern;

    //! Check as to whether a 'frequency_channel' or 'frequency_list...'
    //! was input for the frequency as opposed to a 'alternate_frequency' inputs.
    bool                             mExplicitFrequencyList;

    //! If set the transmitter will use the 'frequency' input or first frequency
    // in the frequency list and ignore the alternate list.
    bool                             mUseDefaultFrequency;

    bool                             mAllowZeroFrequencyInput;


};
