// @(#) $Id: ObdDisp.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdDisp.h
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
// Originated : Divya K                                      08-MAY-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_DISP_DEF_H
#define INCL_OBD_DISP_DEF_H

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "ObdThrottleMgr.h"
#include "ObdScheduler.h"
#include "ObdPriorityInt.h"
#include "IvrEvrApi.h"
#include  "IvrEvents.h"
#include <math.h>

class ObdDisp
{
   public:

      ObdDisp();

      ~ObdDisp();

      const char*    GetVersion();

      BOOLEAN        Init();

      BOOLEAN        FetchReq(UINT32&, ObdScheduleReq&, BOOLEAN& Exit,ObdTTSText&   lObdTTSText);

      BOOLEAN        ProcessReq(ObdScheduleReq&);

      BOOLEAN        StartCampDisp(UINT32& campId, UINT32 clientId,ObdTTSText&   lObdTTSText);
   private:

      BOOLEAN             CreateIPC();

      //BOOLEAN             CheckThrottle(ObdClientTptInfo&);
      BOOLEAN             CheckThrottle(ObdScheduleReq&);

      BOOLEAN             ValidateCampInfo(ObdScheduleReq&);

      //BOOLEAN             ValidateQuota(ObdScheduleReq&);
      INT16               ValidateQuota(ObdScheduleReq&);

      BOOLEAN             UpdateCampStatus(UINT32& CampId, EnumObdCampStatus Status, int ErrId, ObdScheduleReq&);

      BOOLEAN             UpdateSchStatus(ObdScheduleReq& lObdScheduleReq, EnumScheduleStatus Status, int ErrCode);

      BOOLEAN             SendToIvr(ObdScheduleReq& lObdScheduleReq);

      BOOLEAN             GenerateEvr(ObdScheduleReq& lObdScheduleReq, EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason);
      BOOLEAN             SendAlert(ObdScheduleReq& lObdScheduleReq, EnumObdAlertEvt AlertEvt);

      BOOLEAN             UpdateDlInPrg(UINT32& campId, int status);

      BOOLEAN             Reschedule(ObdScheduleReq& lObdScheduleReq);

      ObdThrottleMgr      mObdThrottleMgr;

      ObdDbManager        mObdDbManager;

      ObdConfigApi        mObdConfigApi;

      ObdScheduleReq      mObdScheduleReq;

      ObdPriorityInt        mObdChannApi;

      ObdQueApi           mObdQueApi;

      IvrEvrApi           mIvrEvrApi;

      INT32               mChannelNo;

      INT16               mFCount;

      UINT32              mCampAvgDuration;

      CampDet             mCampDet;

      INT32               mCInUQ;

      INT32               mAvgTime;
};

#endif
