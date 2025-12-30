#include "Repeater_Effect.h"

Repeater_Effect::Repeater_Effect() {
	mGainControlType = cMG_NONE;
	mGain = 1.0;
	minGain = 1.0;
	maxGain = 1.0;
}


double Repeater_Effect::computeRepeatorNoise(EW_Effect& aEW_Effect, const Trans& aTrans, const Recei& aRecei) {
	// 计算转发器噪声
	double noise = 0.0;
	//干扰信号在大气中的单向传播方程

	BlakeAttenuation mBlakeAttenuation;
	double mAttenuation = mBlakeAttenuation.calculateAttenuation();
	double attenuationF =

		noise = p_peak * DC * mGain / Lx;
	return noise;
}