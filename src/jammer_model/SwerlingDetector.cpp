#include "swerlingDetector.h"
#include <cmath>
#include <unordered_map>
#include "UtMath.h"
#include <array>
using namespace std;

SwerlingDetector::SwerlingDetector(double pfa, double n, double pd, bool isUseTable) {
	Pfa = pfa;
	N = n;
	Pd = pd;
	useTable = isUseTable;
}

double SwerlingDetector::marcumQ(double q, double m) {
	double a = q * q / (2.0 * m);
	double b = 0.56419 * std::pow(q, 1.0 / 3.0) * std::exp(-a);
	if (m > 0.0) {
		double c = std::exp(-a - 0.5 * m) * std::pow(m, q / 2.0 - 0.5) / std::sqrt(2.0 * UTMath::cPI);
		return b + c;
	}
	else {
		return b;
	}
}

double SwerlingDetector::swerling_detector(double aSnr, double aThreshold) {
	// 假设非中心参数与 SNR 有关，这里简化处理  
	double noncentrality = aSnr;
	double degrees_of_freedom = 2.0;  // 自由度，可能需要根据实际雷达系统调整  

	// 计算 Marcum Q-function  
	double q_value = marcumQ(aThreshold, noncentrality / degrees_of_freedom);

	// 探测概率是 1 减去 Q-function 的值  
	double detection_probability = 1.0 - q_value;
	return detection_probability;
}

double SwerlingDetector::cumulative_detection_probability(double aSnr, double aThreshold, int aN) {
	// 计算单个脉冲的探测概率  
	double single_pulse_detection_probability = swerling_detector(aSnr, aThreshold);

	// 计算累积探测概率  
	double cumulative_detection_prob = 1.0 - std::pow(1.0 - single_pulse_detection_probability, aN);

	return cumulative_detection_prob;
}

