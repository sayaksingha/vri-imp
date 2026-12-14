//----------------------------------------------------------------------
// NAME  ObdSchdlRespHandler.cc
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
// Originated: Keerthini AB                            Date: 07-JUN-2013
//----------------------------------------------------------------------

#include "ObdSchdlRespHandler.h"

//-------------------------------------------------------------------------------
// METHOD      : ObdSchdlRespHandler
// DESCRIPTION : Default Constructor
// PARAMETER   : no arguments
// RETURN      : no return value
//-------------------------------------------------------------------------------
ObdSchdlRespHandler::ObdSchdlRespHandler()
{
   mCalDuration = 0;
}

//-------------------------------------------------------------------------------
// METHOD      : ObdSchdlRespHandler
// DESCRIPTION : Default Destructor
// PARAMETER   : no arguments
// RETURN      : no return value
//-------------------------------------------------------------------------------
ObdSchdlRespHandler::~ObdSchdlRespHandler()
{
//   mObdDbManager.Disconnect();
//T(gTrace, printf("%s: DB Disconnected\n", gProcessName););
this->DeInit();

}

//-------------------------------------------------------------------------------
// METHOD      : Init
// DESCRIPTION : Initializes the ObdSchdlRespHandler object. It does following task.
//               -Creates a DB connection
// PARAMETER   : no arguments
// RETURN      : success/failure status
//-------------------------------------------------------------------------------
BOOLEAN ObdSchdlRespHandler::Init()
{

   TEXT           lLogText[MAX_LOG_TEXT_LEN];

       if (true != mObdCfgApi.Init ())
    {
       snprintf (lLogText, MAX_LOG_TEXT_LEN, "ObdCfgApi Init failed. Exiting...");
       gLog.GenerateLog (GSYS04, lLogText);
       TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
       return false;
    }
       
   
    if (true != mObdCfgApi.Init (mObdDbManager,  CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN, "ObdCfgApi Init failed. Exiting...");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (OBD_RSPH01, lLogText);
      return false;
   }
   if (true != mObdMsgQueApi.Init ())
   {
      sprintf(lLogText, "Obd MsgQueApi Initialization failed. Exiting...");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););      
      gLog.GenerateLog (OBD_RSPH02, lLogText);
      return false;
   }

/*   if(DB_NO_ERR != mObdDbManager.Init())
   {
      sprintf(lLogText, "DbManager Init failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_RSPH03, lLogText);
      return false;
   }
*/
   if(false == mObdThrottleMgr.Init())
   {
      sprintf(lLogText, "ThrottleMgr Init failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_RSPH03, lLogText);
      return false;
   }

   if(false == mObdChannelPool.Init(mObdCfgApi.mObdNumOfChannels))
   {
      sprintf(lLogText, "ChannelPool Init failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_RSPH03, lLogText);
      return false;
   }

   if(false == mIvrEvrApi.Init())
   {
      sprintf(lLogText, "EvrApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_RSPH09, lLogText);
      return false;
   }

   return true;

}
//-------------------------------------------------------------------------------
// METHOD      : DeInit
// DESCRIPTION : DeInitializes the ObdSchdlRespHandler object.
// PARAMETER   : no arguments
// RETURN      : success/failure status
//-------------------------------------------------------------------------------
BOOLEAN ObdSchdlRespHandler::DeInit()
{
//   mObdDbManager.Disconnect();
 // this.Init();
 //  return true;
}

//-------------------------------------------------------------------------------
// METHOD      : ReadResponse
// DESCRIPTION : Create Queue
// PARAMETER   : no arguments
// RETURN      : success/failure status
//-------------------------------------------------------------------------------
BOOLEAN ObdSchdlRespHandler::ReadResponse()
{
   TEXT            lLogText[MAX_LOG_TEXT_LEN];
   mEnumIvrReason   = RSN_IVR_NONE;
   memset(&mScheduleRsp, 0, sizeof(mScheduleRsp));

   if(true == mObdMsgQueApi.ReadSchdRsp (mScheduleRsp))
   {      
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "SID:%d status:%d EC:%d ConTm:%ld AnsTm:%ld DisTm:%ld Dtmf:%s CallTime:%ld Rcvd Schd Rsp\n", 
            mScheduleRsp.scheduleId, mScheduleRsp.status, 
            mScheduleRsp.errorCode, mScheduleRsp.connectTime, 
            mScheduleRsp.answerTime, 
            mScheduleRsp.disconnectTime,
            mScheduleRsp.dtmf, mScheduleRsp.callTime);

      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_RSPH04, lLogText);
      if(mScheduleRsp.status == IVR_FAILED)
      {
         switch((int)mScheduleRsp.errorCode)
         {
            case 17:
            {
              mEnumIvrReason = RSN_OBD_RSP_BUSY;
              break;
            }
            case 18:
            {
              mEnumIvrReason = RSN_OBD_RSP_NO_ANSWER;
              break;
            }
            case 19:
            {
              mEnumIvrReason = RSN_OBD_RSP_NO_ANSWER;
              break;
            }
            case 20:
            {
              mEnumIvrReason = RSN_OBD_RSP_NO_REACH;
              break;
            }
            case 21:
            {
              mEnumIvrReason = RSN_OBD_RSP_SWITCH_OFF;
              break;
            }
            case 27:
            {
               mEnumIvrReason = RSN_OBD_RSP_SWITCH_OFF;
               break;
            }
            case 34:
            case 41:
            case 44:
            {
               mEnumIvrReason = RSN_OBD_RSP_CHANNEL_NOT_AVAILABLE;
               break;   
            }
            default:
            {
               mEnumIvrReason = RSN_OBD_RSP_OTHERS;
               break;
            }
         }
      }

      return true;
   }
   return false;
}

