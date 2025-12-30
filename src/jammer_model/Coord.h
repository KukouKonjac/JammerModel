#pragma once
#include<cmath>
#include<map>
#include<vector>
#include<array>
#include<iostream>
#include<iomanip>
//#include "armadillo"
//#include"Velocity.h"


using namespace std;
//*********************************坐标系定义**************************************

const double WGS_a = 6378137.;		//m
const double WGS_b = 6356752.3142;	//m
const double WGS_e = 0.0818191908426;
const double WGS_GM = 3.986005e14;	//m3s-2
const double WGS_J2 = 1.08263e-3;
const double PAI = 3.14159265358979;
//const double PI = 3.14159265358979323846264338327;



//经纬高-弧度
struct LCoord
{
	LCoord() :lon(0), lat(0), h(0) {}
	LCoord(double _lon, double _lat, double _h) :lon(_lon), lat(_lat), h(_h) {}

	double lon;//经度
	double lat;//纬度
	double h;//高度
};

//东北天坐标系
struct ECoord
{
	ECoord() :x(0), y(0), z(0) {}
	ECoord(double _x, double _y, double _z) :x(_x), y(_y), z(_z) {}

	double x;//东
	double y;//北
	double z;//天
};

//北天东坐标系
struct NCoord
{
	NCoord() :x(0), y(0), z(0) {}
	NCoord(double _x, double _y, double _z) :x(_x), y(_y), z(_z) {}

	double x;//北
	double y;//天
	double z;//东
};

//地心坐标系
struct GCoord
{
	GCoord() :x(0), y(0), z(0) {}
	GCoord(double _x, double _y, double _z) :x(_x), y(_y), z(_z) {}

	double x;
	double y;
	double z;
};

//地心极坐标
struct PCoord
{
	PCoord() :beta(0), r(0) {}

	double beta;//角度
	double r;//极坐标r
};

//*********************************坐标系转换****************************************

class CoordChange
{
	public:
	CoordChange() {}
	~CoordChange() {}


	/*====================================================================
					地心坐标系到大地经纬度的转换函数
		输入参数:	gCoord---基于地心系的坐标(米)
		输出参数:	lCoord---经纬高(弧度)
	======================================================================*/
	LCoord G2L(const GCoord& gCoord);

	/*====================================================================
					大地经纬度到地心坐标系的转换函数
		输入参数:	lCoord---经纬高(弧度)
		输出参数:	gCoord---基于地心系的坐标(米)
	======================================================================*/
	GCoord L2G(const LCoord& lCoord);

	/*====================================================================
					东北天到地心坐标系的转换函数
		输入参数:	eCoord---基于地面系的坐标(米)
					lCoordOrigin---地面系原点经纬高(弧度)
		输出参数:	gCoord---基于地心系的坐标(米)
	======================================================================*/
	GCoord E2G(const ECoord& eCoord, const LCoord& lCoordOrigin);

	/*====================================================================
					地心坐标系到东北天的转换函数
		输入参数:	gCoord---基于地心系的坐标(米)
					lCoordOrigin---地面系原点经纬高(弧度)
		输出参数:	eCoord---基于地面系的坐标(米)
	======================================================================*/
	ECoord G2E(const GCoord& gCoord, const LCoord& lCoordOrigin);


	/*====================================================================
					东北天到大地经纬高的转换函数
		输入参数:	eCoord---基于地面系的坐标(米)
					lCoordOrigin---地面系原点经纬高(弧度)
		输出参数:	lCoordOrigin---经纬高(弧度)
	======================================================================*/
	LCoord E2L(const ECoord& eCoord, const LCoord& lCoordOrigin);

	/*====================================================================
					大地经纬高到东北天的转换函数
		输入参数:	lCoord---经纬高(弧度)
					lCoordOrigin---东北天坐标系原点经纬高(弧度)
		输出参数:	eCoord---基于东北天坐标系的坐标(米)
	======================================================================*/
	ECoord L2E(const LCoord& lCoord, const LCoord& lCoordOrigin);


	/*====================================================================
					东北天到北天东的转换函数
		输入参数:	eCoord---基于东北天坐标系的坐标(米)
		输出参数:	nCoord---基于北天东坐标系的坐标(米)
	======================================================================*/
	NCoord E2N(const ECoord& eCoord);

	/*====================================================================
					北天东到东北天的转换函数
		输入参数:	nCoord---基于北天东坐标系的坐标(米)
		输出参数:	eCoord---基于东北天坐标系的坐标(米)
	======================================================================*/
	ECoord N2E(const NCoord& eCoord);

	/*

	*5

	 d   cccc
	*/
	/*====================================================================
					北天东到大地经纬高的转换函数
		输入参数:	nCoord---基于北天东坐标系的坐标(米)
					lCoordOrigin---北天东坐标系原点经纬高(弧度)
		输出参数:	lCoord---经纬高(弧度)
	======================================================================*/
	LCoord N2L(const NCoord& nCoord, const LCoord& lCoordOrigin);

	/*====================================================================
					大地经纬高到北天东的转换函数
		输入参数:	lCoord---经纬高(弧度)
					lCoordOrigin---北天东坐标系原点经纬高(弧度)
		输出参数:	nCoord---基于北天东坐标系的坐标(米)
	======================================================================*/
	NCoord L2N(const LCoord& lCoord, const LCoord& lCoordOrigin);

