//----------------------------------------------------------------------
// NAME
// ObdDisp.cc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright (C) 2005
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated: Divya K                        Date: 17-JAN-2012
//----------------------------------------------------------------------
#include "ObdDisp.h"

ObdDbManager       gObdDbManager;
extern CTrace      gTrace;
extern Log         gLog;
extern TEXT        gLogText[MAX_LOG_TEXT_LEN];
//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdDisp::ObdDisp()
{
   mFCount = 0;
}

//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdDisp::~ObdDisp()
{
   mObdDbManager.Disconnect();
   T(gTrace, printf("%s: DB Disconnected\n", gProcessName););
}

//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::Init()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if(false == mObdQueApi.Init())
   {
      sprintf(lLogText, "QueApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if (false == mObdChannApi.Init ())
   {
      sprintf(lLogText, "Channel Management Api Init failed...");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }
   /*
   if(DB_NO_ERR != mObdDbManager.Init())
   {
      sprintf(lLogText, "DataBase Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }
*/
   if(false == mObdConfigApi.Init(mObdDbManager, CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
   {
      sprintf(lLogText, "ConfigApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == mObdThrottleMgr.Init())
   {
      sprintf(lLogText, "Throttle Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == mIvrEvrApi.Init())
   {
      sprintf(lLogText, "EvrApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   mFCount = 0;
   return true;
}

//-------------------------------------------------------------
// METHOD      : ValidateCampInfo 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::ValidateCampInfo(ObdScheduleReq& lObdScheduleReq)
{
   struct tm*       lCurrTime;
   time_t          lCTimeVal;
   time_t          lETimeVal;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16           lRetVal = 0;

   struct tm*        lpTmStruct;
   timeval           tmval;

   gettimeofday(&tmval, NULL);
   lpTmStruct = localtime(&(tmval.tv_sec));

   lCurrTime = lpTmStruct;

   lCTimeVal = mktime(lCurrTime);

   lObdScheduleReq.endTime.tm_year = lObdScheduleReq.endTime.tm_year;
   lObdScheduleReq.endTime.tm_mon = lObdScheduleReq.endTime.tm_mon;

   lETimeVal = mktime(&lObdScheduleReq.endTime);

   double lTimeDif = difftime(lETimeVal, lCTimeVal);

   if(lTimeDif <= 0)
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN, 
                "CMPID:%d CID:%d SID:%d OA:%s DA:%s ET:%02d-%02d-%02d %02d:%02d:%02d Schedule Time Expired",
                lObdScheduleReq.campId, lObdScheduleReq.clientId,
                lObdScheduleReq.scheduleReq.scheduleId,
                lObdScheduleReq.scheduleReq.origAddr,
                lObdScheduleReq.scheduleReq.destAddr,
                lObdScheduleReq.endTime.tm_mday, lObdScheduleReq.endTime.tm_mon+1, 
                (lObdScheduleReq.endTime.tm_year)%100, lObdScheduleReq.endTime.tm_hour,
                lObdScheduleReq.endTime.tm_min, lObdScheduleReq.endTime.tm_sec);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP02, lLogText);

      this->Reschedule(lObdScheduleReq);

      return false;
   }
   else
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d SID:%d OA:%s DA:%s Schedule Time Validation Success",
            lObdScheduleReq.campId, lObdScheduleReq.clientId,
            lObdScheduleReq.scheduleReq.scheduleId,
            lObdScheduleReq.scheduleReq.origAddr,
            lObdScheduleReq.scheduleReq.destAddr);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP13, lLogText);
   }

   lRetVal = ValidateQuota(lObdScheduleReq);

   if(lRetVal != 0)
   {
      if(lRetVal == 1)
      {
         this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_STOPPED, 
                                RSN_OBD_TPT_INVALID_CLIENT, lObdScheduleReq);
      }
      else
      {
         this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_PAUSED, 
                                RSN_OBD_DSPTCH_NO_QUOTA, lObdScheduleReq);
      }
      this->UpdateDlInPrg(lObdScheduleReq.campId, 0);
      return false;
   }

   //ObdUtil::getCurrentTime(lObdScheduleReq.dispTime);
   //this->UpdateSchStatus(lObdScheduleReq, IVR_IN_PROCESS, 0);

   return true;
}

//-------------------------------------------------------------
// METHOD      : ProcessReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::ProcessReq(ObdScheduleReq& lObdScheduleReq)
{
   ObdClientTptInfo   lObdClientTptInfo;
   memset(&lObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

   if(false == ValidateCampInfo(lObdScheduleReq))
   {
      return false;
   }

   if(false == CheckThrottle(lObdScheduleReq))
   {
      this->UpdateDlInPrg(lObdScheduleReq.campId, 0);
      return false;
   }

   //Send Request to Session Mgr
   if(false == SendToIvr(lObdScheduleReq))
   {
      this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_PAUSED, RSN_OBD_SYS_ERR, lObdScheduleReq);
      this->UpdateDlInPrg(lObdScheduleReq.campId, 0);
      return false;
   }

   return true; 
}

//-------------------------------------------------------------
// METHOD      : FetchReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::FetchReq(UINT32& CampId, ObdScheduleReq& lObdScheduleReq, BOOLEAN& Exit ,ObdTTSText&   lObdTTSText)
{
   TEXT             lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes     lDbErr;
   static BOOLEAN   lGetOnlyInPrgDet = false;
   static FLOAT     l25PCnt = 0.0;
   static FLOAT     l50PCnt = 0.0;
   static FLOAT     l75PCnt = 0.0;
   memset(&lObdScheduleReq, 0, sizeof(ObdScheduleReq));

   if(lGetOnlyInPrgDet == false)
   {

      memset(&mCampDet, '\0', sizeof(CampDet));
      lGetOnlyInPrgDet = true;
      l25PCnt = 0.0;
      l50PCnt = 0.0;
      l75PCnt = 0.0;
   }

   if(mCampDet.campId == 0 || mCampDet.campId == '\0')
   {
      lGetOnlyInPrgDet = false;
   }

   lDbErr = mObdDbManager.FetchCampDet(CampId, mCampDet, lGetOnlyInPrgDet); 
   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d InPrgFetchFlg:%d", 
            CampId, lGetOnlyInPrgDet);
      TERR(gTrace, printf("%s: %s Failed to Get CampDet",
               gProcessName, lLogText););
      gLog.GenerateLog(DBP06, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d FCnt:%d InPrgCnt:%d CampSt:%d InPrgFetchFlg:%d Fetched Campaign Details",
         CampId, mCampDet.campCallLimit,mCampDet.clientId,
         mCampDet.clientCallLimit,mCampDet.ListRecCount,
         mCampDet.dialledCount, mCampDet.successCount,
         mCampDet.failCount, mCampDet.inPrgCount,mCampDet.campStatus,
         lGetOnlyInPrgDet);
   T(gTrace, printf("%s: %s Fetched CampDet\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP14, lLogText);

   if(mCampDet.campStatus != OBD_CAMP_STATUS_SCHEDULED
         && mCampDet.campStatus != OBD_CAMP_STATUS_ACTIVE)
   {

      T(gTrace, printf("%s: %s Campaign Status at %d, Exiting...\n",
               gProcessName, lLogText, mCampDet.campStatus););
      gLog.GenerateLog(OBD_DISP18, lLogText);
      Exit = true;
      return false;
   }

   if(lGetOnlyInPrgDet == false)
   {
      float lPCnt = 0.0;
      lPCnt = (float)(mCampDet.ListRecCount * (25) / 100);
      l25PCnt = round(lPCnt);
      lPCnt = (float)(mCampDet.ListRecCount * (50) / 100);
      l50PCnt = round(lPCnt);
      lPCnt = (float)(mCampDet.ListRecCount * (75) / 100);
      l75PCnt = round(lPCnt);
   }

   if(mCampDet.ListRecCount > mObdConfigApi.mMinPercentAlertRecords)
   {
      lObdScheduleReq.campId = mCampDet.campId;
      if((mCampDet.successCount + mCampDet.failCount) == l25PCnt)
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_ON_25_PERCENT);

      if((mCampDet.successCount + mCampDet.failCount) == l50PCnt)
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_ON_50_PERCENT);

      if((mCampDet.successCount + mCampDet.failCount) == l75PCnt)
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_ON_75_PERCENT);
   }

   if((mCampDet.inPrgCount >= mCampDet.campCallLimit ) && (mCampDet.campCallLimit <= mCampDet.clientCallLimit ))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:[%d,%s CLIMIT:%d] CID:[%d,%s CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d FCnt:%d InPrgCnt:%d Call Limit reached. Waiting..",
            CampId, mCampDet.campName, mCampDet.campCallLimit, 
            mCampDet.clientId, mCampDet.clientName, mCampDet.clientCallLimit, 
            mCampDet.ListRecCount,
            mCampDet.dialledCount, mCampDet.successCount,
            mCampDet.failCount, mCampDet.inPrgCount);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP08, lLogText);
      sleep(1);
      Exit = false;
      return false;
   }


   T(gTrace, printf("%s: Fetch Reqs for CampId:%d\n", gProcessName, CampId););
   lDbErr = mObdDbManager.FetchScheduleReq(lObdScheduleReq, CampId,lObdTTSText); 

   if(lDbErr != DB_NO_ERR)
   {
      if(lDbErr == DB_NO_RECORD_FOUND_ERR || (mCampDet.ListRecCount == (mCampDet.successCount + mCampDet.failCount)))
      {
         if(lDbErr == DB_NO_RECORD_FOUND_ERR)
         {
            INT32         lCount   = 0;
            INT16         lAttempt = 0;
            struct tm     lEndTime;
            struct tm*    lCurrTime;
            time_t        lCTimeVal;
            time_t        lETimeVal;
            struct tm*    lpTmStruct;
            timeval       tmval;

            lDbErr = mObdDbManager.FetchNAInPrgReq(CampId, lCount, lAttempt, lEndTime);
            if(lDbErr == DB_NO_ERR)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                     "CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d "
                     "FCnt:%d CampSt:%d NAInPrgCnt:%d Attempt:%d ET:%02d-%02d-%02d %02d:%02d:%02d",
                     CampId, mCampDet.campCallLimit,mCampDet.clientId,
                     mCampDet.clientCallLimit,mCampDet.ListRecCount,
                     mCampDet.dialledCount, mCampDet.successCount,
                     mCampDet.failCount, mCampDet.campStatus,
                     lCount, lAttempt, lEndTime.tm_mday, lEndTime.tm_mon+1,
                     (lEndTime.tm_year+1900)%100, lEndTime.tm_hour,
                     lEndTime.tm_min, lEndTime.tm_sec);
               T(gTrace, printf("%s: %s Fetched NA InProgress Call Req \n", gProcessName, lLogText););
               gLog.GenerateLog(DBP14, lLogText);

               gettimeofday(&tmval, NULL);
               lpTmStruct = localtime(&(tmval.tv_sec));

               lCurrTime = lpTmStruct;

               lCTimeVal = mktime(lCurrTime);
               lETimeVal = mktime(&lEndTime);

               double lTimeDif = difftime(lETimeVal, lCTimeVal);

               if(lTimeDif > 0)
               {
                  T(gTrace, printf("%s: %s Non-Attempted; InProgress Calls\n",
                           gProcessName, lLogText););
                  gLog.GenerateLog(OBD_DISP17, lLogText);

                  sleep(mObdConfigApi.mDispNAInprgSleepInterval);

                  Exit = false;
                  return false;
               }
               else {

                  // To reset dl_status in dl_mast and
                  // call_in_progress in the client_mast table
                  T(gTrace, printf("%s: %s NA - Schedule Req Expired\n",
                           gProcessName, lLogText););
                  gLog.GenerateLog(OBD_DISP02, lLogText);
                  //Added by Rithesh To reset the call progress
                   lObdScheduleReq.campId = CampId;
                  // lObdScheduleReq.clientId = mCampDet.clientId;

                  snprintf(lLogText, MAX_LOG_TEXT_LEN,
                        " Failed to ReSchedule the Campaign CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d "
                        "FCnt:%d CampSt:%d NAInPrgCnt:%d Attempt:%d ET:%02d-%02d-%02d %02d:%02d:%02d",
                        CampId, mCampDet.campCallLimit,mCampDet.clientId,
                        mCampDet.clientCallLimit,mCampDet.ListRecCount,
                        mCampDet.dialledCount, mCampDet.successCount,
                        mCampDet.failCount, mCampDet.campStatus,
                        lCount, lAttempt, lEndTime.tm_mday, lEndTime.tm_mon+1,
                        (lEndTime.tm_year+1900)%100, lEndTime.tm_hour,
                        lEndTime.tm_min, lEndTime.tm_sec);

                  TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(DBP15, lLogText);
                  this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_EXPIRY);
                  //Added by Rithesh for reset dl_status
                  this->UpdateDlInPrg(lObdScheduleReq.campId,0);
                  
                  this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_EXPIRED, RSN_OBD_DSPTCH_EXPIRY, lObdScheduleReq);
                  // Expiry
                  SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_STOPPED_ON_EXPIRY);


                  Exit = true;
                  return false;
               }  

               //   this->Reschedule(lObdScheduleReq);
               //   Exit = true;
               //   return false;
            }

         }

         if(mFCount != 0)
         {
            mFCount = 0;
         }
         T(gTrace, printf("%s: CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d FCnt:%d InPrgCnt:%d CampSt:%d No Records. Exit:%d\n",
                  gProcessName, CampId, mCampDet.campCallLimit,
                  mCampDet.clientId, mCampDet.clientCallLimit,
                  mCampDet.ListRecCount,
                  mCampDet.dialledCount, mCampDet.successCount,
                  mCampDet.failCount, mCampDet.inPrgCount,
                  mCampDet.campStatus, Exit ););

         if(mCampDet.campStatus != OBD_CAMP_STATUS_ACTIVE
               && mCampDet.campStatus != OBD_CAMP_STATUS_COMPLETED
               && mCampDet.campStatus != OBD_CAMP_STATUS_RETRY_RESCHEDULED)
         {
            UpdateDlInPrg(CampId,0);
         }

         Exit = true;
         return false;
      }
      else if(lDbErr == DB_RECORD_EXIST_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] LCnt:%d DCnt:%d SCnt:%d FCnt:%d InPrgCnt:%d Call Limit reached. Waiting..",
               CampId, mCampDet.campCallLimit, 
               mCampDet.clientId, mCampDet.clientCallLimit, 
               mCampDet.ListRecCount,
               mCampDet.dialledCount, mCampDet.successCount,
               mCampDet.failCount, mCampDet.inPrgCount);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP08, lLogText);
         sleep(1);
         Exit = false;
         return false;
      }
      else 
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] Db Error occurred Err:%d", 
               CampId, mCampDet.campCallLimit,
               mCampDet.clientId, mCampDet.clientCallLimit,
               lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP17, lLogText);
         Exit = true;
         return false;
      }
   }
   Exit = false;

   if(0 == lObdScheduleReq.campId)
      return false;
   mFCount++;
   T(gTrace, printf("%s: Success to Fetch Req for CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d] FCnt:%d\n",
            gProcessName, CampId, mCampDet.campCallLimit,
            mCampDet.clientId, mCampDet.clientCallLimit, mFCount););
   lObdScheduleReq.scheduleReq.type       = IVR_OBD;
   lObdScheduleReq.clientId               = mCampDet.clientId;
   lObdScheduleReq.applType               = mCampDet.applType;
   lObdScheduleReq.applId                 = mCampDet.applId;
   switch(lObdScheduleReq.applType)
   {
      case 2:
         snprintf(lObdScheduleReq.scheduleReq.appName, IVR_MAX_APP_NAME_LEN, "%s%d", 
               mObdConfigApi.mQLType1AppPrefix, lObdScheduleReq.applId);
         break;
      case 3:
         snprintf(lObdScheduleReq.scheduleReq.appName, IVR_MAX_APP_NAME_LEN, "%s%d", 
               mObdConfigApi.mQLType2AppPrefix, lObdScheduleReq.applId);
         break;
      case 4:
         snprintf(lObdScheduleReq.scheduleReq.appName, IVR_MAX_APP_NAME_LEN, "%s%d", 
               mObdConfigApi.mQLType3AppPrefix, lObdScheduleReq.applId);
         break;
       case 5:

        snprintf(lObdScheduleReq.scheduleReq.appName, IVR_MAX_APP_NAME_LEN, "%s%d",
               mObdConfigApi.mNTTSTypeAppPrefix, lObdScheduleReq.applId);
        break;
      case 1:
         snprintf(lObdScheduleReq.scheduleReq.appName, IVR_MAX_APP_NAME_LEN, "%s%d",
               mObdConfigApi.mTTSTypeAppPrefix, CampId);
         break;
      default:
         strcpy(lObdScheduleReq.scheduleReq.appName, mCampDet.campName);
         break;
   }


   T(gTrace, printf("%s: ================= REQUEST ================\n", gProcessName););
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CMPID:[%d CLIMIT:%d] CID:[%d CLIMIT:%d SID:%d OA:%s DA:%s LCnt:%d DCnt:%d SCnt:%d FCnt:%d InPrgCnt:%d Fetchd Req",
         lObdScheduleReq.campId, mCampDet.campCallLimit,
         lObdScheduleReq.clientId, mCampDet.clientCallLimit,
         lObdScheduleReq.scheduleReq.scheduleId,
         lObdScheduleReq.scheduleReq.origAddr,
         lObdScheduleReq.scheduleReq.destAddr,
         mCampDet.ListRecCount, mCampDet.dialledCount,
         mCampDet.successCount, mCampDet.failCount, 
         mCampDet.inPrgCount);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP01, lLogText);
   if(mFCount == 1)
      this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_ACTIVE, 0, lObdScheduleReq);

   return true; 
}

