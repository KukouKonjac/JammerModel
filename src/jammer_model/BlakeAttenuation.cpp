#include "BlakeAttenuation.h"
#include <iostream>

#include "UTMath.h"


double BlakeAttenuation::ComputeAttenuationFactorP(double aRange, double aElevation, double aAltitude, double aFrequency)
{
    return sqrt(Calculate2WayAttenuation(aRange, aElevation, aFrequency));
}

double BlakeAttenuation::Calculate2WayAttenuation(double aRange, double aElevation, double aFrequency)
{
    double frequency;
    double elevation;
    double freqFrac = 0.0;
    double elFrac = 0.0;
    int    freqIndex = 0;
    int    elIndex = 0;

    double lossDB[2][2] = { {0.0, 0.0}, {0.0, 0.0} };

    double loss[2][2] = { {0.0, 0.0}, {0.0, 0.0} };

    double rangeNM = aRange / UTMath::cM_PER_NM;
    if (rangeNM > 300.0)
    {
        rangeNM = 300.0;
    }
    elevation = aElevation * UTMath::cDEG_PER_RAD;
    frequency = aFrequency * 1e09;

    if (frequency < 0.1E9)
    {
        frequency = 0.10001E9;
    }
    else if (frequency > 10.0E+9)
    {
        frequency = 9.99999E9;
    }

    SearchForValue(frequency, sFrequencies, 7, freqIndex, freqFrac);

    if (elevation <= sElevations[0])
    {
        elevation = sElevations[0];
    }
    else if (elevation >= sElevations[5])
    {
        elevation = sElevations[5];
    }

    SearchForValue(elevation, sElevations, 6, elIndex, elFrac);


    // Set-up the coefficient matrices to be used in the interpolation
    double Acoef[2][2] = { {sACoefTable[freqIndex][elIndex], sACoefTable[freqIndex][elIndex + 1]},
                          {sACoefTable[freqIndex + 1][elIndex], sACoefTable[freqIndex + 1][elIndex + 1]} };

    double Bcoef[2][2] = { {sBCoefTable[freqIndex][elIndex], sBCoefTable[freqIndex][elIndex + 1]},
                          {sBCoefTable[freqIndex + 1][elIndex], sBCoefTable[freqIndex + 1][elIndex + 1]} };

    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            lossDB[i][j] = Acoef[i][j] * (1.0 - exp(-Bcoef[i][j] * rangeNM));
            loss[i][j] = UTMath::DB_ToLinear(lossDB[i][j]);
        }
    }

    double x1 = loss[0][0] + elFrac * (loss[0][1] - loss[0][0]);
    double x2 = loss[1][0] + elFrac * (loss[1][1] - loss[1][0]);

    double loss2Way = x1 + freqFrac * (x2 - x1);

    return 1.0 / loss2Way;
}

void BlakeAttenuation::SearchForValue(double aVal, double aTable[], int aLength, int& aLowIndex, double& aFrac)
{
    int lo = 0;
    int hi = aLength - 1;

    while (hi > lo + 1)
    {
        int mid = (lo + hi) / 2;

        if (aVal >= aTable[mid])
        {
            lo = mid;
        }
        else
        {
            hi = mid;
        }
    }

    aLowIndex = lo;
    aFrac = (aVal - aTable[lo]) / (aTable[hi] - aTable[lo]);
}


void BlakeAttenuation::setAtmosphericParams(double temp, double press, double rh) {
    temperature_ = temp;
    pressure_ = press;
    waterVaporDensity_ = rh * 6.22 * exp(17.62 * (temp - 273.15) / (temp - 30.03)) / temp;
}
double BlakeAttenuation::oxygenAttenuation(double freq_GHz) {

    double f = freq_GHz;
    double theta = 300.0 / temperature_;

    double e = pressure_ / 1013.0;
    double N_pp = pow(e, 0.0717) * (6.14 / (pow(theta, 3.23))) * exp(-2.89 * log(theta));

    double S_o = 6.4e-4 * pow(theta, 2.5) * (1 + 0.17 * pow(theta, -2.5)) * exp(-0.41 * (f - 60.0) * (f - 60.0));

    double alpha_o = 0.182 * f * N_pp * S_o / ((f - 60.0) * (f - 60.0) + N_pp * N_pp);
    return alpha_o;
}

double BlakeAttenuation::waterVaporAttenuation(double freq_GHz) {
    double f = freq_GHz;
    double rho_v = waterVaporDensity_; // g/m³

    double f_0 = 22.235;  // 水汽主吸收线(GHz)
    double S_w = 0.0036 * rho_v * exp(2.23 * (1 - 300.0 / temperature_));

    double delta_f = 2.58e-3 * pressure_ * pow(300.0 / temperature_, 0.626) * (1 + 0.018 * rho_v * temperature_ / pressure_);
    double alpha_w = 0.0173 * f * delta_f * S_w / ((f - f_0) * (f - f_0) + delta_f * delta_f);
    return alpha_w;
}

// 主计算函数输出总衰减(dB)
double BlakeAttenuation::calculateAttenuation(double distance_m, double el, double freq_GHz) {
    const int numLayers = 100;  // 分层积分层数
    double totalLoss = 0.0;
    elevationAngle_ = el;

    double elevation_rad = elevationAngle_ * UTMath::cPI / 180.0;
    double actualPath = distance_m / 1000 / cos(elevation_rad);

    for (int i = 0; i < numLayers; ++i) {
        double layerDistance = actualPath / numLayers;


        double height = i * layerDistance * 1000.0 * sin(elevation_rad);
        double T_layer = temperature_ - 0.0065 * height;
        double P_layer = pressure_ * exp(-height / 8500.0);

        BlakeAttenuation layer(T_layer, P_layer, waterVaporDensity_);
        double alpha_total = layer.oxygenAttenuation(freq_GHz)
            + layer.waterVaporAttenuation(freq_GHz);

        totalLoss += alpha_total * layerDistance;
    }

    return totalLoss;
}