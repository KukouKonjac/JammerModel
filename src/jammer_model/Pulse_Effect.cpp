#include "Pulse_Effect.h"

Pulse_Effect::Pulse_Effect()
{
	mPulseData.Ppeak = 0;
	mPulseData.DC = 0;
	mPulseData.fre = 0;
	mPulseData.Lx = 0;
	mPulseData.Axr = 0;
	mPulseData.lamda = 0;
	mPulseData.Fmax = 0;
	mPulseData.Fmin = 0;
}
void Pulse_Effect::ApplyEffect(EW_Effect& aEW_Effect,Trans& aTrans,Recei& aRecei, Target& aTarget) {
	aTrans.peakP= mPulseData.Ppeak;
	aTrans.DC = mPulseData.DC;
	aTrans.mFrequency = mPulseData.fre;
	return;
}