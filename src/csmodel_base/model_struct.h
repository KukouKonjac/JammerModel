#ifndef CS_MODEL_STRUCT_H
#define CS_MODEL_STRUCT_H

#include <vector>
#include <any>
#include <unordered_map>
#include<string>

using CSValueMap = std::unordered_map<std::string, std::any>;

// 实例状态
enum class CSInstanceState {
  IS_UNSPECIFIED = 0,
  IS_CREATED = 1,		// 实例被创建
  IS_INITIALIZED = 2,	// 实例完成初始化
  IS_RUNNING = 3,		// 实例运行中
  IS_STOPPED = 4,		// 实例停止运算但暂不需销毁
  IS_DESTROYED = 5,		// 实例等候销毁
  IS_ERROR = 6			// 实例内部运算发生错误
};

// 参数基类
class CSParamBase {
 public:
  // 转换为std::unordered_map
  virtual CSValueMap ToValueMap() = 0;
  // 转换自std::unordered_map
  virtual void FromValueMap(CSValueMap&) = 0;

 public:
  // 结构体数组转换为std::any
  template <class T>
  static std::any ConvertArrayToAny(std::vector<T>& raw_array_) {
    std::vector<std::any> results;
    for (auto& vv : raw_array_) {
      results.push_back(vv.ToValueMap());
    }
    return results;
  }

  // std::any转换为结构体数组
  template <class T>
  static std::vector<T> ConvertAnyToArray(const std::any& params) {
    auto va = std::any_cast<std::vector<std::any>>(params);
    std::vector<T> v;
    for (auto& p : va) {
      auto pp = std::any_cast<CSValueMap>(p);
      T tv_;
      tv_.FromValueMap(pp);
      v.push_back(tv_);
    }
    return v;
  }
};

// 二维点
class CSVector2D final : public CSParamBase {
 public:
  //x :经度 y:维度
  CSVector2D() : x(0.0), y(0.0) {}
  CSVector2D(double x_, double y_) : x(x_), y(y_) {}
  CSVector2D(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "x", x },
      { "y", y }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "x")
        x = std::any_cast<double>(it.second);
      if (it.first == "y")
        y = std::any_cast<double>(it.second);
    }
  }

 public:
  double GetX() {
    return x;
  }

  double GetY() {
    return y;
  }

  void SetX(double x_) {
    x = x_;
  }

  void SetY(double y_) {
    y = y_;
  }

 private:
  double x, y;
};

// 三维点
class CSVector3D final : public CSParamBase {
 public:
  //x :经度 y:维度 z:高度
  CSVector3D() : x(0.0), y(0.0), z(0.0) {}
  CSVector3D(double x_, double y_, double z_)
    : x(x_), y(y_), z(z_) {}
  CSVector3D(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "x", x },
      { "y", y },
      { "z", z }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "x")
        x = std::any_cast<double>(it.second);
      if (it.first == "y")
        y = std::any_cast<double>(it.second);
      if (it.first == "z")
        z = std::any_cast<double>(it.second);
    }
  }

 public:
  double GetX() {
    return x;
  }

  double GetY() {
    return y;
  }

  double GetZ() {
    return z;
  }

  void SetX(double x_) {
    x = x_;
  }

  void SetY(double y_) {
    y = y_;
  }

  void SetZ(double z_) {
    z = z_;
  }

 private:
  double x, y, z;
};

// 四维点
class CSVector4D final : public CSParamBase {
 public:
  //x :经度 y:维度 z:高度 w:速度
  CSVector4D() : x(0.0), y(0.0), z(0.0), w(0.0) {}
  CSVector4D(double x_, double y_, double z_, double w_)
    : x(x_), y(y_), z(z_), w(w_) {}
  CSVector4D(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "x", x },
      { "y", y },
      { "z", z },
      { "w", w }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "x")
        x = std::any_cast<double>(it.second);
      if (it.first == "y")
        y = std::any_cast<double>(it.second);
      if (it.first == "z")
        z = std::any_cast<double>(it.second);
      if (it.first == "w")
        w = std::any_cast<double>(it.second);
    }
  }

 public:
  double GetX() {
    return x;
  }

  double GetY() {
    return y;
  }

  double GetZ() {
    return z;
  }

  double GetW() {
    return w;
  }

  void SetX(double x_) {
    x = x_;
  }

  void SetY(double y_) {
    y = y_;
  }

  void SetZ(double z_) {
    z = z_;
  }

  void SetW(double w_) {
    w = w_;
  }

 private:
  double x, y, z, w;
};

