// @(#) $Id: ObdAlertMsgHdlr.h,v 1.1.4.2 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdAlertMsgHdlr.h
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
// Originated : Prajwals                                   15-NOV-2013
//----------------------------------------------------------------------

#ifndef INCL_OBD_ALERT_MSG_HDLR_H
#define INCL_OBD_ALERT_MSG_HDLR_H

#include "ObdConstDef.h"
#include "ObdStructs.h"
#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdDbManager.h"
#include "GgiStructs.h"

#define OBD_CLIENT_ALERT_DET_KEY_SIZE 25
#define OBD_ALERT_EVT_DET_KEY_SIZE    10
#define MAX_DB_NAME_LEN 20

typedef HashTable<TEXT, OBD_CLIENT_ALERT_DET_KEY_SIZE, ObdClientAlertInfo> ObdClientAlertDetHash;
typedef HashTable<TEXT, OBD_ALERT_EVT_DET_KEY_SIZE, ObdSmsAlertInfo> ObdSmsAlertDetHash;



class ObdAlertMsgHdlr
{
   public:
      ObdAlertMsgHdlr();

      ~ObdAlertMsgHdlr();

      BOOLEAN     Init();

      void        DeInit();

      
      BOOLEAN     ReloadConfig ();

      BOOLEAN     LoadClientAlertInfo();

      BOOLEAN     LoadSmsAlertInfo();

      BOOLEAN     ReadRequest();

      BOOLEAN     GetClientDet();

      BOOLEAN     GetSmsAlertDet();
      
      BOOLEAN     PopulateGgiMsg();
      
      BOOLEAN     SendSms();
      
      BOOLEAN     ProcessRequest();

      BOOLEAN     FormatSms();
      
      BOOLEAN     GenerateEvr(EnumIvrCause Cause);
      BOOLEAN ReadKernelCfg ();
      BOOLEAN ReadConfigData();
   private:

      BOOLEAN     CreateIPC();

      ObdClientAlertInfo          *mpObdCAInfoPtr;

      ObdClientAlertInfo          mObdClientAlertInfo;

      ObdClientAlertDetHash       mObdCADetHash;

      ObdSmsAlertInfo             *mpObdAlertMsgHashInfo;

      ObdSmsAlertDetHash          mObdSADetHash;

      ObdDbManager                mObdDbManager;
     
      ObdAlertMsg                 mAlertMsg;
      
      ObdSmsAlertInfo             mObdSmsAlertInfo;

      GgiGenMsg                   mGgiGenMsg;      

      ObdConfigApi                mObdConfigApi;

      ObdQueApi                   mObdQueApi;

      IvrEvrApi                   mIvrEvrApi;

      TEXT                        mGgiDbName[MAX_DB_NAME_LEN];
};

#endif

