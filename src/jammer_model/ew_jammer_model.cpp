#include <iostream>
#include <cmath>
#include <algorithm>

#include "ew_jammer_model.h"
#include "UTMath.h"
#include "Trans.h"
#include "receiver.h"
#include "DataStructure.hpp"
#include "EM_Types.hpp"
#include "radarSignature.h"
using namespace std;



double ew_jammer_model::calculateJammerPower(Trans& aXmtr, Recei& aRcvr) {
    mEM_Interaction.BeginOneWayInteraction(&aXmtr, &aRcvr);
    return mEM_Interaction.ComputeRF_OneWayPower();

}




bool ew_jammer_model::Attemp2Detect(Target& aTarget, Trans& aXmtr, Recei& aRcvr) {
    bool detected = false;
    if (aTarget.isMasking) return false;

    mEM_Interaction.BeginTwoWayInteraction(&aXmtr, &aRcvr, &aTarget);
    mEM_Interaction.ComputeRF_TwoWayPower(aTarget.mRadarSignature.GetSignatureValue(aTarget.mRadarSignature.mSignatureType,aTarget.EntityTypee,mRCSTablename,az,el,az,el));
    mEM_Interaction.mRcvdPower *= mIntegrationGain;
    mRecei.UpdateNoisePower(mRecei.mBandwidth);
    mEM_Interaction.mSignalToNoise = mRecei.ComputeSignalToNoise(mEM_Interaction.mRcvdPower, mEM_Interaction.mClutterPower);

    SNR1= 10* log10(mEM_Interaction.mSignalToNoise);
    //test detector
    SNR1 = 10;
    if(isUseBinaryDetector){
		if(SNR1>mDetectionThreshold){
			detected = true;
		}
	}
    else if(isUseSwerlingDetector)
    {
        SwerlingDetector mSwerlingDetector(pfa,mNumOfPulsesIntergrated,mPdRequried,isUseSwerlingTable);
        double detection_probability = mSwerlingDetector.ComputeProbability(SNR1);
        if(detection_probability>=mPdRequried){
			detected = true;
		}
    }
    return detected;
}

vector<detectResults> ew_jammer_model::AttempToDetect(vector<Target>& aTargets, Trans& aXmtr, Recei& aRcvr) {
    vector<detectResults> aResults;
    for (auto& target : aTargets) {
        detectResults result;
        result.entityInfo = target.mEntityOutputInfo;
        result.id = target.mEntityOutputInfo.entity_id;
        result.side = target.mEntityOutputInfo.entity_force_side;

        result.detected = Attemp2Detect(target, aXmtr, aRcvr);
        result.distance = mEM_Interaction.mTransToTgt.mRange;
        result.SNR = SNR1;
        result.entityTypee = target.EntityTypee;
        aResults.push_back(result);
    }

    return aResults;
}