// 五维点
class CSVector5D final : public CSParamBase {
 public:
  //x :经度 y:维度 z:高度 w:速度 type:类型
  // type:1普通航路点 2:集结航路点 3:攻击航路点 4:退出航路点 5:返航航路点 6:加油航路点 7:干扰释放开始 8:干扰释放结束
  CSVector5D() : x(0.0), y(0.0), z(0.0), w(0.0), type(0) {}
  CSVector5D(double x_, double y_, double z_, double w_, uint16_t type_)
    : x(x_), y(y_), z(z_), w(w_), type(type_) {}
  CSVector5D(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "x", x },
      { "y", y },
      { "z", z },
      { "w", w },
      { "type", type }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "x")
        x = std::any_cast<double>(it.second);
      if (it.first == "y")
        y = std::any_cast<double>(it.second);
      if (it.first == "z")
        z = std::any_cast<double>(it.second);
      if (it.first == "w")
        w = std::any_cast<double>(it.second);
      if (it.first == "type")
        type = std::any_cast<uint16_t>(it.second);
    }
  }

 public:
  double GetX() {
    return x;
  }

  double GetY() {
    return y;
  }

  double GetZ() {
    return z;
  }

  double GetW() {
    return w;
  }

  uint16_t GetType() {
    return type;
  }

  void SetX(double x_) {
    x = x_;
  }

  void SetY(double y_) {
    y = y_;
  }

  void SetZ(double z_) {
    z = z_;
  }

  void SetW(double w_) {
    w = w_;
  }

  void SetType(uint16_t type_) {
    type = type_;
  }

 private:
  double x, y, z, w;
  uint16_t type;
};

// 地图点元素
class CSMapPoint final : public CSParamBase {
 public:
  CSMapPoint() = default;
  CSMapPoint(uint64_t id_, const CSVector4D& p)
    :id(id_), point(p) {}
  CSMapPoint(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "id", id },
      { "point", point.ToValueMap() }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "id")
        id = std::any_cast<uint64_t>(it.second);
      if (it.first == "point") {
        auto t = std::any_cast<CSValueMap>(it.second);
        point.FromValueMap(t);
      }
    }
  }

  uint64_t GetId() const {
    return id;
  }
  const CSVector4D& GetPoint() const {
    return point;
  }

 private:
  // 元素ID
  uint64_t id;
  // 点数据
  CSVector4D point;
};

// 地图航路元素
class CSMapPath final : public CSParamBase {
 public:
  CSMapPath() = default;
  CSMapPath(uint64_t id_, const std::vector<CSVector5D>& points_)
    :id(id_), points(points_) {}
  CSMapPath(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "id", id },
      { "points", CSParamBase::ConvertArrayToAny<CSVector5D>(points) }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "id")
        id = std::any_cast<uint64_t>(it.second);
      if (it.first == "points") {
        points = CSParamBase::ConvertAnyToArray<CSVector5D>(it.second);
      }
    }
  }

  uint64_t GetId() const {
    return id;
  }
  const std::vector<CSVector5D>& GetPoints() const {
    return points;
  }

 private:
  // 元素ID
  uint64_t id;
  // 航路点数据
  std::vector<CSVector5D> points;
};

// 地图航路元素
class CSMapRegion final : public CSParamBase {
 public:
  CSMapRegion() = default;
  CSMapRegion(uint64_t id_, const std::vector<CSVector4D>& points_)
    :id(id_), points(points_) {}
  CSMapRegion(CSValueMap& v) {
    FromValueMap(v);
  }

  virtual CSValueMap ToValueMap() override {
    return std::move(CSValueMap{
      { "id", id },
      { "points", CSParamBase::ConvertArrayToAny<CSVector4D>(points) }
    });
  }
  virtual void FromValueMap(CSValueMap& v) override {
    for (auto &it : v) {
      if (it.first == "id")
        id = std::any_cast<uint64_t>(it.second);
      if (it.first == "points") {
        points = CSParamBase::ConvertAnyToArray<CSVector4D>(it.second);
      }
    }
  }

  uint64_t GetId() const {
    return id;
  }
  const std::vector<CSVector4D>& GetPoints() const {
    return points;
  }

