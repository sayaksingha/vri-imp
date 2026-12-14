static const char* id="@(#) $Id: ObdCampAlrtMgr.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//--------------------------------------------------------------
//  NAME
//  ObdCampManager.cc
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
#include "ObdCampAlrtMgr.h"

extern CTrace gTrace;
extern TEXT gLogText[MAX_LOG_TEXT_LEN + 1];
extern TEXT gProcessName[MAX_PROCESS_NAME + 1];

//-------------------------------------------------------------
// METHOD
//  NAME       : ObdCampAlrtMgr
//  DESCRIPTION:
//  PARAMETER  : None
//  RETURN     : BOOLEAN   
//-------------------------------------------------------------
ObdCampAlrtMgr::ObdCampAlrtMgr()
{
}

//-------------------------------------------------------------
// METHOD
// NAME        : ~ObdCampAlrtMgr
// DESCRIPTION :
// PARAMETER   : None   
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdCampAlrtMgr::~ObdCampAlrtMgr()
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
BOOLEAN ObdCampAlrtMgr::Init()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN] = "";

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
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReadConfig
// DESCRIPTION : Reads the Configuration files
// PARAMETERS  : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::ReadConfig ()
{
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReloadConfig
// DESCRIPTION : Reloads the Configuration
// PARAMETERS  : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::ReloadConfig ()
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
void ObdCampAlrtMgr::DeInit()
{
}

//-------------------------------------------------------------
// METHOD
// NAME        : SendAlert                
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::SendAlert (ObdCampInfo & lCampInfo, ObdAlertMsg & lAlertMsg)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending Camp Alert CLNTID:%d AlrtEvt:%s[%d]\n", 
         lCampInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lAlertMsg.alert_evt);
   T(gTrace, printf("%s: \33[32m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT45, lLogText);

   if (lCampInfo.alertMode & OBD_ALERT_SMS)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending SMS Camp Alert CLNTID:%d AlrtEvt:%s[%d] Msisdn:%s", 
            lCampInfo.clientId,  ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), 
            lAlertMsg.alert_evt, lCampInfo.msisdn);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT46, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   if (lCampInfo.alertMode & OBD_ALERT_MAIL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending E-Mail Camp Alert CLNTID:%d AlrtEvt:%s[%d] Mail:%s", 
            lCampInfo.clientId, ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt),
            lAlertMsg.alert_evt, lCampInfo.email);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT47, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   if (lCampInfo.alertMode & OBD_ALERT_SMS && lCampInfo.alertMode & OBD_ALERT_MAIL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending SMS and E-Mail Camp Alert"
            "CLNTID:%d AlrtEvt:%s[%d] Msisdn:%s", 
            lCampInfo.clientId,  ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), 
            lAlertMsg.alert_evt, lCampInfo.msisdn);
      T(gTrace, printf("%s: \33[33m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT48, lLogText);
      mObdQueApi.WriteToAlertQueue (lAlertMsg);
   }

   //if (lCampInfo.alertMode & OBD_ALERT_IVR)

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleCampPercentAlrt
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::HandleCampPercentAlrt(ObdCampInfo & lCampInfo)
{
   /*float         lCampPercent = 0.0;
     ObdAlertMsg   lAlertMsg;
     TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

     memset(&lAlertMsg, 0, sizeof(lAlertMsg));

     if((lCampInfo.successCnt != 0  || lCampInfo.failureCnt != 0) && lCampInfo.dialCnt != 0)
     lCampPercent = (float) (((lCampInfo.successCnt + lCampInfo.failureCnt) * 100)/lCampInfo.listRecCnt);

     snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCAMP PERCENT ALERT CLNTID:%d CAMPID:%d\33[0m "
     "CampQuota:%d UsedQuota:%d Status:%d[%s] DialCnt:%d SuccCnt:%d CampPer:%.0f\n", 
     lCampInfo.clientId, lCampInfo.campId, lCampInfo.campQuota, lCampInfo.usedQuota,
     lCampInfo.campStatus, ObdUtil::ConvertCampStatusToStr(lCampInfo.campStatus),
     lCampInfo.dialCnt, lCampInfo.successCnt, lCampPercent);
     T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   //gLog.GenerateLog(OBD_ALRT24, lLogText);

   if ((lCampPercent >= (float) 25 && lCampInfo.alertFlg[OBD_CAMP_FLG_25_PERCENT] == '0') || 
   (lCampPercent >= (float) 50 && lCampInfo.alertFlg[OBD_CAMP_FLG_50_PERCENT] == '0') || 
   (lCampPercent >= (float) 75 && lCampInfo.alertFlg[OBD_CAMP_FLG_75_PERCENT] == '0'))
   {
   snprintf (lLogText, MAX_LOG_TEXT_LEN, "CAMP PERCENT ALERT REACHED CLNTID:%d CAMPID:%d CampPer:%.0f",
   lCampInfo.clientId, lCampInfo.campId, lCampPercent);
   T(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT25, lLogText);

   lAlertMsg.clientId = lCampInfo.clientId;
   lAlertMsg.maxIndex = 5;

   if (lCampPercent >= (float)25 && lCampInfo.alertFlg[OBD_CAMP_FLG_25_PERCENT] == '0')
   {
   lAlertMsg.alert_evt = OBD_ALERT_CAMP_ON_25_PERCENT;
   lCampInfo.alertFlg[OBD_CAMP_FLG_25_PERCENT] = '1';
   }
   else if (lCampPercent >= (float)50 && lCampInfo.alertFlg[OBD_CAMP_FLG_50_PERCENT] == '0')
   {
   lAlertMsg.alert_evt = OBD_ALERT_CAMP_ON_50_PERCENT;
   lCampInfo.alertFlg[OBD_CAMP_FLG_50_PERCENT] = '1';
   }
   else if (lCampPercent >= (float)75 && lCampInfo.alertFlg[OBD_CAMP_FLG_75_PERCENT] == '0')
   {
   lAlertMsg.alert_evt = OBD_ALERT_CAMP_ON_75_PERCENT;
   lCampInfo.alertFlg[OBD_CAMP_FLG_75_PERCENT] = '1';
   }

   DbErrorCodes lDbErr = mObdDbMgr.ObdUpdateCampAlrtFlg (lCampInfo);

   if (DB_NO_ERR != lDbErr)
   {
   snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCamp () CLNTID:%d CAMPID:%d",
   lCampInfo.clientId, lCampInfo.campId);
   TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
   //gLog.GenerateLog(OBD_ALRT09, lLogText);
   return false;
   }

   lAlertMsg.noti_type = lCampInfo.alertMode;
   sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
   sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);
   sprintf(lAlertMsg.param[2], "%d", lCampInfo.listRecCnt);
   sprintf(lAlertMsg.param[3], "%d", lCampInfo.successCnt);
   sprintf(lAlertMsg.param[4], "%d", lCampInfo.failureCnt);

   if (true != SendAlert (lCampInfo, lAlertMsg))
   {
   snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CAMP PERCENT ALERT Failed CLNTID:%d CAMPID:%d"
   " AlrtEvt:%s[%d]", lCampInfo.clientId, lCampInfo.campId,
   ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lAlertMsg.alert_evt);
   TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT26, lLogText);
   return false;
}
}*/

return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleCampCompleted
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::HandleCampCompleted (ObdCampInfo & lCampInfo)
{
   DbErrorCodes  lDbErr;
   ObdAlertMsg   lAlertMsg;
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCAMPAIGN COMPLETED ALERT CLNTID:%d CAMPID:%d\33[0m "
         "CampQuota:%d UsedQuota:%d Status:%d[%s] AlrtEvt:%s\n", 
         lCampInfo.clientId, lCampInfo.campId, lCampInfo.campQuota, lCampInfo.usedQuota,
         lCampInfo.campStatus, ObdUtil::ConvertCampStatusToStr(lCampInfo.campStatus),
         ObdUtil::ConvertAlertEvtToStr(OBD_ALERT_CAMP_COMPLETED));
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT27, lLogText);

   if(lCampInfo.alertEvt[OBD_ALERT_CAMP_COMPLETED] == '1')
   {
      lCampInfo.alertEvt[OBD_ALERT_CAMP_COMPLETED] = '0';

      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      lAlertMsg.clientId = lCampInfo.clientId;
      lAlertMsg.maxIndex = 7;
      lAlertMsg.alert_evt = OBD_ALERT_CAMP_COMPLETED;
      lAlertMsg.noti_type = lCampInfo.alertMode;

      sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
      sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);
      strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.startTime);
      strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.endTime);
      sprintf(lAlertMsg.param[4], "%d", lCampInfo.listRecCnt);
      sprintf(lAlertMsg.param[5], "%d", lCampInfo.successCnt);
      sprintf(lAlertMsg.param[6], "%d", lCampInfo.failureCnt);

      if (true != SendAlert (lCampInfo, lAlertMsg))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CAMP COMPLETED Alert Failed CLNTID:%d CAMPID:%d"
               " AlrtEvt:%s[%d]", lCampInfo.clientId, lCampInfo.campId, 
               ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lAlertMsg.alert_evt);
         TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT30, lLogText);
         return false;
      }
   }

   strcpy(lCampInfo.alertEvt, "00");
   lDbErr = mObdDbMgr.ObdUpdateCamp (lCampInfo);

   if (DB_NO_ERR != lDbErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCamp COMPLTD CLNTID:%d", 
            lCampInfo.clientId);
      TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT29, lLogText);
      return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleCampStopped
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::HandleCampStopped (ObdCampInfo & lCampInfo)
{
   DbErrorCodes  lDbErr;
   ObdAlertMsg   lAlertMsg;
   TEXT          lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   //time_t        lTime, lExpTime;
   timeval       tmval;
   struct        tm* tp;

   gettimeofday(&tmval, NULL);
   tp = localtime(&(tmval.tv_sec));

   snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCAMPAIGN STOPPED ALERT CLNTID:%d CAMPID:%d\33[0m "
         "CampQuota:%d UsedQuota:%d Status:%d[%s]\n", 
         lCampInfo.clientId, lCampInfo.campId, lCampInfo.campQuota, lCampInfo.usedQuota,
         lCampInfo.campStatus, ObdUtil::ConvertCampStatusToStr(lCampInfo.campStatus));
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT31, lLogText);


   if (lCampInfo.alertEvt[OBD_ALERT_CAMP_STOPPED_FORCE] == '1')
   {
      lCampInfo.alertEvt[OBD_ALERT_CAMP_STOPPED_FORCE] = '0';

      memset(&lAlertMsg, 0, sizeof(lAlertMsg));

      lAlertMsg.clientId = lCampInfo.clientId;
      lAlertMsg.maxIndex = 7;
      lAlertMsg.alert_evt = OBD_ALERT_CAMP_STOPPED_FORCE;
      lAlertMsg.noti_type = lCampInfo.alertMode;
      sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
      sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);
      //strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.startTime);

      strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lCampInfo.startTime);

      /*      sprintf(lAlertMsg.param[2], "%02d-%02d-%04d %02d:%02d:%02d",
              lCampInfo.startTime.tm_mday,
              lCampInfo.startTime.tm_mon,
              lCampInfo.startTime.tm_year,
              lCampInfo.startTime.tm_hour,
              lCampInfo.startTime.tm_min,
              lCampInfo.startTime.tm_sec);

      //strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.endTime);
      sprintf(lAlertMsg.param[3], "%02d-%02d-%04d %02d:%02d:%02d",
      tp->tm_mday,
      tp->tm_mon+1,
      tp->tm_year+1900,
      tp->tm_hour,
      tp->tm_min,
      tp->tm_sec);
      */
      strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lCampInfo.endTime);


      sprintf(lAlertMsg.param[4], "%d", lCampInfo.listRecCnt);
      sprintf(lAlertMsg.param[5], "%d", lCampInfo.successCnt);
      sprintf(lAlertMsg.param[6], "%d", lCampInfo.failureCnt);

      if (true != SendAlert (lCampInfo, lAlertMsg))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CAMP STOPPED Alert Failed CLNTID:%d CAMPID:%d", 
               lCampInfo.clientId, lCampInfo.campId);
         TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT34, lLogText);
         return false;
      }
   }

   strcpy(lCampInfo.alertEvt, "00");
   lDbErr = mObdDbMgr.ObdUpdateCamp (lCampInfo);

   if (DB_NO_ERR != lDbErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCamp STOP CLNTID:%d CAMPID:%d", 
            lCampInfo.clientId, lCampInfo.campId);
      TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT33, lLogText);
      return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : HandleCampPaused
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::HandleCampPaused (ObdCampInfo & lCampInfo)
{
   DbErrorCodes  lDbErr;
   ObdAlertMsg   lAlertMsg;
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   time_t lTime, lExpTime;
   timeval tmval;
   struct tm* tp;

   gettimeofday(&tmval, NULL);
   tp = localtime(&(tmval.tv_sec));

   lTime = time(NULL);
   lExpTime = mktime(&lCampInfo.endTime);

   snprintf (lLogText, MAX_LOG_TEXT_LEN, "\33[33mCAMPAIGN PAUSED Alert CLNTID:%d CAMPID:%d\33[0m "
         "CampQuota:%d UsedQuota:%d Status:%d[%s] AlrtEvt:%s[%d]\n", 
         lCampInfo.clientId, lCampInfo.campId, lCampInfo.campQuota, lCampInfo.usedQuota,
         lCampInfo.campStatus, ObdUtil::ConvertCampStatusToStr(lCampInfo.campStatus),
         lCampInfo.alertEvt, OBD_ALERT_CAMP_PAUSED_FORCE);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT35, lLogText);

   if (lCampInfo.alertFlg[OBD_CAMP_FLG_PAUSED_FORCE] == '0')
   {
      lCampInfo.alertFlg[OBD_CAMP_FLG_PAUSED_FORCE] = '1';

      snprintf (lLogText, MAX_LOG_TEXT_LEN, "CAMPAIGN PAUSED CLNTID:%d CAMPID:%d AlrtEvt:%s",
            lCampInfo.clientId, lCampInfo.campId, 
            ObdUtil::ConvertAlertEvtToStr(OBD_ALERT_CAMP_PAUSED_FORCE));
      T(gTrace, printf("%s: \33[32m%s\33[0m\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALRT36, lLogText);

      lDbErr = mObdDbMgr.ObdUpdateCamp (lCampInfo);

      if (DB_NO_ERR != lDbErr)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCamp PAUSE CLNTID:%d CAMPID:%d", 
               lCampInfo.clientId, lCampInfo.campId);
         TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT43, lLogText);
         return false;
      }


      if (lCampInfo.alertEvt[OBD_ALERT_CAMP_PAUSED_FORCE] == '1')
      {
         memset(&lAlertMsg, 0, sizeof(lAlertMsg));

         lAlertMsg.clientId = lCampInfo.clientId;
         lAlertMsg.maxIndex = 7;
         lAlertMsg.alert_evt = OBD_ALERT_CAMP_PAUSED_FORCE;
         lAlertMsg.noti_type = lCampInfo.alertMode;
         sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
         sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);

         strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lCampInfo.startTime);

         //strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.startTime);
         /*         sprintf(lAlertMsg.param[2], "%02d-%02d-%04d %02d:%02d:%02d",
                    lCampInfo.startTime.tm_mday,
                    lCampInfo.startTime.tm_mon+1,
                    lCampInfo.startTime.tm_year+1900,
                    lCampInfo.startTime.tm_hour,
                    lCampInfo.startTime.tm_min,
                    lCampInfo.startTime.tm_sec);

                    strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S",
                    tp->tm_mday,
                    tp->tm_mon+1,
                    tp->tm_year+1900,
                    tp->tm_hour,
                    tp->tm_min,
                    tp->tm_sec);*/
         /*     sprintf(lAlertMsg.param[3], "%02d-%02d-%04d %02d:%02d:%02d",
                tp->tm_mday,
                tp->tm_mon+1,
                tp->tm_year+1900,
                tp->tm_hour,
                tp->tm_min,
                tp->tm_sec);

         //strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.endTime);
         */

         strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lCampInfo.endTime);

         sprintf(lAlertMsg.param[4], "%d", lCampInfo.listRecCnt);
         sprintf(lAlertMsg.param[5], "%d", lCampInfo.successCnt);
         sprintf(lAlertMsg.param[6], "%d", lCampInfo.failureCnt);


         if (true != SendAlert (lCampInfo, lAlertMsg))
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN, "Send CAMP PAUSED Alert Failed CLNTID:%d CAMPID:%d"
                  " AlrtEvt:%s[%d]", lCampInfo.clientId, lCampInfo.campId,
                  ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lAlertMsg.alert_evt);
            TERR(gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT44, lLogText);
            return false;
         }
      }
   }

   if (lTime >= lExpTime)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN, "PAUSED CAMP Expired...Updating Status CLNTID:%d CAMPID:%d",
            lCampInfo.clientId, lCampInfo.campId);
      lCampInfo.campStatus = OBD_CAMP_STATUS_STOPPED;

      lDbErr = mObdDbMgr.ObdUpdateCamp (lCampInfo);

      if (DB_NO_ERR != lDbErr)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCamp CLNTID:%d CAMPID:%d",
               lCampInfo.clientId, lCampInfo.campId);
         TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALRT43, lLogText);
         return false;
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
BOOLEAN ObdCampAlrtMgr::ProcessAlert(ObdCampInfo & lCampInfo)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf (lLogText, MAX_LOG_TEXT_LEN,
         "CLNTID:%d CAMPID:%d ClntName:%s CampName:%s CampStatus:%d ListCnt:%d SuccessCnt:%d FailCnt:%d"
         " AlrtEvt:%s[%d-%d-%d] AlrtMode:%d Msisdn:%s Email:%s",
         lCampInfo.clientId, lCampInfo.campId, lCampInfo.clientName, lCampInfo.campName, 
         lCampInfo.campStatus, lCampInfo.listRecCnt, lCampInfo.successCnt, lCampInfo.failureCnt, 
         lCampInfo.alertEvt,  OBD_ALERT_CAMP_ON_25_PERCENT, OBD_ALERT_CAMP_ON_50_PERCENT, 
         OBD_ALERT_CAMP_ON_75_PERCENT, lCampInfo.alertMode, lCampInfo.msisdn, lCampInfo.email);
   T(gTrace, printf("%s: \33[33mCAMPAIGN DETAILS:\33[0m%s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALRT23, lLogText);

   switch(lCampInfo.campStatus)
   {
      case OBD_CAMP_STATUS_ACTIVE:
         {
            if (lCampInfo.alertEvt[OBD_ALERT_CAMP_ON_25_PERCENT] == '1' || 
                  lCampInfo.alertEvt[OBD_ALERT_CAMP_ON_50_PERCENT] == '1' ||
                  lCampInfo.alertEvt[OBD_ALERT_CAMP_ON_75_PERCENT] == '1')
            {
               //No Need to Handle Here
               //HandleCampPercentAlrt (lCampInfo);
            }
         }
         break;

      case OBD_CAMP_STATUS_COMPLETED:
         HandleCampCompleted (lCampInfo); 
         break;

      case OBD_CAMP_STATUS_PAUSED:
         HandleCampPaused (lCampInfo); 
         break;

      case OBD_CAMP_STATUS_STOPPED:
         HandleCampStopped (lCampInfo);
         break;

      default:
         break;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : FetchInfo
// DESCRIPTION :
// PARAMETER   : ObdCampInfo
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdCampAlrtMgr::FetchInfo(ObdCampInfo & lCampInfo)
{
   static UINT32 lRecords = 0;
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   memset (&lCampInfo, 0, sizeof (lCampInfo));

   DbErrorCodes lDbError = mObdDbMgr.ObdFetchCampInfo (lCampInfo, lRecords);

   switch (lDbError)
   {
      case DB_NO_ERR:
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "CLNTID:%d CAMPID:%d ClntName:%s CampName:%s ListCnt:%d SuccessCnt:%d FailCnt:%d",
                  lCampInfo.clientId, lCampInfo.campId, lCampInfo.clientName, lCampInfo.campName, 
                  lCampInfo.listRecCnt, lCampInfo.successCnt, lCampInfo.failureCnt);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALRT20, lLogText);


            if (true != ProcessAlert(lCampInfo))
            {
               TERR (gTrace, printf ("%s: \33[31mFailed to ProcessAlert - Campaign\33[0m\n", gProcessName););
               gLog.GenerateLog(OBD_ALRT21, lLogText);
               return false;
            }

            if (!lRecords)
            {
               sleep(mObdCfgApi.mCampDbSleep);
            }

            return true;
         }

      case DB_NO_RECORD_FOUND_ERR:
         sleep(mObdCfgApi.mCampDbSleep);
         return false;

      default:
         TERR (gTrace, printf ("%s: \33[31mDb Eception in ObdFetchCampInfo\33[0m\n", gProcessName););
         gLog.GenerateLog(OBD_ALRT22, lLogText);
         return false;
   }

   return true;
}