//-------------------------------------------------------------
// METHOD      : ValidateQuota 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
INT16 ObdDisp::ValidateQuota(ObdScheduleReq& lObdScheduleReq)
{
   INT32             lAvgTime;
   INT32             lCQ;
   INT32             lCUQ;
   INT32             lInPrgCount;
   //DbErrorCodes      lDbErr;

   INT32             lCAvQ  = 0;
   INT32             lCInUQ = 0;
   BOOLEAN           lNoQAv = true;
   timeval           lTimeval;
   UINT32            lSleeptime;

   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lCInUQ = 0;

   ObdClientTptInfo   lObdClientTptInfo;
   memset(&lObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

   if(false ==  mObdThrottleMgr.GetThrottleInfo(lObdScheduleReq.clientId, lObdClientTptInfo))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "No Throttle Info, HTG failed CMPID:%d CID:%d SID:%d",
            lObdScheduleReq.campId, lObdScheduleReq.clientId,
            lObdScheduleReq.scheduleReq.scheduleId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP03, lLogText);
      this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_THROTTLE);
      
      return 1;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "Throttle Info, HTG Success CMPID:%d CID:%d SID:%d",
         lObdScheduleReq.campId, lObdScheduleReq.clientId,
         lObdScheduleReq.scheduleReq.scheduleId);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP09, lLogText);

   //ByPass QuotaValidation for Reserved Clients
   if(lObdClientTptInfo.poolCategory == OBD_QUOTA_RESERVED)
      return 0;

   while(lNoQAv)
   {
      lCInUQ = 0;
      /*lDbErr = mObdDbManager.GetAvgCD(lObdScheduleReq.clientId, lObdScheduleReq.campId, lAvgTime, lCQ, lCUQ);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Failed to get Avg Duration for CMPID:%d CID:%d SID:%d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP06, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_NO_QUOTA);
         return 2;
      }*/
      lAvgTime = mCampDet.successCount;
      lCQ      = mCampDet.campQuota;
      lCUQ     = mCampDet.campUsedQuota;

      INT32 lAvgT = 0;

      if(lCUQ != 0 && lAvgTime != 0)
      {
         lAvgT = lCUQ/lAvgTime;
         lAvgTime = lAvgT;
      }

      if(lAvgTime == 0)
      {
         lAvgTime = mObdConfigApi.mObdAvgCallDur;
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:%d CID:%d SID:%d CQ:%d CUQ:%d AvgTime is Zero, hence taking default value %d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId,lCQ, lCUQ,
               lAvgTime);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP10, lLogText);
      }

      if((lCQ - lCUQ) < lAvgTime)
      {
         // CampQuota Not Available
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CampQuota LT Avg Duration for CMPID:%d CID:%d SID:%d AvgD:%d CQ:%d CUQ:%d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId,
               lAvgTime, lCQ, lCUQ);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP04, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_NO_QUOTA);
         return 2;
      }

      T(gTrace, printf("%s: CMPID:%d CID:%d SID:%d AvgTime:%d CQ:%d CUQ:%d\n", 
               gProcessName, lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId, lAvgTime, lCQ, lCUQ););
      mCampAvgDuration = lAvgTime;


      /*lDbErr = mObdDbManager.GetInPrgDet(lObdScheduleReq.clientId, lObdScheduleReq.campId, lInPrgCount);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Failed to get InProgress Details for CMPID:%d CID:%d SID:%d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP06, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DB_ERR);
         return 2;
      }
      T(gTrace, printf("%s: TBR ---------- GetInPrgDet of Campaign\n", gProcessName););*/

      lInPrgCount = mCampDet.inPrgCount; 

      lCAvQ = lCQ - lCUQ;
      lCInUQ = (lInPrgCount * lAvgTime);


      if(lCInUQ >= lCAvQ)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:%d CID:%d SID:%d %d Call(s) are IN_PROGRESS with AvgDur:%d "
               "CQ:%d CUQ:%d [ CAvQ:%d CInUQ:%d]",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId,
               lInPrgCount, mCampAvgDuration, lCQ, lCUQ, lCAvQ, lCInUQ);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP04, lLogText);
         //this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_NO_QUOTA);
      }
      else if( (lCAvQ - lCInUQ) < lAvgTime)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:%d CID:%d SID:%d %d Call(s) are IN_PROGRESS, Less AvgTime available"
               " AvgDur:%d CQ:%d CUQ:%d [ CAvQ:%d CInUQ:%d]",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId,
               lInPrgCount, mCampAvgDuration, lCQ, lCUQ, lCAvQ, lCInUQ);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP04, lLogText);
      }
      else if(lCInUQ >= lObdClientTptInfo.availableQuota 
            || (lObdClientTptInfo.availableQuota < lAvgTime) 
            || lObdClientTptInfo.availableQuota <= 0)
      {
         if((lObdClientTptInfo.availableQuota < lAvgTime) || lObdClientTptInfo.availableQuota <= 0)
         {
            // Client Not Available
            SendAlert(lObdScheduleReq, OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE);

            snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                  "NO Client AvQuota/ Less Client Quota than Avarage Duration CMPID:%d CID:%d SID:%d AvgD:%d CQ:%d CUQ:%d CInUQ:%d ClAvQ:%d",
                  lObdScheduleReq.campId, lObdScheduleReq.clientId,
                  lObdScheduleReq.scheduleReq.scheduleId,
                  lAvgTime, lCQ, lCUQ,
                  lCInUQ, lObdClientTptInfo.availableQuota);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_DISP04, lLogText);
            this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_NO_QUOTA);
            mChannelNo = RSN_OBD_TPT_NO_QUOTA;
            return 2;
         }
      }
      else
         lNoQAv = false;

      if(lNoQAv)
      {
         T(gTrace, printf("%s: Average Time for the Call ---- Sleep TBR\n", gProcessName););
         gettimeofday(&lTimeval, NULL);
         lSleeptime = (1000000 - (lTimeval.tv_usec) ) + 30000;
         usleep(lSleeptime);
      }
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CMPID:%d CID:%d SID:%d AvgD:%d CQ:%d OA:%s DA:%s CInUQ:%d InPrgCnt:%d Quota Validation Success",
         lObdScheduleReq.campId, lObdScheduleReq.clientId,
         lObdScheduleReq.scheduleReq.scheduleId,
         lAvgTime, lCQ, lObdScheduleReq.scheduleReq.origAddr,
         lObdScheduleReq.scheduleReq.destAddr, lCInUQ, lInPrgCount);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP05, 2, lLogText);

   return 0;
}

