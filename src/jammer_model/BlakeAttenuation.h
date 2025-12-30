#pragma once
#include <cmath>
#include <vector>

#include "UTMath.h"

class BlakeAttenuation
{

	public:
	// 大气参数（默认使用国际标准大气）
	double temperature_;      // 温度(K) 默认15℃
	double pressure_;         // 气压(hPa)
	double waterVaporDensity_;// 水汽密度(g/m³)
	double elevationAngle_;   // 仰角(度) 默认水平传播

	BlakeAttenuation(double temp = 288.15,
		double press = 1013.25,
		double rh = 50.0,
		double elev = 0.0)
		: temperature_(temp), pressure_(press), elevationAngle_(elev)
	{
		double es = 6.112 * exp(17.67 * (temp - 273.15) / (temp - 273.15 + 243.5));
		waterVaporDensity_ = (rh / 100.0) * es * 216.7 / (temp);
	};

	~BlakeAttenuation() = default;
	//表格插值
	double ComputeAttenuationFactorP(double aRange, double aElevation, double aAltitude, double aFrequency);//m deg m GHz //输出是线性因子，若要dB可以加上10log
	double Calculate2WayAttenuation(double aRange, double aElevation, double aFrequency);//m deg m GHz

	void SearchForValue(double aVal, double aTable[], int aLength, int& aLowIndex, double& aFrac);

	//Blake 模型解算
	void setAtmosphericParams(double temp, double press, double rh);
	double oxygenAttenuation(double freq_GHz);
	double waterVaporAttenuation(double freq_GHz);
	double calculateAttenuation(double distance_m, double el, double freq_GHz); //m deg GHz //输出dB






	double sElevations[6] = { 0.0, 0.5, 1.0, 2.0, 5.0, 10.0 };;
	double sFrequencies[7] = { 0.1e9, 0.2e9, 0.3e9, 0.6e9, 1.0e9, 3.0e9, 10.0e9 };
	double sACoefTable[7][6] = { {.2739, .1881, .1605, .1031, .07371, .04119},
													{.6848, .5533, .4282, .3193, .2158, .1017},
													{1.199, .9917, .7498, .5186, .3029, .1522},
													{2.210, 1.830, 1.314, .9499, .4724, .2512},
													{2.758, 2.177, 1.798, 1.168, .5732, .3007},
													{3.484, 2.592, 1.964, 1.345, .6478, .3408},
													{4.935, 3.450, 2.601, 1.718, .9130, .4420} };;
	double sBCoefTable[7][6] = { {.008648, .008644, .01106, .01723, .02313, .04076},
													{.008648, .008644, .01104, .01374, .02213, .04886},
													{.006837, .008795, .01110, .01474, .03116, .05360},
													{.008499, .009737, .01221, .01623, .03677, .07204},
													{.01030, .01223, .01163, .01831, .03927, .08056},
													{.009745, .01225, .01455, .02055, .04500, .08280},
													{.00999, .01340, .01620, .02240, .03750, .08470} };



};

