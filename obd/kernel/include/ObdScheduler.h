// @(#) $Id: ObdScheduler.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdScheduler.h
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
#ifndef INCL_OBD_SCHEDULER_DEF_H
#define INCL_OBD_SCHEDULER_DEF_H

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdDbManager.h"
#include "ObdConfigApi.h"
#include "ObdDisp.h"
#include "IvrEvrApi.h"
#include "Ss7Util.h"
#include "OBDTemplateThreadPool.h"

extern pthread_mutex_t gDbMutex;

class ObdScheduler
{
   public:
      ObdScheduler ();
      ~ObdScheduler ();

      BOOLEAN Init (TEXT * pInstance);

      BOOLEAN DeInit ();
      //--------------  Campaign Functions -----------------
      BOOLEAN ScheduleCampaign (ObdCampaign & rCamp);
      BOOLEAN ReadKernelCfg ();
      BOOLEAN ReadConfigData();
      BOOLEAN GetCampaign (ObdCampaign & rCampaign);
      BOOLEAN GenerateEvr(ObdCampaign &, EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason Rsn);
      ObdDbManager mObdDbMgr;
      TSpecificFunctor<ObdScheduler> mTTSpool;
      void TtsWorker(void* arg);
   protected:
      void SetFilePaths ();
      BOOLEAN SendAlert(ObdCampInfo &, ObdAlertMsg &);

      //----------------- Config Params -------------------
      //TEXT     mProductHomePath[COAM_PATH_SIZE + 1];
      TEXT     mProductHomePath[TSS_MAX_PATH_LEN + 1];

      int mNodeId;
      int mInstanceId;

      //---------------------------------------------------
      IvrEvrApi    mIvrEvrApi;
      ObdQueApi    mObdQueApi;
      ObdConfigApi mObdCfgApi;
};

#endif
