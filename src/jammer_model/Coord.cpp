#include"Coord.h"

double CoordChange::f = 1 / 298.25722293287;
double CoordChange::Re = 6378137.0;
double CoordChange::Rp = 6356752.3142;
double CoordChange::SP_r = 6371393.0;

/*====================================================================
				地心坐标系到大地经纬度的转换函数
	输入参数:	gCoord---基于地心系的坐标(米)
	输出参数:	lCoord---经纬高(弧度)
======================================================================*/
LCoord CoordChange::G2L(const GCoord& gCoord)
{
	LCoord lCoordOut;

	int i;
	double learn0[3], learn1[3];
	double x2py2, sqrtx2py2, temp, sinB;

	x2py2 = gCoord.x * gCoord.x + gCoord.y * gCoord.y;
	if (x2py2 < 1e-8)//极点
	{
		if (gCoord.z > 0)//北极点
		{
			lCoordOut.lat = PAI / 2.;//北极点纬度
			lCoordOut.h = gCoord.z - WGS_b;//北极点高度
		}
		else //南极点
		{
			lCoordOut.lat = -PAI / 2.;//南极点纬度
			lCoordOut.h = -gCoord.z - WGS_b;//南极点高度
		}
		lCoordOut.lon = 0;//极点经度

		return lCoordOut;
	}

	sqrtx2py2 = sqrt(x2py2);//到地球自转轴距离
	learn0[0] = WGS_a;//极点半径
	learn0[1] = sqrt(x2py2 + gCoord.z * gCoord.z) - sqrt(WGS_a * WGS_b);//海拔高度？？？
	temp = 1 - WGS_e * WGS_e * learn0[0] / (learn0[0] + learn0[1]);
	learn0[2] = atan(gCoord.z / (sqrtx2py2 * temp));//纬度？？？

	while (1)
	{
		sinB = sin(learn0[2]);
		learn1[0] = WGS_a / sqrt(1 - WGS_e * WGS_e * sinB * sinB);
		learn1[1] = sqrtx2py2 / cos(learn0[2]) - learn1[0];
		temp = 1 - WGS_e * WGS_e * learn1[0] / (learn1[0] + learn1[1]);
		learn1[2] = atan(gCoord.z / (sqrtx2py2 * temp));

		temp = (learn1[0] - learn0[0]) * (learn1[0] - learn0[0])
			+ (learn1[1] - learn0[1]) * (learn1[1] - learn0[1])
			+ (learn1[2] - learn0[2]) * (learn1[2] - learn0[2]) * 1e11;
		if (temp < 1)
			break;
		for (i = 0; i < 3; i++)
			learn0[i] = learn1[i];
	}

	lCoordOut.lon = atan2(gCoord.y, gCoord.x);
	lCoordOut.lat = learn1[2];
	lCoordOut.h = sqrtx2py2 / cos(learn1[2]) - learn1[0];

	return lCoordOut;
}


/*====================================================================
				大地经纬度到地心坐标系的转换函数
	输入参数:	lCoord---经纬高(弧度)
	输出参数:	gCoord---基于地心系的坐标(米)
======================================================================*/
GCoord CoordChange::L2G(const LCoord& lCoord)
{
	GCoord gCoordOut;

	double N, sinB, cosB;

	sinB = sin(lCoord.lat);
	cosB = cos(lCoord.lat);

	N = WGS_a / sqrt(1 - WGS_e * WGS_e * sinB * sinB);

	gCoordOut.x = (N + lCoord.h) * cosB * cos(lCoord.lon);
	gCoordOut.y = (N + lCoord.h) * cosB * sin(lCoord.lon);
	gCoordOut.z = (N * (1 - WGS_e * WGS_e) + lCoord.h) * sinB;

	return gCoordOut;
}