//-------------------------------------------------------------------------------
// METHOD      : ProcessResponse
// DESCRIPTION : Create Queue
// PARAMETER   : no arguments
// RETURN      : success/failure status
//-------------------------------------------------------------------------------
BOOLEAN ObdSchdlRespHandler::ProcessResponse()
{

   TEXT      lLogText[MAX_LOG_TEXT_LEN];
   UINT32    lClDur;
   UINT32    lClTime;
   UINT32    lSetUpDur;
   UINT32    lSetTime;
   INT32     lTptErr        = 0;

   mClientId  = 0;
   mCampId    = 0;
   mQuotaSet  = 0;

   //Get the ScheduleReq Details from ScheduledId 

/*
      if (true != mObdCfgApi.Init (mObdDbManager,  CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
  {
     snprintf (lLogText, MAX_LOG_TEXT_LEN, "ObdCfgApi Init failed. Exiting...");
     TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
     gLog.GenerateLog (OBD_RSPH01, lLogText);
     return false;
  }
  */
   if(DB_NO_ERR != mObdDbManager.GetClientSchDetails(mScheduleRsp.scheduleId, 
            mClientId, mCampId))
   {
      snprintf( lLogText,MAX_LOG_TEXT_LEN,
            "Failed to Get Details for SID:%d", mScheduleRsp.scheduleId);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (OBD_RSPH07, lLogText);
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_FAILURE, RSN_OBD_DB_ERR);
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "Fetched CID:%d CMPID:%d SID:%d", 
         mClientId, mCampId,mScheduleRsp.scheduleId);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_RSPH04, lLogText);

   if(mObdCfgApi.mObdQuotaFactor == 1)
   {
      if(mScheduleRsp.answerTime != 0)
         mCalDuration  = mScheduleRsp.disconnectTime - mScheduleRsp.answerTime;
      else
         mCalDuration = 0;

      if(mScheduleRsp.connectTime != 0)
         mSetupDuration = mScheduleRsp.disconnectTime - mScheduleRsp.connectTime;
      else
         mSetupDuration = mScheduleRsp.disconnectTime - mScheduleRsp.callTime;
   }
   else if(mObdCfgApi.mObdQuotaFactor == 2)
   {    
      if(mScheduleRsp.answerTime != 0)
         lClDur  = mScheduleRsp.disconnectTime - mScheduleRsp.answerTime;
      else
         lClDur = 0;
      if(mScheduleRsp.connectTime != 0)
         lSetUpDur = mScheduleRsp.disconnectTime - mScheduleRsp.connectTime;
      else
         lSetUpDur = mScheduleRsp.disconnectTime - mScheduleRsp.callTime;

      /*lClDur  = mScheduleRsp.disconnectTime - mScheduleRsp.answerTime;
      lSetUpDur = mScheduleRsp.disconnectTime - mScheduleRsp.connectTime;*/

      lClTime = lClDur/60;
      lSetTime = lSetUpDur/60;

      if((lClDur%60) == 0)
         mCalDuration = (lClTime*60);
      else
         mCalDuration = (lClTime*60) + 60;

      if((lSetTime%60) == 0)
         mSetupDuration = (lSetTime*60);
      else
         mSetupDuration = (lSetTime*60) + 60;
   }

   //FREE CHANNEL
   if(false == mObdChannelPool.FreeChannel())
   {
      snprintf( lLogText,MAX_LOG_TEXT_LEN,
            "Channel Free Failed for CID:%d CMPID:%d Err:%d\n",
            mClientId, mCampId, lTptErr);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (OBD_RSPH08, lLogText);
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_FAILURE, RSN_OBD_RSP_FREE_CHANNEL);
   }
   else
   {
      T(gTrace, printf("%s: Channel freed SID:%d\n",
               gProcessName, mScheduleRsp.scheduleId););
   }

   if(mObdCfgApi.mObdCalDurConsd == 1)
      mQuotaSet = mCalDuration;

   else if(mObdCfgApi.mObdCalDurConsd == 2)
      mQuotaSet = mSetupDuration;
   //Disllocate the Throttle
   lTptErr = mObdThrottleMgr.DisllocateChannel(mClientId,mCampId, mQuotaSet);
   if(lTptErr != RSN_OBD_TPT_SUCCESS)
   {
      snprintf( lLogText,MAX_LOG_TEXT_LEN,
            "Throttle Dislocation Failed for CID:%d CMPID:%d Err:%d\n",
            mClientId, mCampId, lTptErr);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_FAILURE, RSN_OBD_DSPTCH_THROTTLE);
      gLog.GenerateLog (OBD_RSPH08, lLogText);
   }
   else
   {
      T(gTrace, printf("%s: Tpt Dislocation success CMPID:%d CID:%d SID:%d CDUR:%d, SDUR:%d QU:%d\n", 
               gProcessName, mCampId, mClientId, mScheduleRsp.scheduleId, mCalDuration, mSetupDuration, mQuotaSet););
   }
   if(DB_NO_ERR != mObdDbManager.UpdateSchdStatus (mScheduleRsp.scheduleId, mScheduleRsp.status, 
            mScheduleRsp.errorCode, mCalDuration, 
            mSetupDuration, mScheduleRsp.dtmf, mObdCfgApi.mHomeTz, mQuotaSet))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Process Schedule Response failed SID:%d status:%d EC:%d ConTm:%ld AnsTm:%ld DisTm:%ld ",
            mScheduleRsp.scheduleId, mScheduleRsp.status,
            mScheduleRsp.errorCode, mScheduleRsp.connectTime,
            mScheduleRsp.answerTime,
            mScheduleRsp.disconnectTime);

      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_FAILURE, RSN_OBD_DB_ERR); 
      gLog.GenerateLog (OBD_RSPH05, lLogText);
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "SID:%d status:%d EC:%d ConTm:%ld AnsTm:%ld DisTm:%ld Rsp Processed successfully",
         mScheduleRsp.scheduleId, mScheduleRsp.status,
         mScheduleRsp.errorCode, mScheduleRsp.connectTime,
         mScheduleRsp.answerTime, mScheduleRsp.disconnectTime);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_RSPH06, lLogText);

   if(mScheduleRsp.status == IVR_DELIVERED)
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_SUCCESS, RSN_IVR_NONE);
   else if(mScheduleRsp.status == IVR_FAILED)
      this->GenerateEvr(mScheduleRsp, EVT_IVR_OBD_RSP, CAS_IVR_OBD_FAILURE, mEnumIvrReason);

   return true;
}
//-------------------------------------------------------------
// METHOD      : GenerateEvri
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdSchdlRespHandler::GenerateEvr(ScheduleRsp& lScheduleRsp, EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason Rsn)
{
   IvrEvrMsg   lIvrEvrMsg;
   struct tm   *lGenTime;
   timeval           tmval;

   memset(&lIvrEvrMsg, '\0', sizeof(IvrEvrMsg));

   gettimeofday(&tmval, NULL);
   lGenTime = localtime(&(tmval.tv_sec));

   lIvrEvrMsg.reqMode         = GUI;
   lIvrEvrMsg.evrEvent        = Evt;
   lIvrEvrMsg.evrCause        = Cause;
   lIvrEvrMsg.evrReason       = Rsn;
   //lIvrEvrMsg.refId           = lScheduleRsp.scheduleId;
   lIvrEvrMsg.refId           = mCampId;
   lIvrEvrMsg.genTime         = mktime(lGenTime);
   //strcpy(lIvrEvrMsg.callRefNum, lScheduleRsp.callRefNum);
   sprintf(lIvrEvrMsg.callRefNum, "%d-%d-%d", mClientId,mCampId, lScheduleRsp.scheduleId);
   strcpy(lIvrEvrMsg.shortCode, lScheduleRsp.origAddr);
   strcpy(lIvrEvrMsg.cldNum   , lScheduleRsp.destAddr);
   strcpy(lIvrEvrMsg.clgNum   , lScheduleRsp.origAddr);
   lIvrEvrMsg.duration         = mQuotaSet;
   lIvrEvrMsg.scheduleId      = lScheduleRsp.scheduleId;
   lIvrEvrMsg.campId          = mCampId;

   if( false == mIvrEvrApi.GenerateEvr(lIvrEvrMsg))
      return false;

   return true;
}