 private:
  // 元素ID
  uint64_t id;
  // 区域边界点数据
  std::vector<CSVector4D> points;
};
//MissileRange
class MissileRange final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("DNmax", DNmax);
		value.emplace("DNmin", DNmin);
		value.emplace("DNok", DNok);
		value.emplace("phiNmax", phiNmax);
		value.emplace("DRmax", DRmax);
		value.emplace("DMmax", DMmax);
		value.emplace("DMmin", DMmin);
		value.emplace("DMKmax", DMKmax);
		value.emplace("DMKmin", DMKmin);
		value.emplace("phiMmax", phiMmax);
		value.emplace("phiMK", phiMK);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "DNmax")
				DNmax = std::any_cast<bool>(it.second);
			if (it.first == "DNmin")
				DNmin = std::any_cast<double>(it.second);
			if (it.first == "DNok")
				DNok = std::any_cast<double>(it.second);
			if (it.first == "phiNmax")
				phiNmax = std::any_cast<double>(it.second);
			if (it.first == "DRmax")
				DRmax = std::any_cast<double>(it.second);
			if (it.first == "DMmax")
				DMmax = std::any_cast<double>(it.second);
			if (it.first == "DMmin")
				DMmin = std::any_cast<double>(it.second);
			if (it.first == "DMKmax")
				DMKmax = std::any_cast<double>(it.second);
			if (it.first == "DMKmin")
				DMKmin = std::any_cast<double>(it.second);
			if (it.first == "phiMmax")
				phiMmax = std::any_cast<double>(it.second);
			if (it.first == "phiMK")
				phiMK = std::any_cast<double>(it.second);
		}
	}
public:
	double DNmax;
	double DNmin;
	double DNok;
	double phiNmax;
	double DRmax;
	double DMmax;
	double DMmin;
	double DMKmax;
	double DMKmin;
	double phiMmax;
	double phiMK;
};

//ManeuverCmd
class ManeuverCmd final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("bApply", bApply);
		value.emplace("fCmdAlt", fCmdAlt);
		value.emplace("fCmdThrust", fCmdThrust);
		value.emplace("fCmdHeadingDeg", fCmdHeadingDeg);
		value.emplace("fCmdPitchDeg", fCmdPitchDeg);
		value.emplace("fCmdDotphi", fCmdDotphi);
		value.emplace("fCmdMa", fCmdMa);
		value.emplace("fCmdPhiDeg", fCmdPhiDeg);
		value.emplace("fCmdObliqueDeg", fCmdObliqueDeg);
		value.emplace("fCmdNy", fCmdNy);
		value.emplace("iCmdID", iCmdID);
		value.emplace("iCmdIndex", iCmdIndex);
		value.emplace("iTurnDirection", iTurnDirection);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "bApply")
				bApply = std::any_cast<bool>(it.second);
			if (it.first == "fCmdAlt")
				fCmdAlt = std::any_cast<double>(it.second);
			if (it.first == "fCmdThrust")
				fCmdThrust = std::any_cast<double>(it.second);
			if (it.first == "fCmdHeadingDeg")
				fCmdHeadingDeg = std::any_cast<double>(it.second);
			if (it.first == "fCmdPitchDeg")
				fCmdPitchDeg = std::any_cast<double>(it.second);
			if (it.first == "fCmdDotphi")
				fCmdDotphi = std::any_cast<double>(it.second);
			if (it.first == "fCmdMa")
				fCmdMa = std::any_cast<double>(it.second);
			if (it.first == "fCmdPhiDeg")
				fCmdPhiDeg = std::any_cast<double>(it.second);
			if (it.first == "fCmdObliqueDeg")
				fCmdObliqueDeg = std::any_cast<double>(it.second);
			if (it.first == "fCmdNy")
				fCmdNy = std::any_cast<double>(it.second);
			if (it.first == "iCmdID")
				iCmdID = std::any_cast<uint64_t>(it.second);
			if (it.first == "iCmdIndex")
				iCmdIndex = std::any_cast<uint64_t>(it.second);
			if (it.first == "iTurnDirection")
				iTurnDirection = std::any_cast<int>(it.second);
		}
	}

public:
	// 
	// bool
	bool bApply;	//机动执行，触发控制，默认false
	// 
	// float64
	double fCmdAlt;	//h_safe 安全高度 目标高度m与飞行包线有关 <16000m
	// 
	// float64
	double fCmdThrust;	//油门杆位置/发动机状态（0-慢车；100-军用；120-加力）
	// 
	// float64
	double fCmdHeadingDeg;	//航向角，-180~+180deg，小于-360取默认航向
	// 
	// float64
	double fCmdPitchDeg;	//航迹倾斜角 -90~+90deg
	// 
	// float64
	double fCmdMa;		//马赫数
	// 
	// float64
	double fCmdPhiDeg;	// 坡度，-180~+180deg
	// 
	// float64
	double fCmdObliqueDeg;	//斜筋斗,斜平面与地面夹角--20190116
	// 
	// float64
	double fCmdNy;			// 法向过载
	// 
	// 
	double fCmdDotphi;				//滚转角速率，由杆输入--20190107
	// uint64
	uint64_t iCmdID;		// 机动号
	// 
	// uint64
	uint64_t iCmdIndex;		//上一拍机动号
	// 
	// uint64
	int iTurnDirection;	//转弯方向——20200922
};

