#pragma once

#include "EM_Types.hpp"
#include "datastructure.hpp"

class radarSignature
{
    public:
    enum
    {
        cSIGNATURE_INDEX = 0          //!< Index of signature within WsfSignatureList (must be unique)
    };

    radarSignature() = default;
    ~radarSignature() = default;
    enum SignatureType
    {
        defaultSig,
        SigByType,
        SigByTable
    };

    double GetSignatureValue(
        SignatureType aSig,
        EntityType aType,
        std::string TableName,
        double                    aTgtToXmtrAz,
        double                    aTgtToXmtrEl,
        double                    aTgtToRcvrAz,
        double                    aTgtToRcvrEl);


    SignatureType mSignatureType = defaultSig;
    std::string TableName;
};