	/*====================================================================
					地心极坐标到东北天坐标系的转换函数
		输入参数:	pCoord---基于极坐标系的坐标
					lCoordOrigin---东北天坐标系原点经纬度
					yaw---导弹偏航角
		输出参数:	eCoord---基于东北天坐标系的坐标(米)
	======================================================================*/
	ECoord P2E(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw);

	/*====================================================================
					地心极坐标到地心坐标系的转换函数
		输入参数:	pCoord---基于极坐标系的坐标
					lCoordOrigin---东北天坐标系原点经纬度
					yaw---导弹偏航角
		输出参数:	gCoord---基于地心系的坐标(米)
	======================================================================*/
	GCoord P2G(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw);

	/*====================================================================
					地心极坐标到大地经纬高的转换函数
		输入参数:	pCoord---基于极坐标系的坐标
					lCoordOrigin---东北天坐标系原点经纬度
					yaw---导弹偏航角
		输出参数:	lCoord---经纬高
	======================================================================*/
	LCoord P2L(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw);


	private:
	/*====================================================================
					初始化东北天到地心坐标系的转换矩阵
		输入参数:	lCoordOrigin---东北天原点经纬高(弧度)
		输出参数:	vector<int> m---转换矩阵
	======================================================================*/
	array<double, 9> GetTransM(const LCoord& lCoordOrigin);

	public:
	/*====================================================================
					获取指定经纬度的地球半径
		输入参数:	lCoord---经纬高
		输出参数:	R---该经纬度地球半径（精确值）
	======================================================================*/
	double GetR(const LCoord& lCoord);

	private:

	static double f;// 1/298.25722293287	//地球扁率
	static double Re;// 6378137.0			//赤道半径
	static double Rp;// 6356752.3142		//极点半径
	static double SP_r;// 6371393.0			//平均半径
};







//*********************************计算两点距离**************************************
class ComputeDist
{
	public:
	//输入：两点坐标(地心坐标或经纬高)
	//输出：距离
	static double CC(const GCoord& gCoord1, const GCoord& gCoord2);
	static double CC(const LCoord& lCoord1, const LCoord& lCoord2);
	static double CC(const GCoord& gCoord1, const LCoord& lCoord2);
	static double CC(const LCoord& lCoord1, const GCoord& gCoord2);

	//输入：两点经纬高坐标
	//输出：距离
	static double ComputeDist_LLA(LCoord lCoord1, LCoord lCoord2);
};




//*********************************计算两点连线方向角*******************************
//class ComputeAngle
//{
//public:
//	//输入AB坐标（地心坐标或经纬高）
//	//输出矢量AB与东方的夹角（逆时针为正）
//	static double CC(const GCoord& gCoord1, const GCoord& gCoord2);
//	static double CC(const LCoord& lCoord1, const LCoord& lCoord2);
//	static double CC(const GCoord& gCoord1, const LCoord& lCoord2);
//	static double CC(const LCoord& lCoord1, const GCoord& gCoord2);
//};
//
////*********************************已知两点位置，计算速度**************************
//class GetVelByPos
//{
//public:
//	static void CC(const std::pair<double, LCoord>& pos1, const std::pair<double, LCoord>& pos2, Velocity& velocity);
//	//void CC(const pair<double, LCoord>* pos1, const pair<double, LCoord>* pos2, Velocity& velocity);
//	static void CC(std::vector<std::pair<double, LCoord>>::iterator pos1, std::vector<std::pair<double, LCoord>>::iterator pos2, Velocity& velocity);
//};


//struct TrajInfo
//{
//	TrajInfo() :tT(0), lCoordT(), traj(){}
//
//	double tT;//到达时间
//	LCoord lCoordT;//落点坐标
//	vector<pair<double, LCoord>>traj;//轨道-经纬高
//};
//struct struct_point
//{
//	struct_point() :x(0), y(0), z(0), yaw(0), pitch(0), roll(0), Vx(0), Vy(0), Vz(0), speed(0) {}
//	struct_point(double _x, double _y, double _z,
//		double _yaw, double _pitch, double _roll,
//		double _Vx, double _Vy, double _Vz, double _speed) :x(_x), y(_y), z(_z), yaw(_yaw), pitch(_pitch), roll(_roll), Vx(_Vx), Vy(_Vy), Vz(_Vz), speed(_speed) {}
//
//	//position
//	double x;
//	double y;
//	double z;
//	//Euler  单位为deg 
//	double pitch;
//	double yaw;
//	double roll;
//	//Velocity
//	double Vx;
//	double Vy;
//	double Vz;
//	double speed; //速度标量
//};
//
//struct TrajInfo
//{
//	TrajInfo() :tT(0), lCoordT(), traj(), traj_G(), traj_N(), SM(),Ve(),Euler(),PosGround() {}
//
//	double tT;//到达时间
//	LCoord lCoordT;//落点坐标
//	arma::vec Ve;
//	arma::vec Euler;
//	arma::vec PosGround;
//	std::vector<std::pair<double, LCoord>>traj;//轨道-经纬高
//	std::vector<std::pair<double, GCoord>>traj_G;
//	std::vector<std::pair<double, NCoord>>traj_N;
//	std::vector<std::pair<double, struct_point>>SM;
//};