using CSSequence = std::vector<std::any>;



//转为数组
template<class T>
CSSequence ToArray(const std::vector<T>& vec) {
	CSSequence value;
	for (const auto& it : vec) {
		value.push_back(it);
	}
	return std::move(value);
}
//从数组转出
template<class T>
std::vector<T> FromArray(const CSSequence& vec) {
	std::vector<T> value;
	for (const auto& it : vec) {
		value.push_back(std::any_cast<T>(it));
	}
	return std::move(value);
}
//从数组转出
template<class T>
std::vector<T> FromArray(const std::any& v) {
	return FromArray<T>(std::any_cast<CSSequence>(v));
}

//MovePara
class MovePara final :public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("PosV", ToArray(PosV));
		value.emplace("Lon", Lon);
		value.emplace("Lat", Lat);
		value.emplace("Alt", Alt);
		return std::move(value);
	}


	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "PosV")
				PosV = FromArray<double>(value["PosV"]);
			if (it.first == "Lon")
				Lon = std::any_cast<double>(value["Lon"]);
			if (it.first == "Lat")
				Lat = std::any_cast<double>(value["Lat"]);
			if (it.first == "Alt")
				Alt = std::any_cast<double>(value["Alt"]);
		}
	}


public:
	std::vector<double>
		PosV;		//运动参数 位置、速度、加速度（ECEF坐标，北斗坐标系）（单位：米）
	double Lon;						//经度（单位：度）
	double Lat;						//纬度（单位：度）
	double Alt;						//高度（单位：度）
};


//AttackTargetCommand_t
class AttackTargetCommand_t final :public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("AttackerID", AttackerID);
		value.emplace("TargetID", TargetID);
		value.emplace("TargetMovePara", TargetMovePara.ToValueMap());
		value.emplace("UseWeaponType", UseWeaponType);
		value.emplace("UseWeaponNum", UseWeaponNum);
		return std::move(value);
	}


	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "AttackerID")
				AttackerID = std::any_cast<uint64_t>(value["AttackerID"]);
			if (it.first == "TargetID")
				TargetID = std::any_cast<uint64_t>(value["TargetID"]);
			if (it.first == "TargetMovePara") {
				auto temp = std::any_cast<CSValueMap>(value["TargetMovePara"]);
				TargetMovePara.FromValueMap(temp);
			}
			if (it.first == "UseWeaponType")
				UseWeaponType = std::any_cast<std::string>(value["UseWeaponType"]);
			if (it.first == "UseWeaponNum")
				UseWeaponNum = std::any_cast<uint16_t>(value["UseWeaponNum"]);
		}
	}


public:
	uint64_t AttackerID;			//攻击方ID
	uint64_t TargetID;				//目标ID
	MovePara TargetMovePara;		//目标运动参数
	std::string UseWeaponType;		//使用武器类型
	uint16_t UseWeaponNum;			//使用武器数量
};


class InterferenceCommand_t final : public CSParamBase {
public:
	uint64_t ID = 0;
	MovePara TargetMovePara;
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("ID", ID);
		value.emplace("TargetMovePara", TargetMovePara.ToValueMap());
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "ID")
				ID = std::any_cast<uint64_t>(value["ID"]);
			if (it.first == "TargetMovePara") {
				auto temp = std::any_cast<CSValueMap>(value["TargetMovePara"]);
				TargetMovePara.FromValueMap(temp);
			}
		}
	}
};
namespace customize {
	class Position final : public CSParamBase {
	public:
		double longitude;
		double latitude;
		double altitude;
	public:
		virtual CSValueMap ToValueMap() override {
			CSValueMap value;
			value.emplace("longitude", longitude);
			value.emplace("latitude", latitude);
			value.emplace("altitude", altitude);
			return std::move(value);
		}

		virtual void FromValueMap(CSValueMap& value) override {
			for (auto& it : value) {
				if (it.first == "longitude")
					longitude = std::any_cast<double>(value["longitude"]);
				if (it.first == "latitude")
					latitude = std::any_cast<double>(value["latitude"]);
				if (it.first == "altitude")
					altitude = std::any_cast<double>(value["altitude"]);
			}
		}
	};

	class WayPoint final : public CSParamBase {
	public:
		customize::Position point;
		uint16_t type;
		double speed;
	public:
		virtual CSValueMap ToValueMap() override {
			CSValueMap value;
			value.emplace("point", point.ToValueMap());
			value.emplace("type", type);
			value.emplace("speed", speed);
			return std::move(value);
		}

