// @(#) $Id: ObdUtil.h,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdUtil.h
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : Roopa A M                                 24-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_UTIL_DEF_H
#define INCL_OBD_UTIL_DEF_H

#include "ObdConstDef.h"
#include "ObdLimits.h"
#include "ObdStructs.h"
#include "IvrStructs.h"
//#include "BillingStructs.h"
//#include "BillingApi.h"
#include "ctrace.h"

class ObdUtil
{
   public:
      static BOOLEAN    msKeepRunning;
      static INT32      msSignal;

      // load required signal for the processes
      static void LoadSignals();

      static INT32 GetSignalNo();

      // load required signal for the processes
      static void HandleSignal(int sig);

      // Returns status whether process should continue or not
      static BOOLEAN KeepRunning();

      static void ResetKeepRunning();

      static void ProcessToExit();

      // Returns status whether process should  reload config
      static BOOLEAN ReloadConfig();

      // Reset config reload status
      static void ResetConfigFlag();

      // Returns the config error string 
      static TEXT* GetConfigError(const ConfigReturn lCfgRet);

      // Returns status whether process should check trace variable
      static BOOLEAN CheckTrace();

      // Reset config trace variable
      static void ResetTraceFlag();

      // Recreate the Queue on Error 
      static BOOLEAN ReCreateMsgQueue(MsgQueue& queue, const key_t key);

      //Handle Queue Create Error
      static BOOLEAN HandleQueueCreateError(msgQueueError err, 
            MsgQueue&     queue);

      // Handle Queue Read Error
      static BOOLEAN HandleQueueReadError(msgQueueError err, 
            MsgQueue&     queue);

      // Handle Queue Write Error
      static BOOLEAN HandleQueueWriteError(msgQueueError err, 
            MsgQueue&     queue, 
            void*         ptr, 
            INT16&        size, 
            int           mtype, 
            modeOption    mode = BLOCKING);

      static TEXT* ConvertQueErrToStr(const msgQueueError queErr);

      static TEXT* ConvertCampTypeToStr (const int);

      static void getCurrentTime( struct tm *lcurrentTime );

      static TEXT* ConvertCampStatusToStr (EnumObdCampStatus);

      static TEXT* ConvertClientStatusToStr (EnumObdClientStatus);

      static TEXT* ConvertPoolCategoryToStr (EnumObdQuotaType category);

      static TEXT* ConvertAlertModeToStr (EnumObdAlertMode);

      static TEXT* ConvertAlertEvtToStr (EnumObdAlertEvt);

      static TEXT* ConvertQuotaIntervalToStr (EnumObdQuotaInterval);

   protected:
      static BOOLEAN    msSigCfg;
      static BOOLEAN    msSigTrc;
};

#endif
