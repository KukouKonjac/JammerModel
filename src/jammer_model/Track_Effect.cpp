#include "Track_Effect.h"

Track_Effect::Track_Effect() {
	requiered_j_to_s=3;
	range_error=10;
	azimuth_error=1;
	elevation_error=1;
	velocity_error=10;

	drop_time=10;
	delay_time=10;

	drop_time_table = { {0,15},{2,10},{4,10} };
	delay_time_table = { {0,15},{2,10},{4,10} };

}

void Track_Effect::update_Track_Error(double r_j2s,double range_err,double azimuth_err,double elevation_err,double velocity_err) {
	requiered_j_to_s=r_j2s;
	range_error=range_err;
	azimuth_error=azimuth_err;
	elevation_error=elevation_err;
	velocity_error=velocity_err;
}