		virtual void FromValueMap(CSValueMap& value) override {
			for (auto& it : value) {
				if (it.first == "point") {
					auto temp = std::any_cast<CSValueMap>(value["point"]);
					point.FromValueMap(temp);
				}
				if (it.first == "type")
					type = std::any_cast<uint16_t>(value["type"]);
				if (it.first == "speed")
					speed = std::any_cast<double>(value["speed"]);
			}
		}
	};
};
class ReturnCommand_t final : public CSParamBase {
public:
	uint64_t ID = 0;
	double ReturnLon;
	double ReturnLat;
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("ID", ID);
		value.emplace("ReturnLon", ReturnLon);
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "ID")
				ID = std::any_cast<uint64_t>(value["ID"]);
			if (it.first == "ReturnLon")
				ReturnLon = std::any_cast<double>(value["ReturnLon"]);
			if (it.first == "ReturnLat")
				ReturnLat = std::any_cast<double>(value["ReturnLat"]);
		}
	}
};

class LaunchAircraftCommand_t final : public CSParamBase {
public:
	enum CmdType :uint16_t {
		None,				//无
		LaunchMissile,		//发弹
		Interference		//干扰
	};
	uint64_t ID = 0;
	uint16_t Type;
	AttackTargetCommand_t AttackTargetCommand;
	InterferenceCommand_t InterferenceCommand;
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("ID", ID);
		value.emplace("Type", Type);
		value.emplace("AttackTargetCommand", AttackTargetCommand.ToValueMap());
		value.emplace("InterferenceCommand", InterferenceCommand.ToValueMap());
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "ID")
				ID = std::any_cast<uint64_t>(value["ID"]);
			if (it.first == "Type")
				Type = std::any_cast<uint16_t>(value["Type"]);
			if (it.first == "AttackTargetCommand") {
				auto temp = std::any_cast<CSValueMap>(value["AttackTargetCommand"]);
				AttackTargetCommand.FromValueMap(temp);
			}
			if (it.first == "InterferenceCommand") {
				auto temp = std::any_cast<CSValueMap>(value["InterferenceCommand"]);
				InterferenceCommand.FromValueMap(temp);
			}
		}
	}
};

//class RouteCommand_t final : public CSParamBase {
//public:
//	uint64_t ID = 0;
//	std::vector<customize::WayPoint> airwaypath;
//public:
//	virtual CSValueMap ToValueMap() override {
//		CSValueMap value;
//		value.emplace("ID", ID);
//		value.emplace("airwaypath", ToArray(CSParamBase::ToValueMaps(airwaypath)));
//		return std::move(value);
//	}
//
//	virtual void FromValueMap(CSValueMap& value) override {
//		for (auto& it : value) {
//			if (it.first == "ID")
//				ID = std::any_cast<uint64_t>(value["ID"]);
//			if (it.first == "airwaypath") {
//				auto temp = FromArray<CSValueMap>(value["airwaypath"]);
//				airwaypath = CSParamBase::ToRawVector<customize::WayPoint>(temp);
//			}
//		}
//	}
//};

class LandingCommand_t final : public CSParamBase {
public:
	uint64_t ID = 0;
	customize::Position position;
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("ID", ID);
		value.emplace("position", position.ToValueMap());
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "ID")
				ID = std::any_cast<uint64_t>(value["ID"]);
			if (it.first == "position") {
				auto temp = std::any_cast<CSValueMap>(value["position"]);
				position.FromValueMap(temp);
			}
		}
	}
};

// AttitudeAngle 
// AttitudeAngle
class AttitudeAngle final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("pitch", pitch);
		value.emplace("roll", roll);
		value.emplace("yaw", yaw);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "pitch")
				pitch = std::any_cast<double>(it.second);
			if (it.first == "roll")
				roll = std::any_cast<double>(it.second);
			if (it.first == "yaw")
				yaw = std::any_cast<double>(it.second);
		}
	}

public:
	// pitch
	// 俯仰角
	double pitch;
	// roll
	// 滚转角
	double roll;
	// yaw
	// 偏转角
	double yaw;
};
// ECEFVelocity 
// ECEFVelocity
class ECEFVelocity final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("vx", vx);
		value.emplace("vy", vy);
		value.emplace("vz", vz);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "vx")
				vx = std::any_cast<double>(it.second);
			if (it.first == "vy")
				vy = std::any_cast<double>(it.second);
			if (it.first == "vz")
				vz = std::any_cast<double>(it.second);
		}
	}

public:
	// vx
	// x轴速度
	double vx;
	// vy
	// y轴速度
	double vy;
	// vz
	// z轴速度
	double vz;
};


