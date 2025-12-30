#pragma once
#include <cfloat>
#include <iosfwd>
#include <map>
#include <vector>
#include "Trans.h"
#include "Receiver.h"
#include "EM_Interaction.h"
#include "Coord.h"
#include "EW_Effect.h"

//转发式干扰机
class Repeater_Effect
{
public:

enum GainControlType
{
    cMG_NONE = 1,
    cMG_DESIRED_RCS = cMG_NONE << 1,
    cMG_MIN_J_TO_N = cMG_NONE << 2,
    cMG_MIN_J_TO_S = cMG_NONE << 3,
    cMG_MIN_DETECT = cMG_NONE << 4,
    cMG_MASKING = cMG_NONE << 5
};
    Repeater_Effect();
    ~Repeater_Effect() = default;

    //void UpdateEffect(const Trans& aTrans, const Recei& aRecei, Target& aTarget);
    //void ApplyEffect(EW_Effect& aEW_Effect, Trans& aTrans, Recei& aRecei, Target& aTarget,EM_Interaction& aEM_Interaction);
    //
    double computeRepeatorNoise(EW_Effect& aEW_Effect, const Trans& aTrans, const Recei& aRecei);

    GainControlType mGainControlType;
    double mGain;

    double minGain;
    double maxGain;


    double p_peak;
    double DC;
    double mGain;
    double Lx;//线路损耗
    double Ftd;//转发时延


};

