// @(#) $Id: ObdCgiMsgHdlr.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdCgiMsgHdlr.h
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
// Originated : Roopa A M                                    23-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CGI_HDLR_H
#define INCL_OBD_CGI_HDLR_H

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdLimits.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "Timer.h"
//#include "ObdEvrApi.h"

#include "Ss7Util.h"

extern pthread_mutex_t gDbMutex;

class ObdCgiMsgHdlr
{
   public:
      ObdCgiMsgHdlr ();
      ~ObdCgiMsgHdlr ();

      BOOLEAN Init (TEXT * pInstance);

      BOOLEAN DeInit ();

      //BOOLEAN ReloadConfig ();

      //--------------  NI Push Functions -----------------
      ///BOOLEAN ScheduleCampaign (ObdCampaign & rCamp);

      //BOOLEAN GetCampaign (ObdCampaign & rCamp);

     // void UpdateModuleInstanceStatus ();

   protected:
      //void SetFilePaths ();

      //---------------------------------------------------
      //BOOLEAN UpdatePushReqHistory (Obd_SessionDetails & sessionTable);

      //----------------- Config Params -------------------
      //TEXT mProductHomePath[COAM_PATH_SIZE + 1];

      //int mNodeId;
      //int mInstanceId;

      //ObdQueApi    mObdQueApi;
      //ObdConfigApi mObdCfgApi;
      //ObdDbManager mObdDbMgr;

      //ObdCampaign mCampMsg;
};

