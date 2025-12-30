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
class Track_Effect
{
	Track_Effect();
	~Track_Effect()=default;

	double requiered_j_to_s;
	double range_error;
	double azimuth_error;
	double elevation_error;
	double velocity_error;

	double drop_time;
	double delay_time;
	void update_Track_Error(double r_j2s,double range_err,double azimuth_err,double elevation_err,double velocity_err);


	std::map<double, double >drop_time_table; //J_2_S (db) time (sec)
	std::map<double, double >delay_time_table;
	

	void UpdateEffect(const Trans& aTrans, const Recei& aRecei, Target& aTarget);
	void ApplyEffect(EW_Effect& aEW_Effect, Trans& aTrans, Recei& aRecei, Target& aTarget, EM_Interaction& aEM_Interaction);

};
