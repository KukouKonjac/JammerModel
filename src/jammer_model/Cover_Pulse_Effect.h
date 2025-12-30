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
class Cover_Pulse_Effect
{

	public:
	Cover_Pulse_Effect();
	~Cover_Pulse_Effect()=default;

	void UpdateEffect(const Trans& aTrans, const Recei& aRecei, Target& aTarget);
	void ApplyEffect(EW_Effect& aEW_Effect, Trans& aTrans, Recei& aRecei, Target& aTarget, EM_Interaction& aEM_Interaction);

	double probability_of_cover_pulse;
	double requiered_j_to_s;
};

