#include "radarSignature.h"
#include "receiver.h"
#include "Trans.h"
#include "datastructure.hpp"


#include <iostream>
#include <direct.h>
#include <fstream>


double radarSignature::GetSignatureValue(
    SignatureType aSig,
    EntityType aType,
    string TableName,
    double                    aTgtToXmtrAz,
    double                    aTgtToXmtrEl,
    double                    aTgtToRcvrAz,
    double                    aTgtToRcvrEl) {
    switch (aSig) {
    case defaultSig: {
        return 1000.0F;
        break;
    }
    case SigByType: {
        switch (aType)
        {
        case 1:
            return 0.5;
            break;
        case 2:
            return 1;
            break;
        case 3:
            return 6;
            break;
        case 4:
            return 40;
            break;
        case 5:
            return 100;
            break;
        case 6:
            return 0.02;
            break;
        case 7:
            return 2;
            break;
        case 8:
            return 10000;
            break;
        case 9:
            return 100;
            break;
        default:
            return 10000;
            break;
        }
    }
    case SigByTable: {
        //mono
        double el = aTgtToXmtrEl;
        double az = aTgtToXmtrAz;


        string namet = TableName;
        std::string tablepath = "..//extern//ObjectSignature//" + namet + ".txt";
        const char* path = tablepath.c_str();
        std::ifstream file(path);
        if (file) {
            std::string line;
            while (getline(file, line)) {
                //从line字符串中读取数据
                int len = line.length();
                std::string fuyang = line.substr(0, 15);
                std::string fangwei = line.substr(18, 15);
                std::string rcsString = line.substr(len - 15, 15);

                double fuyangValue = stod(fuyang);
                double fangweiValue = stod(fangwei);
                double rcsValue = stod(rcsString);
                if (abs(fuyangValue - el) < 5 && abs(fangweiValue - az) < 5) {
                    return rcsValue;
                }
            }
        }
    }
    }
}