// EntityMotionInfo 
// EntityMotionInfo
class EntityMotionInfo final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("AttitudeInfo", AttitudeInfo.ToValueMap());
		value.emplace("ECEFVelocity", ECEFVelocity.ToValueMap());
		value.emplace("PositionInfo", PositionInfo.ToValueMap());
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "AttitudeInfo") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				AttitudeInfo.FromValueMap(temp);
			}
			if (it.first == "ECEFVelocity") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				ECEFVelocity.FromValueMap(temp);
			}
			if (it.first == "PositionInfo") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				PositionInfo.FromValueMap(temp);
			}
		}
	}

public:
	// AttitudeInfo
	// 角度姿态信息
	AttitudeAngle AttitudeInfo;
	// ECEFVelocity
	// 地心坐标系速度
	ECEFVelocity ECEFVelocity;
	// PositionInfo
	// 位置信息
	customize::Position PositionInfo;
};

// EntityOutputInfo 
// EntityOutputInfo
class EntityOutputInfo final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("entity_force_side", entity_force_side);
		value.emplace("entity_id", entity_id);
		value.emplace("entity_motion_state", entity_motion_state.ToValueMap());
		value.emplace("entity_state", entity_state);
		std::vector<std::any> t_entity_type_vec;
		for (auto pp : entity_type_vec) {
			t_entity_type_vec.emplace_back(pp);
		}
		value.emplace("entity_type_vec", t_entity_type_vec);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "entity_force_side")
				entity_force_side = std::any_cast<uint16_t>(it.second);
			if (it.first == "entity_id")
				entity_id = std::any_cast<uint64_t>(it.second);
			if (it.first == "entity_motion_state") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				entity_motion_state.FromValueMap(temp);
			}
			if (it.first == "entity_state")
				entity_state = std::any_cast<uint16_t>(it.second);
			if (it.first == "entity_type_vec") {
				entity_type_vec.clear();
				auto va = std::any_cast<std::vector<std::any>>(it.second);
				for (auto pa : va) {
					auto ppa = std::any_cast<std::string>(pa);
					entity_type_vec.emplace_back(ppa);
				}
			}
		}
	}

public:
	// entity_force_side
	// 实体从属势力
	uint16_t entity_force_side;
	// entity_id
	// 实体ID
	uint64_t entity_id;
	// entity_motion_state
	// 实体运动状态
	EntityMotionInfo entity_motion_state;
	// entity_state
	// 实体存活状态
	uint16_t entity_state;
	// entity_type_vec
	// 实体类型列表
	std::vector<std::string> entity_type_vec;
};


// AirLockInteractMsg
// AirLockInteractMsg
class AirLockInteractMsg final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("publisher_id", publisher_id);
		value.emplace("publisher_location", publisher_location.ToValueMap());
		value.emplace("receiver_id", receiver_id);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "publisher_id")
				publisher_id = std::any_cast<uint64_t>(it.second);
			if (it.first == "publisher_location") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				publisher_location.FromValueMap(temp);
			}
			if (it.first == "receiver_id")
				receiver_id = std::any_cast<uint64_t>(it.second);
		}
	}

public:
	// publisher_id
	uint64_t publisher_id;
	// publisher_location
	customize::Position publisher_location;
	// receiver_id
	uint64_t receiver_id;
};