//-------------------------------------------------------------
// METHOD      : CheckThrottle 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::CheckThrottle(ObdScheduleReq& lObdScheduleReq)
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   timeval             lTimeval;
   UINT32              lSleeptime;
   //INT16               lCount = 200;
   BOOLEAN             lRetVal = true;
   ObdClientTptInfo    lObdTptInfo;
   UINT8               ErrorCode;

   memset(&lObdTptInfo, 0, sizeof(ObdClientTptInfo));

   ErrorCode = 0;

   mChannelNo = mObdThrottleMgr.AllocateChannel(lObdScheduleReq.clientId, lObdScheduleReq.campId, lObdTptInfo);
   while(mChannelNo != RSN_OBD_TPT_SUCCESS)
   {
      lRetVal = false;

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Rcvd Resp from TPT Resp(1):%d", mChannelNo);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP14, 2, lLogText);


      if(mChannelNo == RSN_OBD_TPT_NO_QUOTA)
      {
         // Client Not Available
         SendAlert(lObdScheduleReq, OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE);
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "NO Client AvQuota CMPID:%d CID:%d SID:%d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP04, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_NO_QUOTA);
         break;
      }

      memset(&lObdTptInfo, 0, sizeof(ObdClientTptInfo));
      mChannelNo = mObdThrottleMgr.AllocateChannel(lObdScheduleReq.clientId, lObdScheduleReq.campId, lObdTptInfo);

      gettimeofday(&lTimeval, NULL);
      lSleeptime = (1000000 - (lTimeval.tv_usec) ) + 30000;
      usleep(lSleeptime);
      lRetVal = false;

      /*lCount--;
      if(!lCount)
         break;*/
   }
   
   snprintf(lLogText, MAX_LOG_TEXT_LEN, "Rcvd Resp from TPT Resp(2):%d", mChannelNo);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP14, 2,lLogText);

   if(mChannelNo == RSN_OBD_TPT_SUCCESS)
   {
      lObdTptInfo.campId = lObdScheduleReq.campId;
      lRetVal = false;

      while(!lRetVal)
      {
         ErrorCode = mObdChannApi.ProcessChannMgmtReq(lObdTptInfo, lObdScheduleReq.scheduleReq.scheduleId);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CMPID:%d CID:%d SID:%d OA:%s DA:%s Rsp:%d Rcvd Channel Rsp",
               lObdScheduleReq.campId, lObdScheduleReq.clientId, 
               lObdScheduleReq.scheduleReq.scheduleId,
               lObdScheduleReq.scheduleReq.origAddr,
               lObdScheduleReq.scheduleReq.destAddr, ErrorCode );
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP13, lLogText);

         if(ErrorCode != 0)
            lRetVal = false;
         else
            lRetVal = true;
      }
   }

   if(lRetVal == false)
   {
      if(mChannelNo != RSN_OBD_TPT_NO_QUOTA)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Throttle check failed for CMPID:%d CID:%d SID:%d Err:%d",
               lObdScheduleReq.campId,
               lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId, mChannelNo);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_DISP06, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_THROTTLE);
      }

      if(ErrorCode != 0)
      {
         UINT32 lTptRetVal = mObdThrottleMgr.DisllocateChannel(lObdScheduleReq.clientId, mChannelNo, 0);
         if(lTptRetVal != RSN_OBD_TPT_SUCCESS)
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                  "Failed to DeAllocate Throttle CMPID:%d CID:%d SID:%d Err:%d",
                  lObdScheduleReq.campId, lObdScheduleReq.clientId, 
                  lObdScheduleReq.scheduleReq.scheduleId,
                  lTptRetVal);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_DISP07, lLogText);
            lRetVal = false;
         }
      }

      this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_PAUSED, (int)mChannelNo, lObdScheduleReq);
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Throttel Check Successful CMPID:%d CID:%d SID:%d Rsp:%d",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId, mChannelNo); 
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP15, lLogText);
   }

   return lRetVal;
}

