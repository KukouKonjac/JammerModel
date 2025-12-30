#include "EM_Interaction.h"

 double EM_Interaction::ComputeAttenuationFactor(Geometry aGeometry)
{
	// Compute the attenuation factor
	// based on the geometry of the interaction
	 mGeometry = aGeometry;
	double attenuationFactor = 1.0;
	double aRange,aElvation, aAzimuth,aAltitude,aFrequency;
	aFrequency= mTrans->GetFrequency();
	GetRangeAzElAltitude(aRange,aAzimuth,aElvation,aAltitude);
	attenuationFactor = mBlakeAttenuation->ComputeAttenuationFactorP(aRange,aElvation,aAltitude,aFrequency);
	return attenuationFactor;
}

 void EM_Interaction::GetRangeAzElAltitude(vector3 aSrc, vector3 aDes, double& range, double& azimuth, double& elevation, double& altitude) {
	 
	 aSrc *= UTMath::cRAD_PER_DEG;
	 aDes *= UTMath::cRAD_PER_DEG;
	 CoordChange aCoordChange;
	 LCoord aSrcLCoord(aSrc.x,aSrc.y,aSrc.z);
	 LCoord aDesLCoord(aDes.x, aDes.y, aDes.z);
	 range = ComputeDist::CC(aSrcLCoord, aDesLCoord);
	 ECoord aSrcECoord(0,0,0);
	 ECoord aDesECoord;
	 aDesECoord = aCoordChange.L2E(aDesLCoord,aSrcLCoord);
	 double neDist = sqrt(aDesECoord.x* aDesECoord.x+aDesECoord.y*aDesECoord.y);
	 if (neDist < 0.1) {
		 if (aDesECoord.z < 0) {
			 elevation = -UTMath::cPI_OVER_2;
		 }
		 else{
			 elevation = UTMath::cPI_OVER_2;
		 }
	 }
	 else {
		 elevation = atan2(aDesECoord.z,neDist);
	 }
	 altitude = min(aSrc.z,aDes.z);
	 return;
 }

 void EM_Interaction::GetRangeAzElAltitude(double& range, double& azimuth, double& elevation, double &altitude) {
	 vector3 aSrc, aDes;
	 if (mGeometry == 0) {
		 aSrc = {mTrans->position.x,mTrans->position.y,mTrans->position.z};
		 aDes = { mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.longitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.latitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.altitude };
	 }
	 else if (mGeometry == 1) {
		 aSrc = { mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.longitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.latitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.altitude };
		 aDes = { mRecei->position.x,mRecei->position.y,mRecei->position.z };
	 }
	 else {
		 aSrc = { mTrans->position.x,mTrans->position.y,mTrans->position.z };
		 aDes = { mRecei->position.x,mRecei->position.y,mRecei->position.z };
	 }
	 GetRangeAzElAltitude(aSrc,aDes,range, azimuth , elevation,altitude);
	 return;
	 
 }



 void EM_Interaction::BeginOneWayInteraction(Trans* aTrans, Recei* aRecei) {
	 mTrans = aTrans;
	 mRecei = aRecei;
	 mTarget = nullptr;
	 mRcvrNoisePower = aRecei->GetNoisePower();
	 mDetectionThreshold = aRecei->GetDetectionThreshold();
	 myAntenna* aTransAntenna = aTrans->GetAntenna();
	 myAntenna* aReceiAntenna = aRecei->GetAntenna();

	 mTransLoc.mPos = { mTrans->position };
	 mTransLoc.mLat = mTrans->position.x;
	 mTransLoc.mLon = mTrans->position.y;
	 mTransLoc.mAlt = mTrans->position.z;
	 mReceiLoc.mPos = { mRecei->position };
	 mReceiLoc.mLat = mRecei->position.x;
	 mReceiLoc.mLon = mRecei->position.y;
	 mReceiLoc.mAlt = mRecei->position.z;

	 vector3 aSrc, aDes;
	 aSrc = { mTrans->position.x,mTrans->position.y,mTrans->position.z };
	 aDes = { mRecei->position.x,mRecei->position.y,mRecei->position.z };
	 aSrc *= UTMath::cRAD_PER_DEG;
	 aDes *= UTMath::cRAD_PER_DEG;
	 CoordChange aCoordChange;
	 LCoord aSrcLCoord(aSrc.x, aSrc.y, aSrc.z);
	 LCoord aDesLCoord(aDes.x, aDes.y, aDes.z);
	 double  range = ComputeDist::CC(aSrcLCoord, aDesLCoord);
	 mTransToRecei.mRange = range;
	 ECoord aSrcECoord(0, 0, 0);
	 ECoord aDesECoord;
	 aDesECoord = aCoordChange.L2E(aDesLCoord, aSrcLCoord);
	 mTransToRecei.mRelPos = { aDesECoord.x,aDesECoord.y,aDesECoord.z };
	 double neDist = sqrt(aDesECoord.x * aDesECoord.x + aDesECoord.y * aDesECoord.y);
	 if (neDist < 0.1) {
		 if (aDesECoord.z < 0) {
			 mTransToRecei.mEl = -UTMath::cPI_OVER_2;
		 }
		 else {
			 mTransToRecei.mEl = UTMath::cPI_OVER_2;
		 }
	 }
	 else {
		 mTransToRecei.mEl = atan(aDesECoord.z / neDist);
	 }
	 //与正北夹角
	 mTransToRecei.mAz = atan2(-aDesECoord.x, aDesECoord.y);
	 if (mTransToRecei.mAz < 0) {
		 mTransToRecei.mAz = -mTransToTgt.mAz;
	 }
	 else {
		 mTransToRecei.mAz = 2 * UTMath::cPI - mTransToTgt.mAz;
	 }

 }
 //单站雷达
 void EM_Interaction::BeginTwoWayInteraction(Trans* aTrans, Recei* aRecei, Target* aTarget) {
	 mTrans = aTrans;
	 mRecei = aRecei;
	 mTarget = aTarget;
	 mRcvrNoisePower = aRecei->GetNoisePower();
	 mDetectionThreshold = aRecei->GetDetectionThreshold();
	 myAntenna* aTransAntenna = aTrans->GetAntenna();
	 myAntenna* aReceiAntenna = aRecei->GetAntenna();
	 //mBlakeAttenuation
	 

	 //更新和计算各种角度和位置相对量
	 mTransLoc.mPos = { mTrans->position };
	 mTransLoc.mLat = mTrans->position.x;
	 mTransLoc.mLon = mTrans->position.y;
	 mTransLoc.mAlt = mTrans->position.z;
	 mReceiLoc=mTransLoc;
	 mTargetLoc.mPos = { mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.longitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.latitude,mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.altitude };
	 mTargetLoc.mLat = mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.longitude;
	 mTargetLoc.mLon = mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.latitude;
	 mTargetLoc.mAlt = mTarget->mEntityOutputInfo.entity_motion_state.PositionInfo.altitude;

	 vector3 aSrc, aDes;
	 aSrc = { mTrans->position.x,mTrans->position.y,mTrans->position.z };
	 aDes = mTargetLoc.mPos;
	 aSrc *= UTMath::cRAD_PER_DEG;
	 aDes *= UTMath::cRAD_PER_DEG;
	 CoordChange aCoordChange;
	 LCoord aSrcLCoord(aSrc.x, aSrc.y, aSrc.z);
	 LCoord aDesLCoord(aDes.x, aDes.y, aDes.z);
	 double  range = ComputeDist::CC(aSrcLCoord, aDesLCoord);
	 mTransToTgt.mRange = range;
	 ECoord aSrcECoord(0, 0, 0);
	 ECoord aDesECoord;
	 aDesECoord = aCoordChange.L2E(aDesLCoord, aSrcLCoord);
	 mTransToTgt.mRelPos={aDesECoord.x,aDesECoord.y,aDesECoord.z};
	 double neDist = sqrt(aDesECoord.x * aDesECoord.x + aDesECoord.y * aDesECoord.y);
	 if (neDist < 0.1) {
		 if (aDesECoord.z < 0) {
			 mTransToTgt.mEl= -UTMath::cPI_OVER_2;
		 }
		 else {
			 mTransToTgt.mEl = UTMath::cPI_OVER_2;
		 }
	 }
	 else {
		 mTransToTgt.mEl = atan(aDesECoord.z/neDist);
	 }
	 //与正北夹角
	mTransToTgt.mAz = atan2(-aDesECoord.x, aDesECoord.y);
		if (mTransToTgt.mAz < 0) {
			mTransToTgt.mAz=-mTransToTgt.mAz;
	}
		else {
		mTransToTgt.mAz = 2 * UTMath::cPI - mTransToTgt.mAz;
	}
	 mTgtToRecei.mRange = range;
	 mTgtToRecei.mRelPos = { -aDesECoord.x,-aDesECoord.y,-aDesECoord.z };
	 mTgtToRecei.mAz = mTransToTgt.mAz + UTMath::cPI;
	 if (mTgtToRecei.mAz > UTMath::cPI) {
		 mTgtToRecei.mAz -= 2 * UTMath::cPI;
	 }
	 mTgtToRecei.mEl = -mTransToTgt.mEl;

	 ComputeRadarSigAzEl();


	 mBistatic = false; //单站雷达
	 if (!mBistatic) {
		 
	 }
	 else {

	 }
}


 //干扰机和雷达之间的相互作用
 double EM_Interaction::ComputeRF_OneWayPower() {
	 ComputeRF_TransmittedPower();
	 double transRange = std::max(mTransToRecei.mRange, 1.0);

	 double transAtten = ComputeAttenuationFactor(cXMTR_TO_RCVR);
	 mAbsorptionFactor = transAtten;
	 double p_density_at_rcvr = mXmtdPower * transAtten / (UTMath::cFOUR_PI * transRange * transRange);
	 ComputeRF_ReceivedPower(p_density_at_rcvr);
	 mRcvdPower *= mPropagationFactor;
	 mRcvdPower *= mMaskingFactor;
	 return mRcvdPower;
 }

 void EM_Interaction::ComputeMaskingFactor() {
	 mMaskingFactor = 1.0;
	 return;
 }

 void EM_Interaction::ComputeRadarSigAzEl() {
	vector3 TgtVel = { mTarget->mEntityOutputInfo.entity_motion_state.ECEFVelocity.vx,mTarget->mEntityOutputInfo.entity_motion_state.ECEFVelocity.vy,mTarget->mEntityOutputInfo.entity_motion_state.ECEFVelocity.vz };
	double a = mTransToTgt.mRelPos.x * TgtVel.x + mTransToTgt.mRelPos.y * TgtVel.y;
	double b = sqrt(mTransToTgt.mRelPos.x * mTransToTgt.mRelPos.x + mTransToTgt.mRelPos.y * mTransToTgt.mRelPos.y)*sqrt(TgtVel.x * TgtVel.x + TgtVel.y * TgtVel.y);
	mRadarSigAz=acos(a/b);
	mRadarSigAz = UTMath::cPI_OVER_2 - mRadarSigAz;

	mRadarSigEl= UTMath::cPI_OVER_2 - mTransToTgt.mEl;
	return;
 }
 double EM_Interaction::ComputeRF_TwoWayPower(double aCrossSection) {
	 ComputeRF_TransmittedPower();
	// mRcvdPower = mXmtdPower;
	 double transRange = std::max(mTransToTgt.mRange, 1.0);
	 double receiRange = transRange;

	 double transAtten = ComputeAttenuationFactor(cXMTR_TO_TARGET);
	 double receiAtten = transAtten;

	 mAbsorptionFactor = transAtten * receiAtten;

	 double p_density_at_tgt = mXmtdPower * transAtten / (UTMath::cFOUR_PI * transRange * transRange);
	 mPowerDensityAtTarget = p_density_at_tgt;
	 double p_reflected = p_density_at_tgt * aCrossSection;

	 double p_density_at_rcvr = p_reflected * receiAtten / (UTMath::cFOUR_PI * receiRange * receiRange);

	 ComputeRF_ReceivedPower(p_density_at_rcvr);

	 mRcvdPower *= mPropagationFactor;//F40
	 // Polarization effects are not applied because we don't know how the signal polarization changes when
	// reflected by the target.

	// Bandwidth effects are not applied because we are assuming in a two way interaction that there is a matched

	 mRcvdPower *= mMaskingFactor;
	 return mRcvdPower;
 }

 double EM_Interaction::ComputeRF_ReceivedPower(double aPowerDensity) {
	 mRcvdPower = mRecei->ComputeReceivedPower(mTgtToRecei.mAz,mTgtToRecei.mEl, mTgtToRecei.mAz,  mTgtToRecei.mEl, aPowerDensity,mTrans->GetPolarization(),mTrans->GetFrequency());
	 return mRcvdPower;
 }

 double EM_Interaction::ComputeRF_TransmittedPower() {
	 double fre = mRecei->GetFrequency();
	 mXmtdPower = mTrans->ComputeTransPower(mTransToTgt.mAz,mTransToTgt.mEl, mTransToTgt.mAz, mTransToTgt.mEl, fre);
	 return mXmtdPower;
 }