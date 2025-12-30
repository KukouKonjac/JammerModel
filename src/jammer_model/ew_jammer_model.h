#pragma once

#include <memory>
#include <vector>

#include "Datastructure.hpp"
#include "Trans.h"
#include "Receiver.h"
#include "Antenna.h"
#include "BinaryDetector.h"
#include "SwerlingDetector.h"
#include "radarSignature.h"
#include "EM_Interaction.h"
#include "EW_Effect.h"

class ew_jammer_model
{
    public:
    ew_jammer_model() = default;
    ~ew_jammer_model() = default;

    void InitEWModel(const vector<Target>& aTargets, const Trans& aTrans, const Recei& aRcvr,
						const myAntenna& aAntenna, const myAntenna& aVictimAntenna,
						const antennaPattern& aAntennaPattern, const antennaPattern& aVictimAntennaPattern,
						double aDetectionThreshold, double aDistance, double aNumOfPulsesIntergrated,
						double aPulseSuppression, string RCSTableName, double clutterPower = 1e-18,
						bool isUseClutterTable = false, double NF = 0.0, bool isUseBinaryDetector = false,
						double SNRThreshold = 0.0, bool isUseSwerlingDetector = false, double pfa = 0.0,
						bool isUseSwerlingTable = false, double pdRequired = 0.9);

    bool Attemp2Detect(Target& aTarget, Trans& aXmtr, Recei& aRcvr);
    vector<detectResults> AttempToDetect(vector<Target>& aTargets, Trans& aXmtr, Recei& aRcvr);

    double calculateJammerPower(Trans& aXmtr, Recei& aRcvr);

    vector<Target> mTargets;
    myAntenna mAntenna;
    myAntenna mVictimAntenna;
    antennaPattern mAntennaPattern;
    antennaPattern mVictimAntennaPattern;
    double mDetectionThreshold;
    vector3 mPosInfo;
    Trans mTrans;
    double mdistance;
    Recei mRecei;
    double mNumOfPulsesIntergrated;
    double mIntegrationGain = 1e7;
    double mPulseSuppression;
    string mRCSTablename;
    double mClutterPower = 1e-18;
    bool isUseClutterTable = false;
    double NF;
    bool isUseBinaryDetector;
    double SNRThreshold;
    bool isUseSwerlingDetector;
    double pfa;
    bool isUseSwerlingTable;
    double mPdRequried;
    double hits_to_establish_track_m;
    double hits_to_establish_track_n;
    string RCSTableName;



    double mPRF;
    double mPulseWidth;



    double SNR1;
    double mRcvrNoisePower;
    double mTgtToRcvrDist;
    double mTransToTgtDist;
    vector3 mTgtToRcvr;
    vector3 mTransToTgt;
    vector3 mRadarAngleV;
    vector<detectResults> mResults;

    EW_Effect mEW_Effect;

    double el;
    double az;
    

    EM_Interaction mEM_Interaction;

};