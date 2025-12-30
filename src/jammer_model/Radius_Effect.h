#pragma once
#include <map>
#include "Trans.h"
#include "Receiver.h"
#include "EM_Interaction.h"
#include "Coord.h"
#include "EW_Effect.h"
class Radius_Effect
{
public:
	enum RadiusLimitType
	{
		cJRL_NONE = 0, //!< No target jammer range limitations defined.
		cJRL_INSIDE = 1, //!< Limitation for target range INSIDE jammer range wrt receiver.
		cJRL_OUTSIDE = 2, //!< Limitation for target range OUTSIDE jammer range wrt receiver.
		cJRL_BOTH = 3, //!< Limitation for target range INSIDE & OUTSIDE jammer range wrt to receiver.
		cJRL_EQUAL = 4  //!< Limitation for target range EQUAL to jammer range wrt receiver.
	};
	using RadiusTypeToValueMap = std::map<RadiusLimitType, double>;
	Radius_Effect();
	~Radius_Effect()=default;
	double GetRadiusFactor(RadiusLimitType aType) const;
	void SetRadiusFactor(RadiusLimitType aType, double aValue);

	void UpdateEffect(const Trans& aTrans,const Recei& aRecei,Target& aTarget);
	void ApplyEffect(EW_Effect& aEW_Effect, const Trans& aTrans, const Recei& aRecei, Target& aTarget);

	int mRaadiusLimitMask;
	RadiusTypeToValueMap mRadiusFactorMap;
	RadiusLimitType mCurrentJRL_Type;

};