//-------------------------------------------------------------
// METHOD      : StartCampDisp
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::StartCampDisp(UINT32& CampId, UINT32 clientId,ObdTTSText&   lObdTTSText)
{
   ObdScheduleReq    lObdScheduleReq;
   BOOLEAN           lExit = true;
   TEXT              lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes      lDbErr;

   ObdUtil::LoadSignals ();

   snprintf(gProcessName, MAX_LOG_TEXT_LEN, "OBD_DISP_%d-%lu", CampId, syscall(224));

   gLog.SetProcessName (gProcessName);

   if(false == Init())
   {
      TERR(gTrace, printf("%s: Initialization failed...\n", gProcessName ););
      return false;
   }
   gLog.GenerateLog (GSYS03);

   T(gTrace, printf("%s: Starting CampId:%d....\n", gProcessName, CampId ););

   lDbErr = mObdDbManager.UpdateDispatcherStatus(CampId, 1, clientId);
   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d Dispatcher Status (Active) update Failed", CampId);
      TERR(gTrace, printf("%s: %s",
               gProcessName, lLogText););
      gLog.GenerateLog(DBP06, lLogText);
   }
   while (ObdUtil::KeepRunning ())
   {
      if (ObdUtil::ReloadConfig ())
      {
         ObdUtil::ResetConfigFlag ();
      }

      if (true == FetchReq (CampId, lObdScheduleReq, lExit,lObdTTSText))
      {
           if(false == ProcessReq(lObdScheduleReq))
         {

            lDbErr = mObdDbManager.UpdateDispatcherStatus(CampId, 0, clientId); 
            if(lDbErr != DB_NO_ERR)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d Dispatcher Status (InActive) update Failed", CampId);
               TERR(gTrace, printf("%s: %s",
                        gProcessName, lLogText););
               gLog.GenerateLog(DBP06, lLogText);
            }
            return false;
         }
         //_exit(0);
      }
      else
      {
         T(gTrace, printf("%s: Exit:%d\n", gProcessName, lExit););
         if(lExit)
            break;
         //_exit(0);
      }
   }

   lDbErr = mObdDbManager.UpdateDispatcherStatus(CampId, 0, clientId); 
   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d Dispatcher Status (InActive) update Failed", CampId);
      TERR(gTrace, printf("%s: %s",
               gProcessName, lLogText););
      gLog.GenerateLog(DBP06, lLogText);
   }
   return true;
}

