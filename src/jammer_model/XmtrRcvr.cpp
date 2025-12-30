#include "XmtrRcvr.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include "UTMath.h"

using namespace std;




// =================================================================================================
//virtual
// XmtrRcvr::~XmtrRcvr()
// {
//    //delete mAttenuationPtr;
//    //delete mPropagationPtr;
//    //delete mAuxDataPtr;
//    for (unsigned int i = 0; i < EM_Types::cPOL_COUNT; ++i)
//    {
//       AntennaPatternList::iterator apli = mPatternTables[i].begin();
//       for (; apli != mPatternTables[i].end(); ++apli)
//       {
//          delete((*apli).first);
//       }
//    }
// }




// =================================================================================================
//! Return the list of antenna patterns for a specified polarization.
//! @param aPolarization The polarization for whose antenna patterns are being requested.
//! @returns The pointer to the vector of the associated antenna pattern list.
//! @note The return value is zero for non-default polarization if no pattern was explicitly loaded.
//! @note This method was created to allow External Services access to the antenna patterns. It should not be considered
//! part of the public interface as it is exposing data that was once 'private'. Use at your own risk.
//const XmtrRcvr::AntennaPatternList* XmtrRcvr::GetAntennaPatternList(EM_Types::Polarization aPolarization) const
//{
//    // Always return list for default polarization.
//    // For other polarizations, return list only if explicitly loaded.
//    if (aPolarization == EM_Types::cPOL_DEFAULT ||
//        mUsedExplicitPolarization[aPolarization])
//    {
//        return &mPatternTables[aPolarization];
//    }
//    return nullptr;
//}