/*====================================================================
				东北天到地心坐标系的转换函数
	输入参数:	eCoord---基于地面系的坐标(米)
				lCoordOrigin---地面系原点经纬高(弧度)
	输出参数:	gCoord---基于地心系的坐标(米)
======================================================================*/
GCoord CoordChange::E2G(const ECoord& eCoord, const LCoord& lCoordOrigin)
{
	GCoord gCoordOut;//输出的地心坐标系

	GCoord gCoordOrigin = L2G(lCoordOrigin);//东北天坐标系原点在地心坐标系中的坐标

	double X = gCoordOrigin.x;
	double Y = gCoordOrigin.y;
	double Z = gCoordOrigin.z;

	array<double, 9> m = GetTransM(lCoordOrigin);

	double x = eCoord.x;
	double y = eCoord.y;
	double z = eCoord.z;

	gCoordOut.x = m[0] * x + m[1] * y + m[2] * z + X;
	gCoordOut.y = m[3] * x + m[4] * y + m[5] * z + Y;
	gCoordOut.z = m[6] * x + m[7] * y + m[8] * z + Z;

	return gCoordOut;
}

/*====================================================================
				地心坐标系到东北天的转换函数
	输入参数:	gCoord---基于地心系的坐标(米)
				lCoordOrigin---地面系原点经纬高(弧度)
	输出参数:	eCoord---基于地面系的坐标(米)
======================================================================*/
ECoord CoordChange::G2E(const GCoord& gCoord, const LCoord& lCoordOrigin)
{
	ECoord eCoordOut;//输出的东北天坐标系坐标

	GCoord gCoordOrigin = L2G(lCoordOrigin);//东北天坐标系原点在地心坐标系中的坐标

	double X = gCoordOrigin.x;
	double Y = gCoordOrigin.y;
	double Z = gCoordOrigin.z;

	array<double, 9> m = GetTransM(lCoordOrigin);

	double x = gCoord.x - X;
	double y = gCoord.y - Y;
	double z = gCoord.z - Z;

	eCoordOut.x = m[0] * x + m[3] * y + m[6] * z;
	eCoordOut.y = m[1] * x + m[4] * y + m[7] * z;
	eCoordOut.z = m[2] * x + m[5] * y + m[8] * z;

	return eCoordOut;
}

/*====================================================================
				东北天到大地经纬高的转换函数
	输入参数:	eCoord---基于地面系的坐标(米)
				lCoordOrigin---地面系原点经纬高(弧度)
	输出参数:	lCoordOrigin---经纬高(弧度)
======================================================================*/
LCoord CoordChange::E2L(const ECoord& eCoord, const LCoord& lCoordOrigin)
{
	LCoord lCoordOut;
	GCoord gCoord;

	gCoord = E2G(eCoord, lCoordOrigin);
	lCoordOut = G2L(gCoord);

	return lCoordOut;
}

/*====================================================================
				大地经纬高到东北天的转换函数
	输入参数:	lCoord---经纬高(弧度)
				lCoordOrigin---地面系原点经纬高(弧度)
	输出参数:	eCoord---基于地面系的坐标(米)
======================================================================*/
ECoord CoordChange::L2E(const LCoord& lCoord, const LCoord& lCoordOrigin)
{

	GCoord gCoord = L2G(lCoord);

	ECoord eCoordOut = G2E(gCoord, lCoordOrigin);

	return eCoordOut;
}

/*====================================================================
				东北天到北天东的转换函数
	输入参数:	eCoord---基于东北天坐标系的坐标(米)
	输出参数:	nCoord---基于北天东坐标系的坐标(米)
======================================================================*/
NCoord CoordChange::E2N(const ECoord& eCoord)
{
	NCoord nCoordOut;

	nCoordOut.x = eCoord.y;//北
	nCoordOut.y = eCoord.z;//天
	nCoordOut.z = eCoord.x;//东

	return nCoordOut;
}

/*====================================================================
				北天东到东北天的转换函数
	输入参数:	nCoord---基于北天东坐标系的坐标(米)
	输出参数:	eCoord---基于东北天坐标系的坐标(米)
======================================================================*/
ECoord CoordChange::N2E(const NCoord& nCoord)
{
	ECoord eCoordOut;

	eCoordOut.x = nCoord.z;//东
	eCoordOut.y = nCoord.x;//北
	eCoordOut.z = nCoord.y;//天

	return eCoordOut;
}

/*====================================================================
				北天东到大地经纬高的转换函数
	输入参数:	nCoord---基于北天东坐标系的坐标(米)
				lCoordOrigin---北天东坐标系原点经纬高(弧度)
	输出参数:	lCoord---经纬高(弧度)
======================================================================*/
LCoord CoordChange::N2L(const NCoord& nCoord, const LCoord& lCoordOrigin)
{
	LCoord lCoordOut;

	ECoord eCoord = N2E(nCoord);
	lCoordOut = E2L(eCoord, lCoordOrigin);

	return lCoordOut;
}