//-------------------------------------------------------------
// METHOD      : UpdateCampStatus 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::UpdateCampStatus(UINT32& CampId, EnumObdCampStatus Status, int ErrId,ObdScheduleReq& lObdScheduleReq)
{
   DbErrorCodes    lDbErr;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lDbErr = mObdDbManager.UpdateCampStatus( CampId, Status, ErrId);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d SID:%d failed to update the Campaign status (%s) Err:%d",
            CampId, lObdScheduleReq.clientId, lObdScheduleReq.scheduleReq.scheduleId,
            ObdUtil::ConvertCampStatusToStr (Status), ErrId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP15, lLogText);
      return false;
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d SID:%d updated the Campaign status (%s) Err:%d",
            CampId, lObdScheduleReq.clientId, lObdScheduleReq.scheduleReq.scheduleId,
            ObdUtil::ConvertCampStatusToStr(Status), ErrId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP13, lLogText);
   }
   return true;
}

//-------------------------------------------------------------
// METHOD      : UpdateSchStatus 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::UpdateSchStatus(ObdScheduleReq& lObdScheduleReq, EnumScheduleStatus Status, int ErrCode)
{
   DbErrorCodes    lDbErr;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lDbErr = mObdDbManager.UpdateSchdDet(lObdScheduleReq, Status, ErrCode);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d SID:%d Schedule Details Update Failed",
            lObdScheduleReq.campId, lObdScheduleReq.clientId, 
            lObdScheduleReq.scheduleReq.scheduleId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP15, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CMPID:%d CID:%d SID:%d Schedule Details Updated",
         lObdScheduleReq.campId, lObdScheduleReq.clientId, 
         lObdScheduleReq.scheduleReq.scheduleId);
   TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP13, lLogText);
   return true;
}

