static const char* id="@(#) $Id: ObdClientAlrtMgr.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//--------------------------------------------------------------
//    NAME
//  clientManager.cc
//
// COPYRIGHT
// BITL -- Copyright (C) 2001 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
// Originated : Roopa A M                    Dated :01-JUL-2013   
//-------------------------------------------------------------
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sched.h>
#include "ObdClientAlrtMgr.h"

extern CTrace gTrace;
extern TEXT gLogText[MAX_LOG_TEXT_LEN + 1];
extern TEXT gProcessName[MAX_PROCESS_NAME + 1];

//-------------------------------------------------------------
// METHOD
//  NAME       : ObdClientAlrtMgr
//  DESCRIPTION:
//  PARAMETER  : None
//  RETURN     : BOOLEAN   
//-------------------------------------------------------------
ObdClientAlrtMgr::ObdClientAlrtMgr()
{
}

//-------------------------------------------------------------
// METHOD
// NAME        : ~ObdClientAlrtMgr
// DESCRIPTION :
// PARAMETER   : None   
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdClientAlrtMgr::~ObdClientAlrtMgr()
{
	 this->DeInit(); 
}

//-------------------------------------------------------------
// METHOD
// NAME        : Init
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::Init()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN];

   if (false == ReadConfig())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ReadConfig failed");
      TERR(gTrace, printf("%s: \33[31m%s\33[0m. Exiting...\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if (true != mObdCfgApi.Init ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
      "Obd CfgApi Initialization failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }
     if(false == mObdCfgApi.Init(mObdDbMgr, CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
  {
     sprintf(lLogText, "ConfigApi Initialization failed.");
     T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
     gLog.GenerateLog(GSYS04, lLogText);
     return false;
  }
   if (true != mObdQueApi.Init ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Obd MsgQueApi Initialization failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }
/*
   if (DB_NO_ERR != mObdDbMgr.Init())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbManager Init failed");
      TERR(gTrace, printf("%s: \33[31m%s\33[0m. Exiting...\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }
*/
   if (true != mThrottleMgr.Init ())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Throttle Manager Init failed");
      TERR(gTrace, printf("%s: \33[31m%s\33[0m. Exiting...\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReadConfig
// DESCRIPTION : Reads the Configuration files
// PARAMETERS  : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::ReadConfig ()
{
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReloadConfig
// DESCRIPTION : Reloads the Configuration
// PARAMETERS  : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::ReloadConfig ()
{
   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : DeInit
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void   
//-------------------------------------------------------------
void ObdClientAlrtMgr::DeInit()
{
}

//-------------------------------------------------------------
// METHOD
// NAME        : SendAlert                
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::SendAlert (ObdClientInfo & lClientInfo, ObdAlertMsg & lAlertMsg)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending Alert CID:%d AlrtEvt:%s[%d]\n", 
         lClientInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lAlertMsg.alert_evt);
   T(gTrace, printf("%s: \33[32m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT37, lLogText);

   if ((lClientInfo.alertMode & OBD_ALERT_SMS) && (lClientInfo.alertMode & OBD_ALERT_MAIL))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending SMS and E-MAIL Alert "
            "CID:%d AlrtEvt:%s[%d] Msisdn:%s Mail:%s",
            lClientInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt),
            lAlertMsg.alert_evt, lClientInfo.msisdn, lClientInfo.email);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT38, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   else if (lClientInfo.alertMode & OBD_ALERT_SMS)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending SMS Alert CID:%d AlrtEvt:%s[%d] Msisdn:%s", 
            lClientInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), 
            lAlertMsg.alert_evt, lClientInfo.msisdn);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT39, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   else if (lClientInfo.alertMode & OBD_ALERT_MAIL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending E-MAIL Alert CID:%d AlrtEvt:%s[%d] Mail:%s", 
            lClientInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt),
            lAlertMsg.alert_evt, lClientInfo.email);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT40, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   //if (lClientInfo.alertMode & OBD_ALERT_IVR)

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleAccountDeleteAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleAccountDeleteAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes   lDbErr;
   ObdAlertMsg    lAlertMsg;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT32         lDelFlg = 0;

   if (lClientInfo.alertEvt[OBD_ALERT_ACCOUNT_DELETION] ==  '1' && 
         lClientInfo.alertFlg[OBD_CLIENT_FLG_ACCNT_DELETION] == '0')
   {
      lClientInfo.alertEvt[OBD_ALERT_ACCOUNT_DELETION] = '0';
      lClientInfo.alertFlg[OBD_CLIENT_FLG_ACCNT_DELETION] = '1';

      lDbErr = mObdDbMgr.ObdCheckAccntDeletion (lClientInfo, lDelFlg);

      snprintf (lLogText, MAX_LOG_TEXT_LEN, 
            "\33[33mCLIENT ACCOUNT DELETION Alert\33[0m CID:%d AlrtEvt:%s-%d "
            "Created:%02d/%02d/%04d %02d:%02d:%02d Activation:%02d/%02d/%04d %02d:%02d:%02d "
            "Expiry:%02d/%02d/%04d %02d:%02d:%02d", lClientInfo.clientId, 
            lClientInfo.alertEvt, OBD_ALERT_ACCOUNT_DELETION,
            lClientInfo.createdDate.tm_mday, lClientInfo.createdDate.tm_mon + 1,
            lClientInfo.createdDate.tm_year + 1900, lClientInfo.createdDate.tm_hour,
            lClientInfo.createdDate.tm_min, lClientInfo.createdDate.tm_sec,
            lClientInfo.activationDate.tm_mday, lClientInfo.activationDate.tm_mon + 1,
            lClientInfo.activationDate.tm_year + 1900, lClientInfo.activationDate.tm_hour,
            lClientInfo.activationDate.tm_min, lClientInfo.activationDate.tm_sec,
            lClientInfo.expiryDate.tm_mday, lClientInfo.expiryDate.tm_mon + 1, 
            lClientInfo.expiryDate.tm_year + 1900, lClientInfo.expiryDate.tm_hour, 
            lClientInfo.expiryDate.tm_min, lClientInfo.expiryDate.tm_sec);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(OBD_ALRT18, lLogText);

      if(lDelFlg)
      {
         memset(&lAlertMsg, 0, sizeof(lAlertMsg));

         lAlertMsg.clientId = lClientInfo.clientId;
         lAlertMsg.maxIndex = 4;
         lAlertMsg.alert_evt = OBD_ALERT_ACCOUNT_DELETION;
         lAlertMsg.noti_type = lClientInfo.alertMode;

         sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
         strftime(lAlertMsg.param[1], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.createdDate);
         strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.activationDate);
         strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.expiryDate);

         if (true != SendAlert (lClientInfo, lAlertMsg))
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CLIENT ACCOUNT DELETION Alert Failed CID:%d", 
                  lClientInfo.clientId);
            TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT19, lLogText);
            return false;
         }
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleAccountCreateAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleAccountCreateAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes   lDbErr;
   ObdAlertMsg    lAlertMsg;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lDbErr = mObdDbMgr.ObdCheckAccntCreation (lClientInfo);

   snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCLIENT ACCOUNT CREATION Alert CID:%d\33[0m "
         "Created:%02d/%02d/%04d %02d:%02d:%02d Activation:%02d/%02d/%04d %02d:%02d:%02d "
         "Expiry:%02d/%02d/%04d %02d:%02d:%02d", lClientInfo.clientId, 
         lClientInfo.createdDate.tm_mday, lClientInfo.createdDate.tm_mon + 1,
         lClientInfo.createdDate.tm_year + 1900, lClientInfo.createdDate.tm_hour,
         lClientInfo.createdDate.tm_min, lClientInfo.createdDate.tm_sec,
         lClientInfo.activationDate.tm_mday, lClientInfo.activationDate.tm_mon + 1,
         lClientInfo.activationDate.tm_year + 1900, lClientInfo.activationDate.tm_hour,
         lClientInfo.activationDate.tm_min, lClientInfo.activationDate.tm_sec,
         lClientInfo.expiryDate.tm_mday, lClientInfo.expiryDate.tm_mon + 1, 
         lClientInfo.expiryDate.tm_year + 1900, lClientInfo.expiryDate.tm_hour, 
         lClientInfo.expiryDate.tm_min, lClientInfo.expiryDate.tm_sec);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   //gLog.GenerateLog(OBD_ALRT16, lLogText);


   if (lClientInfo.alertEvt[OBD_ALERT_ACCOUNT_CREATION] == '1')
   {
      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      lAlertMsg.clientId = lClientInfo.clientId;
      lAlertMsg.maxIndex = 4;
      lAlertMsg.alert_evt = OBD_ALERT_ACCOUNT_CREATION;
      lAlertMsg.noti_type = lClientInfo.alertMode;
      sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
      strftime(lAlertMsg.param[1], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.createdDate);
      strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.activationDate);
      strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.expiryDate);

      if (true != SendAlert (lClientInfo, lAlertMsg))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CLIENT ACCOUNT CREATION Failed CID:%d", 
               lClientInfo.clientId);
         TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT17, lLogText);
         return false;
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleAccountRenewAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleAccountRenewAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes   lDbErr;
   ObdAlertMsg    lAlertMsg;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (true == lClientInfo.renewFlg)
   {
      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCLIENT ACCOUNT RENEW Alert CID:%d\33[0m "
            "RenewFlg:%d Expiry:%02d/%02d/%04d %02d:%02d:%02d", lClientInfo.clientId, 
            lClientInfo.renewFlg, lClientInfo.expiryDate.tm_mday, 
            lClientInfo.expiryDate.tm_mon + 1, lClientInfo.expiryDate.tm_year + 1900, 
            lClientInfo.expiryDate.tm_hour, lClientInfo.expiryDate.tm_min, 
            lClientInfo.expiryDate.tm_sec);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(OBD_ALRT14, lLogText);

      lDbErr = mObdDbMgr.ObdCheckAccntRenewal (lClientInfo);

      if (lClientInfo.alertEvt[OBD_ALERT_ACCOUNT_RENEWAL] == '1')
      {
         lAlertMsg.clientId = lClientInfo.clientId;
         lAlertMsg.maxIndex = 2;
         lAlertMsg.alert_evt = OBD_ALERT_ACCOUNT_RENEWAL;
         lAlertMsg.noti_type = lClientInfo.alertMode;

         sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
         strftime(lAlertMsg.param[1], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.expiryDate);

         if (true != SendAlert (lClientInfo, lAlertMsg))
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CLIENT ACCOUNT RENEW Alert Failed CID:%d", 
                  lClientInfo.clientId);
            TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT15, lLogText);
            return false;
         }
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleAccountExpiryAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleAccountExpiryAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes   lDbErr;
   ObdAlertMsg    lAlertMsg;
   INT16          lExpiryFlg = 0;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lDbErr = mObdDbMgr.ObdCheckAccntExpiry (lClientInfo, lExpiryFlg);

   if (lClientInfo.alertEvt[OBD_ALERT_ACCOUNT_EXPIRY] == '1' && lExpiryFlg)
   {
      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCLIENT ACCOUNT EXPIRY ALERT CID:%d\33[0m "
            "Expiry:%02d/%02d/%04d %02d:%02d:%02d", lClientInfo.clientId, 
            lClientInfo.expiryDate.tm_mday, lClientInfo.expiryDate.tm_mon + 1, 
            lClientInfo.expiryDate.tm_year + 1900, lClientInfo.expiryDate.tm_hour, 
            lClientInfo.expiryDate.tm_min, lClientInfo.expiryDate.tm_sec);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT12, lLogText);

      lAlertMsg.clientId = lClientInfo.clientId;
      lAlertMsg.maxIndex = 2;
      lAlertMsg.alert_evt = OBD_ALERT_ACCOUNT_EXPIRY;
      lAlertMsg.noti_type = lClientInfo.alertMode;

      sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
      strftime(lAlertMsg.param[1], 25, "%d-%b-%y %H:%M:%S", &lClientInfo.expiryDate);

      if (true != SendAlert (lClientInfo, lAlertMsg))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send ACCOUNT EXPIRY Alert Failed CID:%d", 
               lClientInfo.clientId);
         TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT13, lLogText);
         return false;
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleQuotaAddAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleQuotaAddAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes   lDbErr;
   ObdAlertMsg    lAlertMsg;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCLIENT QUOTA ADD ALERT CID:%d\33[0m AllocatedQ:%d "
         "AvailableQ:%d AddToCurQ:%d UpdateQuota:%d\n", lClientInfo.clientId, 
         lClientInfo.allocatedQuota, lClientInfo.availableQuota, lClientInfo.addToCurQuota,
         (lClientInfo.addToCurQuota + lClientInfo.availableQuota));
   T(gTrace, printf("%s: \33[32m%s\33[0m\n", gProcessName, lLogText););
   //gLog.GenerateLog(OBD_ALRT08, lLogText);

   if (lClientInfo.alertFlg[OBD_CLIENT_FLG_QUOTA_ADD] == '0')
      lClientInfo.alertFlg[OBD_CLIENT_FLG_QUOTA_ADD] = '1';

   //Add to Reset on ClientQuota Addition
   //lClientInfo.alertFlg[OBD_CLIENT_FLG_QUOTA] = '0';

   lDbErr = mObdDbMgr.ObdUpdateQuotaAdd (lClientInfo);

   if (DB_NO_ERR != lDbErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateQuotaAdd () CID:%d", 
            lClientInfo.clientId);
      TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT09, lLogText);
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "CLIENT QUOTA ADD Success CID:%d", lClientInfo.clientId);
   T (gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT10, lLogText);

   if (lClientInfo.alertEvt[OBD_ALERT_QUOTA_ADDED] == '1')
   {
      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      lAlertMsg.clientId = lClientInfo.clientId;
      lAlertMsg.maxIndex = 4;
      lAlertMsg.alert_evt = OBD_ALERT_QUOTA_ADDED;
      lAlertMsg.noti_type = lClientInfo.alertMode;

      sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
      sprintf(lAlertMsg.param[1], "%d", lClientInfo.allocatedQuota);
      sprintf(lAlertMsg.param[2], "%d", lClientInfo.availableQuota);
      sprintf(lAlertMsg.param[3], "%d", lClientInfo.addToCurQuota);

      if (true != SendAlert (lClientInfo, lAlertMsg))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CLIENT QUOTA ADD Alert Failed CID:%d", 
               lClientInfo.clientId);
         TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT11, lLogText);
         return false;
      }
   }

   #if 0
   ObdClientTptInfo lTptInfo;
   memset(&lTptInfo, 0, sizeof(lTptInfo));

   lDbErr = mObdDbMgr.GetClientTptDetails(lClientInfo.clientId, lTptInfo);

   if(lDbErr == DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d TC:[%d,%d] CAT:%d PR:%d AvQu:%ld CLI Det",
            lTptInfo.clientId, lTptInfo.totalChannels, lTptInfo.totalchannelsAllocated,
            lTptInfo.poolCategory, lTptInfo.priority, lTptInfo.availableQuota);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

      mThrottleMgr.InsertClientThrottleInfo(lClientInfo.clientId, lTptInfo, true);
      gLog.GenerateLog(OBD_ALRT31, lLogText);
   }
   #endif

   //mThrottleMgr.DisplayHashTable();

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleThresholdAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleThresholdAlrt (ObdClientInfo & lClientInfo)
{
   DbErrorCodes  lDbErr;
   ObdAlertMsg   lAlertMsg;
   float lCurPercentage = 0.0;
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   UINT32 lTmp = 0;

   if (lClientInfo.allocatedQuota != 0)
   {
      lTmp = (lClientInfo.allocatedQuota - lClientInfo.availableQuota);
      lCurPercentage = (float) ((lTmp * 100) / lClientInfo.allocatedQuota);

      snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCLIENT THRESHOLD ALERT\33[0m CID:%d AllocatedQ:%d "
            "AvailableQ:%d ThreshPer:%f CurrPer:%f\n", lClientInfo.clientId, lClientInfo.allocatedQuota, 
            lClientInfo.availableQuota, (float)lClientInfo.thresholdPercent, lCurPercentage);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(OBD_ALRT05, lLogText);
   }

   if (lCurPercentage >= (float)lClientInfo.thresholdPercent && 
         lClientInfo.alertFlg[OBD_CLIENT_FLG_THRESHOLD] == '0')
   {
      lClientInfo.alertFlg[OBD_CLIENT_FLG_THRESHOLD] = '1';

      snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[31mCLIENT THRESHOLD REACHED\33[0m."
            " CID:%d ThreshPer(%f):%f", lClientInfo.clientId, (float)lClientInfo.thresholdPercent, 
            lCurPercentage);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT06, lLogText);

      lDbErr = mObdDbMgr.ObdUpdateClientAlrtFlg (lClientInfo);

      if (DB_NO_ERR != lDbErr)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateClientAlrtFlg () CID:%d",
               lClientInfo.clientId);
         TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT22, lLogText);
         return false;
      }
      
      if (lClientInfo.alertEvt[OBD_ALERT_THRESHOLD_REACHED] == '1')
      {
         memset(&lAlertMsg, 0, sizeof(lAlertMsg));

         lAlertMsg.clientId = lClientInfo.clientId;
         lAlertMsg.alert_evt = OBD_ALERT_THRESHOLD_REACHED;
         lAlertMsg.noti_type = lClientInfo.alertMode;
         lAlertMsg.maxIndex = 4;
         sprintf(lAlertMsg.param[0], "%s", lClientInfo.clientName);
         sprintf(lAlertMsg.param[1], "%d", lClientInfo.allocatedQuota);
         sprintf(lAlertMsg.param[2], "%d", lClientInfo.availableQuota);
         sprintf(lAlertMsg.param[3], "%d", lClientInfo.thresholdPercent);

         if (true != SendAlert (lClientInfo, lAlertMsg))
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CLIENT THRESHOLD ALERT Failed CID:%d", 
                  lClientInfo.clientId);
            TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT07, lLogText);

            return false;
         }
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : ProcessAlert   
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::ProcessAlert(ObdClientInfo & lClientInfo)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf (lLogText, MAX_LOG_TEXT_LEN,
         "CID:%d AlocQ:%d AvaQ:%d AddQ:%d QIntrvl:%d QType:%d Pri:%d Status:%d "
         " AlrtEvt:%s AlrtMod:%d Percentg:%d Flg Rnw:%d Tz:%d gmt:%d Hol:%d",
         lClientInfo.clientId, lClientInfo.allocatedQuota, lClientInfo.availableQuota, 
         lClientInfo.addToCurQuota, lClientInfo.quotaResetIntr, lClientInfo.quotaType, 
         lClientInfo.clientPri, lClientInfo.clientStatus, lClientInfo.alertEvt, lClientInfo.alertMode, 
         lClientInfo.thresholdPercent, lClientInfo.renewFlg, lClientInfo.tzFlg, lClientInfo.gmtTzFlg, 
         lClientInfo.holidayFlg);
   T(gTrace, printf("%s: \33[32mCLIENT DETAILS:\33[0m %s\n", gProcessName, lLogText););
   //gLog.GenerateLog(OBD_ALRT04, lLogText);

   switch(lClientInfo.clientStatus)
   {
      case OBD_CLIENT_ACTIVE:
         {

            if(lClientInfo.thresholdPercent != 0)
               HandleThresholdAlrt (lClientInfo);

            if(lClientInfo.addToCurQuota > 0)
               HandleQuotaAddAlrt (lClientInfo);

            HandleAccountExpiryAlrt (lClientInfo);
            HandleAccountRenewAlrt (lClientInfo);
            HandleQuotaResetInterval (lClientInfo);
         }
         break;

      case OBD_CLIENT_CREATED:
         {

            HandleAccountCreateAlrt (lClientInfo);     
            break;
         }

      case OBD_CLIENT_DELETED:
         {
            HandleAccountDeleteAlrt (lClientInfo);
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Client Deleted "
                  "Discarding Alert Check CLNTID:%d", lClientInfo.clientId);
            T(gTrace, printf("%s: \33[31m %s\33[0m\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT20, lLogText);
            break;
         }

      case OBD_CLIENT_INACTIVE:
      case OBD_CLIENT_SUSPENDED:
      default:

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Inactive Client/Suspended "
               "Discarding Alert Check CLNTID:%d", lClientInfo.clientId);
         T(gTrace, printf("%s: \33[31m %s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT21, lLogText);
         break;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleQuotaResetInterval
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::HandleQuotaResetInterval(ObdClientInfo & lClientInfo)
{
   INT16            lResetFlg = 0;
   ObdClientTptInfo lTptInfo;
   DbErrorCodes     lDbError;
   TEXT             lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "CLIENT QUOTA RESET CID:%d Interval:%s[%d]\n", 
         lClientInfo.clientId, ObdUtil::ConvertQuotaIntervalToStr(lClientInfo.quotaResetIntr), 
         lClientInfo.quotaResetIntr);
   T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT42, lLogText);

   lDbError = mObdDbMgr.ObdQuotaResetInterval (lClientInfo, lResetFlg);

   if (lDbError != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdQuotaResetInterval ()");
      TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT41, lLogText);
      return false;
   }

   if (lResetFlg)
   {
      memset(&lTptInfo, 0, sizeof(lTptInfo));

      lDbError = mObdDbMgr.GetClientTptDetails(lClientInfo.clientId, lTptInfo);
      if(lDbError == DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "CLNTID:%d TC:[%d,%d] CAT:%d PR:%d AvQu:%d CLI Det",
               lTptInfo.clientId, lTptInfo.totalChannels, lTptInfo.totalchannelsAllocated,
               lTptInfo.poolCategory, lTptInfo.priority, lTptInfo.availableQuota);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

         mThrottleMgr.InsertClientThrottleInfo(lClientInfo.clientId, lTptInfo, true);
         gLog.GenerateLog(OBD_ALRT31, lLogText);
      }

      mThrottleMgr.DisplayHashTable();
   }
  
   //Add to Reset on ClientQuota Addition
   lClientInfo.alertFlg[OBD_CLIENT_FLG_QUOTA] = '0';
   lDbError = mObdDbMgr.ObdUpdateClientAlrtFlg(lClientInfo);
   if (DB_NO_ERR != lDbError)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateClientAlrtFlg () CID:%d",
            lClientInfo.clientId);
      TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT22, lLogText);
      return false;
   }
   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : FetchInfo
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientAlrtMgr::FetchInfo(ObdClientInfo & lClientInfo)
{
   static UINT32 lRecords = 0;
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   memset (&lClientInfo, 0, sizeof (lClientInfo));
   DbErrorCodes lDbError = mObdDbMgr.ObdFetchClientInfo (lClientInfo, lRecords);
   switch (lDbError)
   {
      case DB_NO_ERR:
         {

            if (true != ProcessAlert(lClientInfo))
            {
               TERR (gTrace, printf ("%s: Failed to ProcessAlert - Client\n", gProcessName););
               gLog.GenerateLog (OBD_ALRT02, lLogText);
               return false;
            }

            if (!lRecords)
            {
               sleep(mObdCfgApi.mClientDbSleep);
            }

            return true;
         }

      case DB_NO_RECORD_FOUND_ERR:
         sleep(mObdCfgApi.mClientDbSleep);
         return false;

      default:
         TERR (gTrace, printf ("%s: Db Eception in ObdFetchClientInfo\n", gProcessName););
         gLog.GenerateLog(OBD_ALRT03, lLogText);
         return false;
   }
}