// 模型自定义数据结构
// 飞机信息
enum class PlaneState {
	FLY = 0,       //飞行
	DETECTED = 1,  //侦测到目标
	ATTACKING = 2, //正在攻击
	SUCCESE = 3,   //攻击成功
	RETURN = 4,    //返航
	DEAD = 5       //死亡
};
class PlaneInfo final : public CSParamBase {
	// 继承CSParamBase后需自行实现以下两个方法
	// 以便于模型内部使用
public:
	// 通过 CSParamBase 继承
	virtual CSValueMap ToValueMap() override {
		CSValueMap value = {
		  { "State", (uint16_t)state },
		  { "Position", position.ToValueMap() },
		  { "TaregtID", taregt_id },
		  { "TargetPosition", target_position.ToValueMap() }
		};
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		// 系统内置数据类型直接使用FromValueMap等接口进行转换
		for (auto& it : value) {
			if (it.first == "Position")
				position.FromValueMap(std::any_cast<CSValueMap>(value["Position"]));
			if (it.first == "State")
				state = (PlaneState)(std::any_cast<uint16_t>(value["State"]));
			if (it.first == "TaregtID")
				taregt_id = std::any_cast<uint64_t>(value["TaregtID"]);
			if (it.first == "TargetPosition")
				target_position.FromValueMap(std::any_cast<CSValueMap>
					(value["TargetPosition"]));
		}
	}

private:
	CSVector3D position;	// 飞机位置
	PlaneState state = PlaneState::FLY; // 飞机状态
	uint64_t taregt_id; // 目标ID
	CSVector3D target_position; // 目标位置

};
// 基地信息
enum class BaseCommand {
	FLY = 0,      //起飞
	ATTACK = 1,	  //攻击
	RETURN = 2   //返航
};
class BaseInfo final : public CSParamBase {
	// 继承CSParamBase后需自行实现以下两个方法
	// 以便于模型内部使用
public:
	// 通过 CSParamBase 继承
	virtual CSValueMap ToValueMap() override {
		CSValueMap value = {
		  { "Command", (uint16_t)state },
		  { "Position", position.ToValueMap() },
		  { "TargetID", target_id},
		  { "TargetPosition", target_position.ToValueMap()}
		};
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		// 系统内置数据类型直接使用FromValueMap等接口进行转换
		for (auto& it : value) {
			if (it.first == "Position")
				position.FromValueMap(std::any_cast<CSValueMap>(value["Position"]));
			if (it.first == "Command")
				state = (BaseCommand)(std::any_cast<uint16_t>(value["Command"]));
			if (it.first == "TargetID")
				target_id = std::any_cast<uint64_t>(value["TargetID"]);
			if (it.first == "TargetPosition")
				target_position.FromValueMap(std::any_cast<CSValueMap>
					(value["TargetPosition"]));
		}
	}
private:
	CSVector3D position;	// 基地位置
	BaseCommand state = BaseCommand::FLY; // 基地指令
	uint64_t target_id;    // 目标ID
	CSVector3D target_position; // 目标位置
};
// 目标信息
enum class TargetState {
	ALIVE = 0,   //存活
	DEAD = 1	 //死亡
};
class TargetInfo final : public CSParamBase {
	// 继承CSParamBase后需自行实现以下两个方法
	// 以便于模型内部使用
	// 通过 CSParamBase 继承
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value = {
		  { "State", (uint16_t)state },
		  { "Position", position.ToValueMap() },
		  { "ID", id },
		  { "MissileID", missile_id }
		};
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		// 系统内置数据类型直接使用FromValueMap等接口进行转换
		for (auto& it : value) {
			if (it.first == "Position") {
				position.FromValueMap(std::any_cast<CSValueMap>(value["Position"]));
			}
			if (it.first == "State") {
				state = (TargetState)(std::any_cast<uint16_t>(value["State"]));
			}
			if (it.first == "ID") {
				id = std::any_cast<uint64_t>(value["ID"]);
			}
			if (it.first == "MissileID") {
				missile_id = std::any_cast<uint64_t>(value["MissileID"]);
			}
		}
	}

private:
	CSVector3D position;	// 目标位置
	TargetState state = TargetState::ALIVE; // 目标状态
	uint64_t id; // 目标ID
	uint64_t missile_id; // 导弹ID
};
// 导弹信息
enum class MissileState {
	FLY = 0,     // 正在追击
	SUCCESE = 1  // 击毁
};
class MissileInfo final : public CSParamBase {
	// 继承CSParamBase后需自行实现以下两个方法
	// 以便于模型内部使用
public:
	// 通过 CSParamBase 继承
	virtual CSValueMap ToValueMap() override {
		CSValueMap value = {
		  { "State", (uint16_t)state },
		  { "Position", position.ToValueMap() },
		  { "ID", id },
		  { "TargetID", target_id }
		};
		return std::move(value);
	}

