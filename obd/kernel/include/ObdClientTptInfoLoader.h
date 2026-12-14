// @(#) $Id: ObdClientTptInfoLoader.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdClientTptInfoLoader.h
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION
//
// Originated : Divya K                                      26-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CLIENT_INFO_LOADER_DEF_H
#define INCL_OBD_CLIENT_INFO_LOADER_DEF_H

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "ObdThrottleMgr.h"

class ObdClientTptInfoLoader
{
   public:

      ObdClientTptInfoLoader();

      ~ObdClientTptInfoLoader();

      BOOLEAN        Init();

      BOOLEAN        LoadClientThrottleDet(UINT32& lClientId, INT16& lOpt);

      BOOLEAN        ReloadClientThrottleDet();

      BOOLEAN        DisplayClientDetails();

      const char*    GetVersion();

   private:

      ObdThrottleMgr      mObdThrottleMgr;
       ObdConfigApi        mObdConfigApi;
      ObdDbManager        mObdDbManager;
};

#endif
