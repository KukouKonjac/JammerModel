#pragma once
#include "Trans.h"
#include "Receiver.h"
#include "EM_Interaction.h"
#include "Coord.h"
#include "EW_Effect.h"
class Pulse_Effect
{
	public:
	struct pulseData{
	double Ppeak;
	double DC;
	double fre;
	double Lx;
	double Axr;
	double lamda;
	double Fmax;
	double Fmin;
	};
	Pulse_Effect();
	~Pulse_Effect()=default;
	pulseData mPulseData;
	void UpdateEffect(const Trans& aTrans, const Recei& aRecei, Target& aTarget);
	void ApplyEffect(EW_Effect& aEW_Effect, Trans& aTrans, Recei& aRecei, Target& aTarget);

};

