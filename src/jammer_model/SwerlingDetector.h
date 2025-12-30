#pragma once
class SwerlingDetector {
	public:
	SwerlingDetector() = default;
	SwerlingDetector(double pfa,double n,double pd,bool isUseTable);
	~SwerlingDetector() = default;

	double marcumQ(double a, double b);

	double swerling_detector(double aSNR, double aThreshold);
	double cumulative_detection_probability(double aSNR, double aThreshold, int aN);
	double LookUpTable(double aSNR, double aPfa, int aN);

	//雷达信号的swerling检测器
	//根据Marcum Swerling检测器将信噪比计算出探测成功概率
	double ComputeProbability(double aSNR);

	private:
	//是否用表
	bool useTable;
	double SNR;
	//虚警率
	double Pfa;
	//探测成功概率
	double Pd;
	//雷达信号的脉冲数
	int N;

};