//-------------------------------------------------------------
// METHOD      : SendToIVr 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::SendToIvr(ObdScheduleReq& lObdScheduleReq)
{
   DbErrorCodes    lDbErr;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   KernelMsg      lKernelMsg;

   memset(&lKernelMsg, 0, sizeof(KernelMsg));

   lKernelMsg.kernelMsgType = SCHEDULE_REQ;
   lKernelMsg.scheduleReq   = lObdScheduleReq.scheduleReq;
   if(true == mObdQueApi.WriteToIvr(lKernelMsg))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d SID:%d OA:%s DA:%s AppName:%s Schedule Req Sent to IVR",
            lObdScheduleReq.campId, lObdScheduleReq.clientId, 
            lObdScheduleReq.scheduleReq.scheduleId,
            lObdScheduleReq.scheduleReq.origAddr,
            lObdScheduleReq.scheduleReq.destAddr,
            lObdScheduleReq.scheduleReq.appName);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP11, lLogText);
      ObdUtil::getCurrentTime(&lObdScheduleReq.dispTime);

      
      this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_SUCCESS, RSN_OBD_DSPTCH_SUCCESS);

      /*T(gTrace, printf("%s: Dispatch Time: %02d-%02d-%02d %02d:%02d:%02d\n", gProcessName,
               lObdScheduleReq.dispTime.tm_mday, lObdScheduleReq.dispTime.tm_mon+1, 
               lObdScheduleReq.dispTime.tm_year, lObdScheduleReq.dispTime.tm_hour,
               lObdScheduleReq.dispTime.tm_min, lObdScheduleReq.dispTime.tm_sec););*/

      lDbErr = mObdDbManager.UpdateSchdDet(lObdScheduleReq, IVR_IN_PROCESS, 0);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "CMPID:%d CID:%d SID:%d Schedule Details Update Failed",
               lObdScheduleReq.campId, lObdScheduleReq.clientId, 
               lObdScheduleReq.scheduleReq.scheduleId);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP15, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DB_ERR);
         return false;
      }
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d SID:%d Schedule Details Updated",
            lObdScheduleReq.campId, lObdScheduleReq.clientId, 
            lObdScheduleReq.scheduleReq.scheduleId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP13, lLogText);
      return true;

   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "CMPID:%d CID:%d SID:%d OA:%s DA:%s AppName:%s Failed to send Schedule Req to IVR",
         lObdScheduleReq.campId, lObdScheduleReq.clientId, 
         lObdScheduleReq.scheduleReq.scheduleId,
         lObdScheduleReq.scheduleReq.origAddr,
         lObdScheduleReq.scheduleReq.destAddr,
         lObdScheduleReq.scheduleReq.appName);
   TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP12, lLogText);
   this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_SYS_ERR);
   return false;
} 

//-------------------------------------------------------------
// METHOD      : GenerateEvr
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::GenerateEvr(ObdScheduleReq& lObdScheduleReq, EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason Rsn)
{
   IvrEvrMsg   lIvrEvrMsg;
   struct tm*   lGenTime;
   timeval           tmval;

   memset(&lIvrEvrMsg, '\0', sizeof(IvrEvrMsg));

   gettimeofday(&tmval, NULL);
   lGenTime = localtime(&(tmval.tv_sec));

   lIvrEvrMsg.reqMode         = GUI;
   lIvrEvrMsg.evrEvent        = Evt;
   lIvrEvrMsg.evrCause        = Cause;
   lIvrEvrMsg.evrReason       = Rsn;
   //lIvrEvrMsg.refId           = lObdScheduleReq.scheduleReq.scheduleId;
   lIvrEvrMsg.refId           = lObdScheduleReq.campId;
   lIvrEvrMsg.genTime         = mktime(lGenTime);
   strcpy(lIvrEvrMsg.shortCode, lObdScheduleReq.scheduleReq.origAddr);
   strcpy(lIvrEvrMsg.cldNum   , lObdScheduleReq.scheduleReq.destAddr);
   strcpy(lIvrEvrMsg.clgNum   , lObdScheduleReq.scheduleReq.origAddr);
   sprintf(lIvrEvrMsg.callRefNum, "%d-%d-%d",lObdScheduleReq.clientId, 
           lObdScheduleReq.campId, lObdScheduleReq.scheduleReq.scheduleId);
   lIvrEvrMsg.scheduleId      = lObdScheduleReq.scheduleReq.scheduleId;
   lIvrEvrMsg.campId          = lObdScheduleReq.campId;

   if( false == mIvrEvrApi.GenerateEvr(lIvrEvrMsg))
      return false;

   return true;
}