	virtual void FromValueMap(CSValueMap& value) override {
		// 系统内置数据类型直接使用FromValueMap等接口进行转换
		for (auto& it : value) {
			if (it.first == "Position")
				position.FromValueMap(std::any_cast<CSValueMap>(value["Position"]));
			if (it.first == "State")
				state = (MissileState)(std::any_cast<uint16_t>(value["State"]));
			if (it.first == "ID")
				id = std::any_cast<uint64_t>(value["ID"]);
			if (it.first == "TargetID")
				target_id = std::any_cast<uint64_t>(value["TargetID"]);
		}
	}
private:
	CSVector3D position;	// 目标位置
	MissileState state = MissileState::FLY;  // 导弹状态
	uint64_t id;          // 导弹ID
	uint64_t target_id;   // 目标ID
};
class OtherVia {
public:
	double time = 0.0;
	double init_yaw = 0.0;
	double init_roll = 0.0;
	double init_pitch = 0.0;
	double init_altitude = 0.0;
	double fCmdObliqueDeg = 0.0;
	uint64_t YactionID = 0;
	uint64_t YtacticID = 0;
	bool radar_state = 0;
	bool missile_state = 0;
	bool radar_flag = 0;
	bool missile_flag = 0;
	bool isfire = 0;
	bool single_flag = false;
	std::vector<AirLockInteractMsg> MflagList;
	//240320new
	ECEFVelocity init_speed;
	double init_xt = 0.0;
	double init_zt = 0.0;
	double init_xa = 0.0;
	double init_za = 0.0;
	bool missile_flag_wing = false;
	bool missile_flag_enemy = false;
	EntityOutputInfo A_Info, Y_Info, T_Info, TY_Info;
	uint64_t tacticID = 0;
};
// AirGuideMsg
// AirGuideMsg
class AirGuideMsg final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("guide_target_position", guide_target_position.ToValueMap());
		value.emplace("publisher_id", publisher_id);
		value.emplace("receiver_id", receiver_id);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "guide_target_position") {
				auto temp = std::any_cast<CSValueMap>(it.second);
				guide_target_position.FromValueMap(temp);
			}
			if (it.first == "publisher_id")
				publisher_id = std::any_cast<uint64_t>(it.second);
			if (it.first == "receiver_id")
				receiver_id = std::any_cast<uint64_t>(it.second);
		}
	}

public:
	// guide_target_position
	customize::Position guide_target_position;
	// publisher_id
	uint64_t publisher_id;
	// receiver_id
	uint64_t receiver_id;
};

// EntityDamageInfo
// EntityDamageInfo
class EntityDamageInfo final : public CSParamBase {
public:
	virtual CSValueMap ToValueMap() override {
		CSValueMap value;
		value.emplace("damage_percent", damage_percent);
		value.emplace("is_effective_hit", is_effective_hit);
		value.emplace("target_id", target_id);
		value.emplace("target_type", target_type);
		value.emplace("weapon_id", weapon_id);
		value.emplace("weapon_type", weapon_type);
		return value;
	}

	virtual void FromValueMap(CSValueMap& value) override {
		for (auto& it : value) {
			if (it.first == "damage_percent")
				damage_percent = std::any_cast<double>(it.second);
			if (it.first == "is_effective_hit")
				is_effective_hit = std::any_cast<bool>(it.second);
			if (it.first == "target_id")
				target_id = std::any_cast<uint64_t>(it.second);
			if (it.first == "target_type")
				target_type = std::any_cast<std::string>(it.second);
			if (it.first == "weapon_id")
				weapon_id = std::any_cast<uint64_t>(it.second);
			if (it.first == "weapon_type")
				weapon_type = std::any_cast<std::string>(it.second);
		}
	}

public:
	// damage_percent
	double damage_percent;
	// is_effective_hit
	bool is_effective_hit;
	// target_id
	uint64_t target_id;
	// target_type
	std::string target_type;
	// weapon_id
	uint64_t weapon_id;
	// weapon_type
	std::string weapon_type;
};


class missile_output {
public:
	EntityDamageInfo output_damage_msg;
	AirLockInteractMsg output_lock_interact_msg;
	EntityOutputInfo output_entity_output_info;
};
class output_params {
public:
	output_params() :tacticID(0), actionID(0), order_valid(false),
		order_tactic(0), order_radar(false), order_fire(false),
		order_accept(false), FireControl(false), MissileNum(0), launch(false), Fuel(0.0), ID(0) {};
	AirGuideMsg GuideMsg;
	EntityOutputInfo PlaneInfo;
	uint64_t tacticID;
	uint64_t actionID;
	bool order_valid;
	uint64_t order_tactic;
	bool order_radar;
	bool order_fire;
	EntityOutputInfo order_target;
	bool order_accept;
	std::vector<EntityOutputInfo> detected_targets;
	std::vector<EntityOutputInfo> detected_missile;
	bool FireControl;
	uint64_t MissileNum;
	bool launch;
	EntityOutputInfo Target_info;
	std::vector<missile_output> missiles;
	double Fuel;
	uint64_t ID = 0;
	ManeuverCmd Beh_outinfo_;
	uint64_t leader_tacticID;
	bool terminated;
	std::vector<uint64_t> survive_id;
	std::vector<output_params> object_params;
};
enum class MODELTYPE {
	COMBINNATION, MISSILE
};
class updata_params {
	//~updata_params() { attr = nullptr; }
public:
	uint64_t tacticid = 0;
	uint64_t actionid = 0;
	const char* attr = nullptr;
	double value;
	double ub;
	double lb;
	int end_condition_num = 0;
};
#endif // !CS_MODEL_STRUCT_H