/*====================================================================
				大地经纬高到北天东的转换函数
	输入参数:	lCoord---经纬高(弧度)
				lCoordOrigin---北天东坐标系原点经纬高(弧度)
	输出参数:	nCoord---基于北天东坐标系的坐标(米)
======================================================================*/
NCoord CoordChange::L2N(const LCoord& lCoord, const LCoord& lCoordOrigin)
{

	ECoord eCoord = L2E(lCoord, lCoordOrigin);
	NCoord nCoordOut = E2N(eCoord);

	return nCoordOut;
}




/*====================================================================
				地心极坐标到东北天坐标系的转换函数
	输入参数:	pCoord---基于极坐标系的坐标
				lCoordOrigin---东北天坐标系原点经纬度
				yaw---导弹偏航角
	输出参数:	eCoord---基于东北天坐标系的坐标(米)
======================================================================*/
ECoord CoordChange::P2E(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw)
{
	ECoord eCoordOut;

	eCoordOut.x = pCoord.r * sin(pCoord.beta) * cos(yaw);
	eCoordOut.y = pCoord.r * sin(pCoord.beta) * sin(yaw);
	eCoordOut.z = pCoord.r * cos(pCoord.beta) - lCoordOrigin.h - GetR(lCoordOrigin);

	return eCoordOut;
}

/*====================================================================
				地心极坐标到地心坐标系的转换函数
	输入参数:	pCoord---基于极坐标系的坐标
				lCoordOrigin---东北天坐标系原点经纬度
				yaw---导弹偏航角
	输出参数:	gCoord---基于地心系的坐标(米)
======================================================================*/
GCoord CoordChange::P2G(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw)
{
	GCoord gCoordOut;

	ECoord eCoord = P2E(pCoord, lCoordOrigin, yaw);

	gCoordOut = E2G(eCoord, lCoordOrigin);

	return gCoordOut;
}

/*====================================================================
				地心极坐标到大地经纬高的转换函数
	输入参数:	pCoord---基于极坐标系的坐标
				lCoordOrigin---东北天坐标系原点经纬度
				yaw---导弹偏航角
	输出参数:	lCoord---经纬高
======================================================================*/
LCoord CoordChange::P2L(const PCoord& pCoord, const LCoord& lCoordOrigin, const double& yaw)
{
	LCoord lCoordOut;

	GCoord gCoord = P2G(pCoord, lCoordOrigin, yaw);

	lCoordOut = G2L(gCoord);

	return lCoordOut;
}




/*====================================================================
				初始化东北天到地心坐标系的转换矩阵
	输入参数:	lCoordOrigin---东北天原点经纬高(弧度)
	输出参数:	vector<int> m---转换矩阵
======================================================================*/
array<double, 9> CoordChange::GetTransM(const LCoord& lCoordOrigin)
{
	array<double, 9> m;
	double la = lCoordOrigin.lon;
	double fi = lCoordOrigin.lat;

	m[0] = -sin(la);
	m[1] = -cos(la) * sin(fi);
	m[2] = cos(la) * cos(fi);
	m[3] = cos(la);
	m[4] = -sin(la) * sin(fi);
	m[5] = sin(la) * cos(fi);
	m[6] = 0;
	m[7] = cos(fi);
	m[8] = sin(fi);

	return m;
}

/*====================================================================
				获取指定经纬度的地球半径
	输入参数:	lCoord---经纬高
	输出参数:	R---该经纬度地球半径（精确值）
======================================================================*/
double CoordChange::GetR(const LCoord& lCoord)
{
	double Rdenominator = pow((1.0 - f), 2) * pow(sin(lCoord.lat * 3.14159265358979323846264338327 / 180), 2) + pow(cos(lCoord.lat * 3.14159265358979323846264338327 / 180), 2);

	double R = Re / (sqrt(Rdenominator)); //特定纬度实际地球半径

	return R;
}



//*********************************计算两点距离**************************************
//输入：两点地心坐标
//输出：距离
double ComputeDist::CC(const GCoord& gCoord1, const GCoord& gCoord2)
{
	double dist;

	dist = pow(pow(gCoord1.x - gCoord2.x, 2.0) + pow(gCoord1.y - gCoord2.y, 2.0) + pow(gCoord1.z - gCoord2.z, 2.0), 0.5);

	return dist;
}

