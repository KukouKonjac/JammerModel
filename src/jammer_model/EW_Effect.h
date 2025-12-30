#pragma once
#include "common_struct.h"
class EW_Effect :public CSParamBase
{
    public:
    class EW_Error
    {
        public:
        void Reset();

        double mAzimuth{ 0.0 };
        double mElevation{ 0.0 };
        double mRange{ 0.0 };
        double mVelocity{ 0.0 };
        double mBitErrorRate{ 0.0 };
    };

    class EW_JammingEffect
    {
        public:
        void Reset();
        void Zeroize();

        double mBlanking{ 1.0 };
        double mCancelation{ 1.0 };
        double mModulationGain{ 1.0 };
        double mJammingPowerGain{ 1.0 };
        double mJtoXGain{ 1.0 };
        int    mProtectTarget{ -1 }; // -1=undefined, 0=false, 1=true
        double mPulseSuppression{ 1.0 };
        double mRadiusFactor{ 1.0 };
        double mRepeaterFactor{ 1.0 };
        double mRPJ_Gain{ 1.0 };
    };


    class RepeaterData
    {
        public:
        void Reset();

        double mMinGain{ -1.0 };
        double mGain{ -1.0 };
        double mPeakGain{ -1.0 };
    };
    EW_Effect() = default;
    ~EW_Effect() = default;
    void Reset();
    EW_Error         mEW_Error;
    EW_JammingEffect mEW_JammingEffect;
    RepeaterData     mCurrentRepeaterData;

    virtual CSValueMap ToValueMap() override {
        CSValueMap value;
        value.emplace("mAzimuth", mEW_Error.mAzimuth);
        value.emplace("mElevation", mEW_Error.mElevation);
        value.emplace("mRange", mEW_Error.mRange);
        value.emplace("mVelocity", mEW_Error.mVelocity);
        value.emplace("mBitErrorRate", mEW_Error.mBitErrorRate);
        value.emplace("mBlanking", mEW_JammingEffect.mBlanking);
        value.emplace("mCancelation", mEW_JammingEffect.mCancelation);
        value.emplace("mModulationGain", mEW_JammingEffect.mModulationGain);
        value.emplace("mJammingPowerGain", mEW_JammingEffect.mJammingPowerGain);
        value.emplace("mJtoXGain", mEW_JammingEffect.mJtoXGain);
        value.emplace("mProtectTarget", mEW_JammingEffect.mProtectTarget);
        value.emplace("mPulseSuppression", mEW_JammingEffect.mPulseSuppression);
        value.emplace("mRadiusFactor", mEW_JammingEffect.mRadiusFactor);
        value.emplace("mRepeaterFactor", mEW_JammingEffect.mRepeaterFactor);
        value.emplace("mRPJ_Gain", mEW_JammingEffect.mRPJ_Gain);
        value.emplace("mRepeaterMinGain", mCurrentRepeaterData.mMinGain);
        value.emplace("mRepeaterGain", mCurrentRepeaterData.mGain);
        value.emplace("mRepeaterPeakGain", mCurrentRepeaterData.mPeakGain);
        return value;
    }
    virtual void FromValueMap(CSValueMap& value) override {
        for (auto& it : value) {
            if (it.first == "mAzimuth") mEW_Error.mAzimuth = std::any_cast<double>(it.second);
            else if (it.first == "mElevation") mEW_Error.mElevation = std::any_cast<double>(it.second);
            else if (it.first == "mRange") mEW_Error.mRange = std::any_cast<double>(it.second);
            else if (it.first == "mVelocity") mEW_Error.mVelocity = std::any_cast<double>(it.second);
            else if (it.first == "mBitErrorRate") mEW_Error.mBitErrorRate = std::any_cast<double>(it.second);
            else if (it.first == "mBlanking") mEW_JammingEffect.mBlanking = std::any_cast<double>(it.second);
            else if (it.first == "mCancelation") mEW_JammingEffect.mCancelation = std::any_cast<double>(it.second);
            else if (it.first == "mModulationGain") mEW_JammingEffect.mModulationGain = std::any_cast<double>(it.second);
            else if (it.first == "mJammingPowerGain") mEW_JammingEffect.mJammingPowerGain = std::any_cast<double>(it.second);
            else if (it.first == "mJtoXGain") mEW_JammingEffect.mJtoXGain = std::any_cast<double>(it.second);
            else if (it.first == "mProtectTarget") mEW_JammingEffect.mProtectTarget = std::any_cast<int>(it.second);
            else if (it.first == "mPulseSuppression") mEW_JammingEffect.mPulseSuppression = std::any_cast<double>(it.second);
            else if (it.first == "mRadiusFactor") mEW_JammingEffect.mRadiusFactor = std::any_cast<double>(it.second);
            else if (it.first == "mRepeaterFactor") mEW_JammingEffect.mRepeaterFactor = std::any_cast<double>(it.second);
            else if (it.first == "mRPJ_Gain") mEW_JammingEffect.mRPJ_Gain = std::any_cast<double>(it.second);
            else if (it.first == "mRepeaterMinGain") mCurrentRepeaterData.mMinGain = std::any_cast<double>(it.second);
            else if (it.first == "mRepeaterGain") mCurrentRepeaterData.mGain = std::any_cast<double>(it.second);
            else if (it.first == "mRepeaterPeakGain") mCurrentRepeaterData.mPeakGain = std::any_cast<double>(it.second);
        }
        return;
    }

};