//-------------------------------------------------------------
// METHOD      : SendAlert
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::SendAlert(ObdScheduleReq& lObdScheduleReq, EnumObdAlertEvt AlertEvt)
{
   ObdAlertMsg    lAlertMsg;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes   lDbErr;
   ObdTTSText   lObdTTSText;
   memset(&lAlertMsg, '\0', sizeof(ObdAlertMsg));

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s ALERT Not Enabled",
         lObdScheduleReq.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
         lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
         lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);

   if(OBD_ALERT_NONE == mCampDet.alertMode)
   {
      gLog.GenerateLog(OBD_DISP16, lLogText);
      return true;
   }

   lAlertMsg.clientId  = mCampDet.clientId; 
   lAlertMsg.alert_evt = AlertEvt;
   lAlertMsg.noti_type = mCampDet.alertMode;

   switch(AlertEvt)
   {
      case OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE:
         {
            if(mCampDet.clientAlertEvt[OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE - 1] == '0'
                  || mCampDet.clientAlertFlg[OBD_CLIENT_FLG_QUOTA] == '1')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }

            lAlertMsg.maxIndex  = 3;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName); 
            sprintf(lAlertMsg.param[1], "%d", mCampDet.cliAllocQuota); 
            sprintf(lAlertMsg.param[2], "%02d-%02d-%04d", mCampDet.expiryDate.tm_mday,
                  mCampDet.expiryDate.tm_mon+1, mCampDet.expiryDate.tm_year+1900); 

            mCampDet.clientAlertFlg[OBD_CLIENT_FLG_QUOTA] = 1;

            ObdClientInfo lClientAlrtInfo;
            memset(&lClientAlrtInfo, '\0', sizeof(ObdClientInfo));
            lClientAlrtInfo.clientId = mCampDet.clientId;
            strcpy(lClientAlrtInfo.alertFlg, mCampDet.clientAlertFlg);

            lDbErr = mObdDbManager.ObdUpdateClientAlrtFlg(lClientAlrtInfo);
            if(lDbErr != DB_NO_ERR)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN,
                     "CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s Update Alert Flg fail",
                     lObdScheduleReq.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
                     lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
                     lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);
               gLog.GenerateLog(DBP15, lLogText);
            }

         }
         break;

      case OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE:
         {
            if(mCampDet.campAlertEvt[OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE - 1] == '0')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }

            lAlertMsg.maxIndex  = 6;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName); 
            sprintf(lAlertMsg.param[1], "%d", mCampDet.cliAllocQuota); 
            sprintf(lAlertMsg.param[2], "%d", mCampDet.cliAvQuota); 
            sprintf(lAlertMsg.param[3], "%s", mCampDet.campName); 
            sprintf(lAlertMsg.param[4], "%d", mCampDet.campQuota); 
            /*           sprintf(lAlertMsg.param[5], "%02d-%02d-%04d %02d:%02d:%02d", 
                         mCampDet.campEndTime.tm_mday,
                         mCampDet.campEndTime.tm_mon+1,
                         mCampDet.campEndTime.tm_year+1900,
                         mCampDet.campEndTime.tm_hour,
                         mCampDet.campEndTime.tm_min,
                         mCampDet.campEndTime.tm_sec); 
                         */
            strftime(lAlertMsg.param[5], 25, "%d-%m-%Y %H:%M:%S", &mCampDet.campEndTime);


         }
         break;
      case OBD_ALERT_CAMP_STOPPED_TIMEZONE:
         {
            if(mCampDet.campAlertEvt[OBD_ALERT_CAMP_STOPPED_TIMEZONE - 1] == '0')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }

            lAlertMsg.maxIndex  = 4;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName); 
            sprintf(lAlertMsg.param[1], "%s",  mCampDet.campName); 
            /*           sprintf(lAlertMsg.param[2], "%02d-%02d-%04d %02d:%02d:%02d", 
                         lObdScheduleReq.startTime.tm_mday,
                         lObdScheduleReq.startTime.tm_mon+1,
                         lObdScheduleReq.startTime.tm_year+1900,
                         lObdScheduleReq.startTime.tm_hour,
                         lObdScheduleReq.startTime.tm_min,
                         lObdScheduleReq.startTime.tm_sec); 
                         sprintf(lAlertMsg.param[3], "%02d-%02d-%04d %02d:%02d:%02d",  
                         lObdScheduleReq.endTime.tm_mday,
                         lObdScheduleReq.endTime.tm_mon+1,
                         lObdScheduleReq.endTime.tm_year+1900,
                         lObdScheduleReq.endTime.tm_hour,
                         lObdScheduleReq.endTime.tm_min,
                         lObdScheduleReq.endTime.tm_sec); 
                         */
            // Start time
            //
            // Check if scheduler holds wrong values
            if ((lObdScheduleReq.startTime.tm_year + 1900 == 1900) || (lObdScheduleReq.startTime.tm_year == 0))
            {
               lDbErr = mObdDbManager.ObdCampStrtTimeFetch(mCampDet,lObdTTSText);
               if(lDbErr == DB_NO_ERR)
               {
                  snprintf(lLogText, MAX_LOG_TEXT_LEN,
                        "CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s Fetching  Camp Time failed",
                        mCampDet.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
                        lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
                        lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);
                  gLog.GenerateLog(DBP15, lLogText);
                  strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdTTSText.startTime);
                  strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdTTSText.endTime);
               }
               else{
                  strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.startTime);
                  strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.endTime);
               }
            }
            else
            {
               strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.startTime);
               strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.endTime);
            }

         }
         break;
      case OBD_ALERT_CAMP_STOPPED_ON_EXPIRY:
         {

            if(mCampDet.campAlertEvt[OBD_ALERT_CAMP_STOPPED_ON_EXPIRY - 1] == '0')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }
            snprintf( lLogText, MAX_LOG_TEXT_LEN,
                  "CMPID:%d CID:%d SID:%d OA:%s DA:%s ET:%02d-%02d-%02d %02d:%02d:%02d Schedule Time Expired",
                  lObdScheduleReq.campId, lObdScheduleReq.clientId,
                  lObdScheduleReq.scheduleReq.scheduleId,
                  lObdScheduleReq.scheduleReq.origAddr,
                  lObdScheduleReq.scheduleReq.destAddr,
                  lObdScheduleReq.endTime.tm_mday, lObdScheduleReq.endTime.tm_mon+1,
                  (lObdScheduleReq.endTime.tm_year)%100, lObdScheduleReq.endTime.tm_hour,
                  lObdScheduleReq.endTime.tm_min, lObdScheduleReq.endTime.tm_sec);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_DISP02, lLogText);


            lAlertMsg.maxIndex  = 7;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName); 
            sprintf(lAlertMsg.param[1], "%s",  mCampDet.campName); 
            /*            sprintf(lAlertMsg.param[2], "%02d-%02d-%04d %02d:%02d:%02d", 
                          lObdScheduleReq.startTime.tm_mday,
                          lObdScheduleReq.startTime.tm_mon+1,
                          lObdScheduleReq.startTime.tm_year+1900,
                          lObdScheduleReq.startTime.tm_hour,
                          lObdScheduleReq.startTime.tm_min,
                          lObdScheduleReq.startTime.tm_sec); 
                          sprintf(lAlertMsg.param[3], "%02d-%02d-%04d %02d:%02d:%02d",  
                          lObdScheduleReq.endTime.tm_mday,
                          lObdScheduleReq.endTime.tm_mon+1,
                          lObdScheduleReq.endTime.tm_year+1900,
                          lObdScheduleReq.endTime.tm_hour,
                          lObdScheduleReq.endTime.tm_min,
                          lObdScheduleReq.endTime.tm_sec); 
                          */

                     // Check if scheduler holds wrong values
            if ((lObdScheduleReq.startTime.tm_year + 1900 == 1900) || (lObdScheduleReq.startTime.tm_year == 0))
            {
               lDbErr = mObdDbManager.ObdCampStrtTimeFetch(mCampDet,lObdTTSText);
               if(lDbErr == DB_NO_ERR)
               {
                  snprintf(lLogText, MAX_LOG_TEXT_LEN,
                        "CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s Fetching Camp Time failed",
                        mCampDet.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
                        lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
                        lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);
                  gLog.GenerateLog(DBP15, lLogText);
                  strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdTTSText.startTime);
                  strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdTTSText.endTime);
               }
               else{
                  strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.startTime);
                  strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.endTime);
               }
            }
            else
            {
               strftime(lAlertMsg.param[2], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.startTime);
               strftime(lAlertMsg.param[3], 25, "%d-%m-%Y %H:%M:%S", &lObdScheduleReq.endTime);
            }

            sprintf(lAlertMsg.param[4], "%d", mCampDet.ListRecCount); 
            sprintf(lAlertMsg.param[5], "%d", mCampDet.successCount); 
            sprintf(lAlertMsg.param[6], "%d", mCampDet.failCount); 
         }
         break;
      case OBD_ALERT_CAMP_ON_25_PERCENT:
         {

            if(mCampDet.campAlertEvt[AlertEvt - 1] == '0' || mCampDet.campAlertFlg[OBD_CAMP_FLG_25_PERCENT] == '1')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }
            mCampDet.campAlertFlg[OBD_CAMP_FLG_25_PERCENT] = '1';

            lAlertMsg.maxIndex  = 5;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName);
            sprintf(lAlertMsg.param[1], "%s", mCampDet.campName);
            sprintf(lAlertMsg.param[2], "%d", mCampDet.ListRecCount);
            sprintf(lAlertMsg.param[3], "%d", mCampDet.successCount);
            sprintf(lAlertMsg.param[4], "%d", mCampDet.failCount);

            lDbErr = mObdDbManager.ObdUpdateCampAlrtFlg (mCampDet.clientId, mCampDet.campId, mCampDet.campAlertFlg);
            if (DB_NO_ERR != lDbErr)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d CID:%d Camp AlertFlg Update Failed",
                     mCampDet.campId, mCampDet.clientId);
               TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
               //gLog.GenerateLog(OBD_ALRT09, lLogText);
               return false;
            }

         }
         break;
      case OBD_ALERT_CAMP_ON_50_PERCENT:
         {

            if(mCampDet.campAlertEvt[AlertEvt - 1] == '0' || mCampDet.campAlertFlg[OBD_CAMP_FLG_50_PERCENT] == '1')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }
            mCampDet.campAlertFlg[OBD_CAMP_FLG_50_PERCENT] = '1';
            lAlertMsg.maxIndex  = 5;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName);
            sprintf(lAlertMsg.param[1], "%s", mCampDet.campName);
            sprintf(lAlertMsg.param[2], "%d", mCampDet.ListRecCount);
            sprintf(lAlertMsg.param[3], "%d", mCampDet.successCount);
            sprintf(lAlertMsg.param[4], "%d", mCampDet.failCount);

            lDbErr = mObdDbManager.ObdUpdateCampAlrtFlg (mCampDet.clientId, mCampDet.campId, mCampDet.campAlertFlg);
            if (DB_NO_ERR != lDbErr)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCampAlrtFlg() CLNTID:%d CAMPID:%d",
                     mCampDet.clientId, mCampDet.campId);
               TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
               //gLog.GenerateLog(OBD_ALRT09, lLogText);
               return false;
            }

         }
         break;
      case OBD_ALERT_CAMP_ON_75_PERCENT:
         {
            if(mCampDet.campAlertEvt[AlertEvt - 1] == '0' || mCampDet.campAlertFlg[OBD_CAMP_FLG_75_PERCENT] == '1')
            {
               gLog.GenerateLog(OBD_DISP16, lLogText);
               return true;
            }
            mCampDet.campAlertFlg[OBD_CAMP_FLG_75_PERCENT] = '1';

            lAlertMsg.maxIndex  = 5;
            sprintf(lAlertMsg.param[0], "%s", mCampDet.clientName);
            sprintf(lAlertMsg.param[1], "%s", mCampDet.campName);
            sprintf(lAlertMsg.param[2], "%d", mCampDet.ListRecCount); 
            sprintf(lAlertMsg.param[3], "%d", mCampDet.successCount); 
            sprintf(lAlertMsg.param[4], "%d", mCampDet.failCount); 

            lDbErr = mObdDbManager.ObdUpdateCampAlrtFlg (mCampDet.clientId, mCampDet.campId, mCampDet.campAlertFlg);
            if (DB_NO_ERR != lDbErr)
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, "DbError in ObdUpdateCampAlrtFlg() CLNTID:%d CAMPID:%d",
                     mCampDet.clientId, mCampDet.campId);
               TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
               //gLog.GenerateLog(OBD_ALRT09, lLogText);
               return false;
            }
         }
         break;

      default: 
         return false;
         break;
   }

   if(false == mObdQueApi.WriteToAlertQueue (lAlertMsg))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s Failed to Send ALERT",
            lObdScheduleReq.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
            lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
            lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_DISP12, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         " CMPID:%d CID:%d AEvt:%d AMode:%d P0:%s P1:%s P2:%s P3:%s P4:%s P5:%s Sent ALERT",
         lObdScheduleReq.campId, mCampDet.clientId, AlertEvt, mCampDet.alertMode,
         lAlertMsg.param[0], lAlertMsg.param[1], lAlertMsg.param[2],
         lAlertMsg.param[3], lAlertMsg.param[4], lAlertMsg.param[5]);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_DISP11, lLogText);

   return true;
}

