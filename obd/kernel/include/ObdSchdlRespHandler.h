// @(#) $Id: ObdSchdlRespHandler.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME  ObdSchdlRespHandler.h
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
// Originated : Keerthini AB                                 07-JUN-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_SCHLD_RESP_DEF_H
#define INCL_OBD_SCHLD_RESP_DEF_H

#include "ObdConstDef.h"
#include "ObdUtil.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "IvrStructs.h"
#include "ObdQueApi.h"
#include "ObdThrottleMgr.h" 
#include "IvrEvents.h"
#include "IvrEvrApi.h"
#include "ObdChannelPool.h"

class ObdSchdlRespHandler
{
   public:

      ObdSchdlRespHandler();

      ~ObdSchdlRespHandler();

      BOOLEAN            Init();

      BOOLEAN            DeInit();

      BOOLEAN            CreateQueue();

      BOOLEAN            ReadResponse();

      BOOLEAN            ProcessResponse();

      BOOLEAN            GenerateEvr(ScheduleRsp& lScheduleRsp, EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason Rsn);

      UINT32             mClientId;

      UINT32             mCampId;

   
   private:
     
      ObdConfigApi       mObdCfgApi;

      ObdQueApi          mObdMsgQueApi;    

      ObdDbManager       mObdDbManager;

      ObdThrottleMgr     mObdThrottleMgr;

      ObdChannelPool     mObdChannelPool;

      ScheduleRsp        mScheduleRsp;

      IvrEvrApi          mIvrEvrApi;

      UINT32             mCalDuration;

      UINT32             mSetupDuration;

      UINT32             mQuotaSet;

      EnumIvrReason      mEnumIvrReason;

};

#endif
