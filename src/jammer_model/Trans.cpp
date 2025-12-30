#include "Trans.h"

//Trans::Trans() :
//    DC(1),
//    internalLoss(1),
//    peakP(2000),
//    mFunction(cXF_SENSOR),
//    XmtrRcvr(),
//    mPulseCompressionRatio(1.0),
//    mPulseRepetitionFrequencies(),
//    mPulseRepetitionIntervals(),
//    mPulseWidth(0.0),
//    mDutyCycle(1.0),
//    aTransmissionEndTime(-1.0) {}


Trans::Trans(XmtrFunction   aFunction,
    myAntenna* aAntennaPtr /* = 0 */,
    FrequencyList afrequencyList)
    : XmtrRcvr(),
    DC(1),
    internalLoss(1),
    peakP(2000),
    mPowerList(),
    mPulseCompressionRatio(1.0),
    mPulseRepetitionFrequencies(),
    mPulseRepetitionIntervals(),
    mPulseWidth(0.0),
    mDutyCycle(1.0),
    aTransmissionEndTime(-1.0),
    mFrequencyList(afrequencyList),
    mFunction(aFunction),
    mCurrentAltFreqId(0),
    mExplicitFrequencyList(false),
    mUseDefaultFrequency(false),
    mAllowZeroFrequencyInput(false)
{

    // Set to 4/3 earth
    SetEarthRadiusMultiplier(4.0 / 3.0);
}



double Trans::ComputeTransPower(double EBS_AZ, double EBS_El, double tgtAz, double tgtEl, double aFrequency) {
    //double transPower;
    double freq= aFrequency<0 ? mFrequency : aFrequency;
    double antennaGain = mAntennaPattern.GetGain(tgtAz- EBS_AZ, tgtEl- EBS_El)*2.6e-7;
    //to do ¸ù¾Ýfrequency¼ÆËãpeakP
    double powerDensity= peakP * mDutyCycle /mInternalLoss * antennaGain;
    return powerDensity;
}


std::pair<double, double> Trans::GetAlternateFrequency(double aFrequency) {
	if (mFrequencyList.empty())
	{
		return make_pair(0.0, 0.0);
	}
    else
    {
        if (mFrequencyList.find(aFrequency) != mFrequencyList.end()) {
            return make_pair(aFrequency, mFrequencyList[aFrequency]);
        }
        else {
            return make_pair(0.0, 0.0);
        }
        
    }
    return make_pair(0.0, 0.0);
}