//-------------------------------------------------------------
// METHOD      : UpdateDlInPrg 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::UpdateDlInPrg(UINT32& campId, int status)
{
   DbErrorCodes    lDbErr;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   lDbErr = mObdDbManager.UpdateDlStatus(campId,0);

   if(DB_NO_ERR != lDbErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "Failed to Update DlStatus and InProgress for CMPID:%d",
            campId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP15, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "Success to Update DlStatus and InProgress for CMPID:%d",
         campId);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP13, lLogText);
   return true;
}

//-------------------------------------------------------------
// METHOD      : Reschedule 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdDisp::Reschedule(ObdScheduleReq& lObdScheduleReq)
{
   DbErrorCodes    lDbErr;
   ObdCampaign     lCampMsg;
   EnumIvrReason   lResult;
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   ObdTTSText lObdTTSText;


   memset(&lCampMsg, 0, sizeof(lCampMsg));

   //Campaign End time reached
   //1. Invoke Api to ReSchedule
   lCampMsg.campId   = lObdScheduleReq.campId;
   lCampMsg.clientId = lObdScheduleReq.clientId;

   lDbErr = mObdDbManager.ObdValSchCampaign(lCampMsg, mObdConfigApi.mHomeTz, lResult,lObdTTSText);

   if(lDbErr != DB_NO_ERR || (lResult != RSN_OBD_SCHLD_SUCCESS && lResult != RSN_OBD_RESCHLD_SUCCESS
            && lResult != RSN_OBD_RETRY_RESCHLD_SUCCESS ))
   {
      if(lResult != RSN_OBD_SCHLD_CAMP_EXCEEDED)
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "CMPID:%d CID:%d SID:%d OA:%s DA:%s Err:%d Result:%d Failed to ReSchedule the Campaign",
               lObdScheduleReq.campId, lObdScheduleReq.clientId,
               lObdScheduleReq.scheduleReq.scheduleId,
               lObdScheduleReq.scheduleReq.origAddr,
               lObdScheduleReq.scheduleReq.destAddr, lDbErr, lResult);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP15, lLogText);
         this->GenerateEvr(lObdScheduleReq, EVT_IVR_OBD_DISPATCH, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_EXPIRY);
         this->UpdateCampStatus(lObdScheduleReq.campId, OBD_CAMP_STATUS_EXPIRED, RSN_OBD_DSPTCH_EXPIRY, lObdScheduleReq);

         // Expiry
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_STOPPED_ON_EXPIRY);
         return false;
      }
   }
   else
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d SID:%d OA:%s DA:%s Err:%d Result:%d Successfuly ReScheduled the Campaign",
            lObdScheduleReq.campId, lObdScheduleReq.clientId,
            lObdScheduleReq.scheduleReq.scheduleId,
            lObdScheduleReq.scheduleReq.origAddr,
            lObdScheduleReq.scheduleReq.destAddr, lDbErr, lResult);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(DBP13, lLogText);

      // Camp Stopped Timezone
      if(lResult == RSN_OBD_RESCHLD_SUCCESS)
         SendAlert(lObdScheduleReq, OBD_ALERT_CAMP_STOPPED_TIMEZONE);


   }

   return true;
}