//输入：两点经纬度
//输出：距离
double ComputeDist::CC(const LCoord& lCoord1, const LCoord& lCoord2)
{
	double dist;
	CoordChange coordChange;

	GCoord gCoord1 = coordChange.L2G(lCoord1);
	GCoord gCoord2 = coordChange.L2G(lCoord2);

	dist = ComputeDist::CC(gCoord1, gCoord2);

	return dist;
}

//输入：一点地心坐标、一点经纬度
//输出：距离
double ComputeDist::CC(const GCoord& gCoord1, const LCoord& lCoord2)
{
	double dist;
	CoordChange coordChange;

	GCoord gCoord2 = coordChange.L2G(lCoord2);

	dist = ComputeDist::CC(gCoord1, gCoord2);

	return dist;
}

//输入：一点经纬度、一点地心坐标
//输出：距离
double ComputeDist::CC(const LCoord& lCoord1, const GCoord& gCoord2)
{
	double dist;
	CoordChange coordChange;

	GCoord gCoord1 = coordChange.L2G(lCoord1);

	dist = ComputeDist::CC(gCoord1, gCoord2);

	return dist;
}

double ComputeDist::ComputeDist_LLA(LCoord lla1, LCoord lla2)
{
	double dist;
	lla1.lon = lla1.lon * PAI / 180;
	lla1.lat = lla1.lat * PAI / 180;
	lla2.lon = lla2.lon * PAI / 180;
	lla2.lat = lla2.lat * PAI / 180;

	dist = ComputeDist::CC(lla1,lla2);
	return dist;
}


//*********************************计算两点连线方向角**************************************
//输入：两点地心坐标
//输出：方向角
//double ComputeAngle::CC(const GCoord& gCoord1, const GCoord& gCoord2)
//{
//	CoordChange coordChange;
//
//	LCoord lCoord1 = coordChange.G2L(gCoord1);
//	LCoord lCoord2 = coordChange.G2L(gCoord2);
//
//	return ComputeAngle::CC(lCoord1, lCoord2);
//}
//
////输入：两点经纬度
////输出：方向角
//double ComputeAngle::CC(const LCoord& lCoord1, const LCoord& lCoord2)
//{
//	double y = (lCoord2.lat - lCoord1.lat);//南北长
//	double x = (lCoord2.lon - lCoord1.lon) * cos(lCoord1.lat);//东西长
//
//	return atan2(y, x);
//}

//输入：一点地心坐标、一点经纬度
//输出：方向角
//double ComputeAngle::CC(const GCoord& gCoord1, const LCoord& lCoord2)
//{
//	CoordChange coordChange;
//
//	LCoord lCoord1 = coordChange.G2L(gCoord1);
//
//	return ComputeAngle::CC(lCoord1, lCoord2);
//}

////输入：一点经纬度、一点地心坐标
////输出：方向角
//double ComputeAngle::CC(const LCoord& lCoord1, const GCoord& gCoord2)
//{
//	CoordChange coordChange;
//
//	LCoord lCoord2 = coordChange.G2L(gCoord2);
//
//	return ComputeAngle::CC(lCoord1, lCoord2);
//}
//
//
////获取速度
//void GetVelByPos::CC(const pair<double, LCoord>& pos1, const pair<double, LCoord>& pos2, Velocity& velocity)
//{
//	CoordChange coordChange;
//	ECoord posECoord1 = coordChange.L2E(pos1.second, pos1.second);
//	ECoord posECoord2 = coordChange.L2E(pos2.second, pos1.second);
//
//
//	double t = pos2.first - pos1.first;
//	double x = (posECoord2.x - posECoord1.x) / t;
//	double y = (posECoord2.y - posECoord1.y) / t;
//	double z = (posECoord2.z - posECoord1.z) / t;
//
//	velocity.SetVelocity(x, y, z);
//}
//
//void GetVelByPos::CC(vector<pair<double, LCoord>>::iterator pos1, vector<pair<double, LCoord>>::iterator pos2, Velocity& velocity)
//{
//	GetVelByPos::CC((*pos1), (*pos2), velocity);
//}