double SwerlingDetector::LookUpTable(double snr, double Pfa, int aN) {
	//根据swerling检测器将信噪比映射为探测成功概率
	//marcum swerling检测器
	//根据虚警率和脉冲数查表
	//表格数据为swerling Ⅰ型探测器的探测成功概率
	//2024/5/3 djw
	static const array<array<double, 201>, 2> ProbabilityTable{ array<double, 201>{-15,-14.8,-14.6,-14.4,-14.2,-14,-13.8,-13.6,-13.4,-13.2,-13,-12.8,-12.6,-12.4,-12.2,-12,-11.8,-11.6,-11.4,
		-11.2,-11,-10.8,-10.6,-10.4,-10.2,-10,-9.8,-9.6,-9.4,-9.2,-9,-8.8,-8.6,-8.4,-8.2,-8,-7.8,-7.6,-7.4,-7.2,-7,-6.8,-6.6,-6.4,-6.2,-6,
		-5.8,-5.6,-5.4,-5.2,-5,-4.8,-4.6,-4.4,-4.2,-4,-3.8,-3.6,-3.4,-3.2,-3,-2.8,-2.6,-2.4,-2.2,-2,-1.8,-1.6,-1.4,-1.2,-1,-0.8,-0.6,-0.4,
		-0.2,-9.9476E-14,0.2,0.4,0.6,0.8,1,1.2,1.4,1.6,1.8,2,2.2,2.4,2.6,2.8,3,3.2,3.4,3.6,3.8,4,4.2,4.4,4.6,4.8,5,5.2,5.4,5.6,5.8,6,6.2,
		6.4,6.6,6.8,7,7.2,7.4,7.6,7.8,8,8.2,8.4,8.6,8.8,9,9.2,9.4,9.6,9.8,10,10.2,10.4,10.6,10.8,11,11.2,11.4,11.6,11.8,12,12.2,12.4,12.6,
		12.8,13,13.2,13.4,13.6,13.8,14,14.2,14.4,14.6,14.8,15,15.2,15.4,15.6,15.8,16,16.2,16.4,16.6,16.8,17,17.2,17.4,17.6,17.8,18,18.2,
		18.4,18.6,18.8,19,19.2,19.4,19.6,19.8,20,20.2,20.4,20.6,20.8,21,21.2,21.4,21.6,21.8,22,22.2,22.4,22.6,22.8,23,23.2,23.4,23.6,23.8,
		24,24.2,24.4,24.6,24.8,25 } , array<double, 201>{ 1.5273e-06,1.5572e-06,1.5891e-06,1.6231e-06,1.6594e-06,1.6981e-06,1.7395e-06,1.7838e-06,1.8312e-06,1.8819e-06,
		1.9364e-06,1.9948e-06,2.0577e-06,2.1252e-06,2.198e-06,2.2765e-06,2.3612e-06,2.4528e-06,2.552e-06,2.6594e-06,2.776e-06,2.9027e-06,
		3.0406e-06,3.191e-06,3.3551e-06,3.5345e-06,3.731e-06,3.9466e-06,4.1835e-06,4.4443e-06,4.732e-06,5.0498e-06,5.4016e-06,5.7917e-06,
		6.2253e-06,6.7081e-06,7.2467e-06,7.8489e-06,8.5236e-06,9.2811e-06,1.0133e-05,1.1094e-05,1.218e-05,1.3409e-05,1.4805e-05,1.6391e-05,
		1.82e-05,2.0266e-05,2.263e-05,2.5342e-05,2.846e-05,3.205e-05,3.6193e-05,4.0984e-05,4.6535e-05,5.2976e-05,6.0465e-05,6.9185e-05,
		7.9356e-05,9.1236e-05,0.00010513,0.00012141,0.00014048,0.00016288,0.00018918,0.0002201,0.00025647,0.00029927,0.00034965,0.00040896,
		0.00047877,0.00056095,0.00065763,0.00077133,0.00090493,0.0010618,0.0012457,0.0014612,0.0017133,0.0020077,0.002351,0.0027504,0.0032143,
		0.003752,0.0043735,0.0050904,0.005915,0.006861,0.0079432,0.0091775,0.010581,0.012172,0.01397,0.015995,0.018267,0.020809,0.023643,0.026791,
		0.030275,0.034118,0.038342,0.042967,0.048015,0.053502,0.059448,0.065866,0.072771,0.080173,0.088081,0.0965,0.10543,0.11488,0.12484,0.1353,
		0.14626,0.1577,0.16961,0.18197,0.19477,0.20797,0.22155,0.23549,0.24977,0.26434,0.27918,0.29425,0.30954,0.32499,0.34059,0.35629,0.37207,
		0.38789,0.40373,0.41955,0.43533,0.45104,0.46665,0.48214,0.49748,0.51266,0.52765,0.54244,0.557,0.57132,0.5854,0.59921,0.61275,0.62601,
		0.63897,0.65164,0.664,0.67606,0.6878,0.69924,0.71036,0.72117,0.73167,0.74185,0.75173,0.7613,0.77057,0.77954,0.78822,0.79661,0.80471,
		0.81254,0.82009,0.82738,0.83441,0.84118,0.84771,0.85399,0.86005,0.86587,0.87147,0.87686,0.88204,0.88702,0.8918,0.89639,0.9008,0.90504,
		0.9091,0.91301,0.91675,0.92034,0.92378,0.92708,0.93024,0.93328,0.93618,0.93896,0.94163,0.94419,0.94663,0.94897,0.95122,0.95336,0.95542,0.95738,0.95743
	} };

	double probability = 0;
	if (snr < -15)
	{
		probability = 0;
	}
	else if (snr > 25)
	{
		probability = 1;
	}
	else
	{
		int index = (int)((snr + 15) * 5);
		double x1 = ProbabilityTable[0][index];
		double x2 = ProbabilityTable[0][index + 1];
		double y1 = ProbabilityTable[1][index];
		double y2 = ProbabilityTable[1][index + 1];
		probability = y1 + (y2 - y1) / (x2 - x1) * (snr - x1);
	}
	return probability;
}


double SwerlingDetector::ComputeProbability(double aSNR) {
	SNR = aSNR;
	if (useTable) {

		return LookUpTable(SNR, Pfa, N);
	}
	else {
		return cumulative_detection_probability(SNR, Pfa, N);
	}
	return 1.0;
}
