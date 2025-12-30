#include "Radius_Effect.h"

Radius_Effect::Radius_Effect()
{
	mRaadiusLimitMask = 0;
	mCurrentJRL_Type = cJRL_NONE;
	mRadiusFactorMap={ {cJRL_NONE, 1.0}, 
		{cJRL_INSIDE, 0.8}, 
		{cJRL_OUTSIDE, 1.2},
		{cJRL_BOTH, 1.0}, 
		{cJRL_EQUAL, 1.0} };
}

double Radius_Effect::GetRadiusFactor(RadiusLimitType aType) const
{
	auto it = mRadiusFactorMap.find(aType);
	if (it != mRadiusFactorMap.end())
	{
		return it->second;
	}
	return 1.0;
}

void Radius_Effect::SetRadiusFactor(RadiusLimitType aType, double aValue)
{
	auto it = mRadiusFactorMap.find(aType);
	if (it != mRadiusFactorMap.end())
	{
		it->second = aValue;
	}
}

void Radius_Effect::UpdateEffect(const Trans& aTrans, const Recei& aRecei, Target& aTarget)
{
	double jammerDistance, tagetDistance;
	vector3 mtransPos = aTrans.position;
	vector3 mreceiPos = aRecei.position;
	vector3 mtargetPos = { aTarget.mEntityOutputInfo.entity_motion_state.PositionInfo.longitude,aTarget.mEntityOutputInfo.entity_motion_state.PositionInfo.latitude,aTarget.mEntityOutputInfo.entity_motion_state.PositionInfo.altitude };
	mtransPos *= UTMath::cRAD_PER_DEG;
	mreceiPos *= UTMath::cRAD_PER_DEG;
	mtargetPos *= UTMath::cRAD_PER_DEG;

	LCoord aSrcLCoord(mtransPos.x, mtransPos.y, mtransPos.z);
	LCoord aDesLCoord(mreceiPos.x, mreceiPos.y, mreceiPos.z);
	jammerDistance = ComputeDist::CC(aSrcLCoord, aDesLCoord);

	aDesLCoord = { mtargetPos.x, mtargetPos.y, mtargetPos.z };
	tagetDistance = ComputeDist::CC(aSrcLCoord, aDesLCoord);

	if (mRaadiusLimitMask == 0)
	{
		return;
	}
	if (tagetDistance < jammerDistance) {
		mCurrentJRL_Type = cJRL_INSIDE;
	}
	else if(tagetDistance < jammerDistance){
		mCurrentJRL_Type = cJRL_OUTSIDE;
	}
	else {
		mCurrentJRL_Type = cJRL_BOTH;
	}
}

void Radius_Effect::ApplyEffect(EW_Effect& aEW_Effect, const Trans& aTrans, const Recei& aRecei, Target& aTarget)
{
	UpdateEffect(aTrans, aRecei, aTarget);
	double factor = GetRadiusFactor(mCurrentJRL_Type);
	aEW_Effect.mEW_JammingEffect.mRadiusFactor= factor;
}