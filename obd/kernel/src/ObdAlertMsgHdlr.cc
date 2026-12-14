static const char* id="@(#) $Id: ObdAlertMsgHdlr.cc,v 1.1.4.2 2016/04/12 21:59:52 shijuc Exp $";
//----------------------------------------------------------------------
// NAME ObdAlertMsgHdlr.cc
// 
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
// Originated:Prajwal S                               Date: 15-NOV-2013
//----------------------------------------------------------------------

#include "ObdAlertMsgHdlr.h"
ObdConfigApi gObdCfgApi;
TEXT                   gKannelApiType[OBD_MAX_PATH_LEN];
TEXT                   gKannelApiHost[OBD_MAX_PATH_LEN];
TEXT                   gKannelApiUserName[OBD_MAX_PATH_LEN];
TEXT                   gKannelApiPass[OBD_MAX_PATH_LEN];

extern CTrace   gTrace;
extern TEXT     gLogText[MAX_LOG_TEXT_LEN + 1];
extern TEXT     gProcessName[MAX_PROCESS_NAME + 1];
//-------------------------------------------------------------
//  METHOD     : Constructor
//  NAME       : ObdAlertMsgHdlr
//  DESCRIPTION:
//  PARAMETER  : None
//  RETURN     : 
//-------------------------------------------------------------
ObdAlertMsgHdlr::ObdAlertMsgHdlr()
{
   memset(&mAlertMsg, '\0', sizeof(mAlertMsg));
   memset(&mGgiGenMsg, '\0', sizeof(mGgiGenMsg));
   memset(&mObdSmsAlertInfo, '\0', sizeof(mObdSmsAlertInfo)); 
   memset(&mObdClientAlertInfo, '\0', sizeof(mObdClientAlertInfo));
}

//-------------------------------------------------------------
// METHOD      : Destructor
// NAME        : ~ObdAlertMsgHdlr
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdAlertMsgHdlr::~ObdAlertMsgHdlr()
{
   this->DeInit();
}

//-------------------------------------------------------------
// METHOD      : Init
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::Init()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT      *lGgiDbName = NULL;
   
   if ( (lGgiDbName = getenv ("GGI_DB_NAME")) != NULL)
   {
      strcpy (mGgiDbName, lGgiDbName);
   }
   else
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "GGI_DB_NAME env not set. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if (true != mObdConfigApi.Init ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "CfgApi Initialization failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if (true != mObdQueApi.Init ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "QueApi Initialization failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if(false == mIvrEvrApi.Init())
   {
      sprintf(lLogText, "EvrApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if (true != CreateIPC())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CreateIPC  failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   
      if (false == ReadConfigData())
   {
      return false;
   }

   /* 
   if(DB_NO_ERR != mObdDbManager.Init(0))
   {
      sprintf(lLogText, "DbManager Init failed Exiting...");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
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

   if(false == LoadClientAlertInfo())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "ClientAlertHT Init failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if(false == LoadSmsAlertInfo())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "SmsAlertHT Init  failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadKernelCfg()
// DESCRIPTION : Reads Config Data from system.cfg
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
// THROWS      : none
//--------------------------------------------------------------
BOOLEAN  ObdAlertMsgHdlr:: ReadKernelCfg()
{
   CfgRead           lCfgRead(gProcessName);
   ConfigReturn      lCfgRet;
   TEXT              lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (false == lCfgRead.CfgInit("system.cfg") )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Could not open file %s",
            "system.cfg");
      TERR(gTrace, printf("%s: Could not open file %s\n",
               gProcessName, "system.cfg"););
      gLog.GenerateLog(GSYS10, lLogText);
      return false;
   }

   if (lCfgRead.GetConfigStr ("OBD_KANNEL_API_HOST", gKannelApiHost,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_KANNEL_API_HOST");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_KANNEL_API_HOST");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_KANNEL_API_HOST = %s\n",
            gProcessName, gKannelApiHost););

   if (lCfgRead.GetConfigStr ("OBD_KANNEL_API_TYPE", gKannelApiType,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_KANNEL_API_TYPE");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_KANNEL_API_TYPE");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_KANNEL_API_TYPE = %s\n",
            gProcessName,gKannelApiType););


   if (lCfgRead.GetConfigStr ("OBD_KANNEL_API_USER_NAME",gKannelApiUserName,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_KANNEL_API_USER_NAME");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_KANNEL_API_USER_NAME");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_KANNEL_API_USER_NAME = %s\n",
            gProcessName, gKannelApiUserName););


   if (lCfgRead.GetConfigStr ("OBD_KANNEL_API_PASS", gKannelApiPass,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_KANNEL_API_PASS");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_KANNEL_API_PASS");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_KANNEL_API_PASS = %s\n",
            gProcessName, gKannelApiPass););

return true;
}
//-------------------------------------------------------------
// METHOD      : ReadConfigData()
// DESCRIPTION : Reads Config Data
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
// THROWS      : none
//-------------------------------------------------------------
BOOLEAN  ObdAlertMsgHdlr:: ReadConfigData()
{
   TEXT        lLogText[MAX_LOG_TEXT_LEN];


   if (false == ReadKernelCfg())
   {
      sprintf(lLogText,"Kernel Configuration reading failed. Exiting...");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText);)
         gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return true;

}

//----------------------------------------------------------------------
// METHOD NAME : ReloadConfig
// DESCRIPTION : Reloads the Configuration
// PARAMETERS  : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::ReloadConfig ()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT      *lGgiDbName = NULL;

   if ( (lGgiDbName = getenv ("GGI_DB_NAME")) != NULL)
   {
      strcpy (mGgiDbName, lGgiDbName);
   }

   mObdConfigApi.ReloadConfig();

   if (mObdCADetHash.SetHashMemoryPtr ((void *)mpObdCAInfoPtr, true)
         != SHT_SUCCESS)
   {
      snprintf (lLogText,MAX_LOG_TEXT_LEN, "Failed to set ClientAlertDetInfoHT memory pointer");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }


   if(false == LoadClientAlertInfo())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "ClientAlertHT Init failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   }

   if (mObdSADetHash.SetHashMemoryPtr ((void *)mpObdAlertMsgHashInfo, true)
         != SHT_SUCCESS)
   {
      snprintf (lLogText,MAX_LOG_TEXT_LEN, "Failed to set ObdSmsAlertInfoHash table memory pointer");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if(false == LoadSmsAlertInfo())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "SmsAlertHT Init  failed. Exiting...");
      gLog.GenerateLog (GSYS04, lLogText);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : DeInit
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
void ObdAlertMsgHdlr::DeInit()
{
   mObdDbManager.Disconnect();
}


//----------------------------------------------------------------------
// METHOD      : CreateIPC
// DESCRIPTION :
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::CreateIPC()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN + 1] ="";
   BOOLEAN   lCAShmCreated = false;
   BOOLEAN   lSAShmCreated = false;
   UINT32    lMaxShmSize = 0;
   INT32     lShmId;


   //----------------------------------------------------------------
   //          Creating the Client Alert Info shared memory
   //----------------------------------------------------------------
   mObdCADetHash.SetBucketCount(MAX_OBD_CLIENTS);
   lMaxShmSize =  mObdCADetHash.GetHashTableSize();

   lShmId = shmget(mObdConfigApi.mClientAlertDetInfoKey, lMaxShmSize,IPC_PERM);

   if(lShmId < 0)
   {
      lShmId = shmget(mObdConfigApi.mClientAlertDetInfoKey, lMaxShmSize, IPC_CREAT|IPC_PERM);

      if (lShmId < 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Failed to create shared memory. SHM_OBD_CLIENT_ALRT_DET_INFO_KEY ShmId:%d ShmKey:%d Size:%d",
               lShmId, mObdConfigApi.mClientAlertDetInfoKey, lMaxShmSize);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS06, lLogText);
         return false;
      }
      else
      {
         lCAShmCreated = true;
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Shared memory created. SHM_OBD_CLIENT_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
               lShmId, mObdConfigApi.mClientAlertDetInfoKey);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS18, lLogText);
      }
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Shared memory already exist. SHM_OBD_CLIENT_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mClientAlertDetInfoKey);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS18, lLogText);
   }

   mpObdCAInfoPtr = (ObdClientAlertInfo*) shmat (lShmId,(void*)0,0);

   if (mpObdCAInfoPtr == NULL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Failed to attach SHM_OBD_CLIENT_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mClientAlertDetInfoKey);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS06, lLogText);
      return false;
   }
   else
   {
      T(gTrace, printf("%s: ClientAlertDetInfoHT Attach - success\n", gProcessName););
   }

   if (lCAShmCreated == true)
   {
      T(gTrace, printf("%s: ClientAlertDetInfoHT MemSet\n", gProcessName););
      memset(mpObdCAInfoPtr, 0, lMaxShmSize);
   }

   if (mObdCADetHash.SetHashMemoryPtr ((void *)mpObdCAInfoPtr, lCAShmCreated) 
         != SHT_SUCCESS)
   {
      snprintf (lLogText,MAX_LOG_TEXT_LEN, "Failed to set ClientAlertDetInfoHT memory pointer");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   //----------------------------------------------------------------
   //          Creating the Alert Msg Info shared memory
   //----------------------------------------------------------------

   lShmId = 0;
   mObdSADetHash.SetBucketCount(OBD_MAX_ALERT_EVTS);
   lMaxShmSize =  mObdSADetHash.GetHashTableSize();


   lShmId = shmget(mObdConfigApi.mSmsAlertDetInfoKey, lMaxShmSize, IPC_PERM);


   if(lShmId < 0)
   {

      lShmId = shmget(mObdConfigApi.mSmsAlertDetInfoKey, lMaxShmSize, IPC_CREAT|IPC_PERM);

      if (lShmId < 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Failed to create shared memory. SHM_OBD_SMS_ALRT_DET_INFO_KEY ShmId:%d ShmKey:%d Size:%d",
               lShmId, mObdConfigApi.mSmsAlertDetInfoKey, lMaxShmSize);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS06, lLogText);
         return false;
      }
      else
      {
         lSAShmCreated = true;
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Shared memory created. SHM_OBD_SMS_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
               lShmId, mObdConfigApi.mSmsAlertDetInfoKey);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS18, lLogText);
      }
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Shared memory already exist. SHM_OBD_SMS_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mSmsAlertDetInfoKey);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS18, lLogText);
   }

   mpObdAlertMsgHashInfo = (ObdSmsAlertInfo*) shmat (lShmId,(void*)0,0);

   if (mpObdAlertMsgHashInfo == NULL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Failed to attach SHM_OBD_SMS_ALRT_DET_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mSmsAlertDetInfoKey);
      TERR(gTrace, printf("%s :%s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS06, lLogText);
      return false;
   }
   else
   {
      T(gTrace, printf("%s: SmsAlertInfoShm Attach - success\n", gProcessName););
   }

   if (lSAShmCreated == true)
   {
      T(gTrace, printf("%s: SmsAlertInfoShm MemSet\n", gProcessName););
      memset(mpObdAlertMsgHashInfo, 0, lMaxShmSize);
   }

   if (mObdSADetHash.SetHashMemoryPtr ((void *)mpObdAlertMsgHashInfo, lSAShmCreated)
         != SHT_SUCCESS)
   {
      snprintf (lLogText,MAX_LOG_TEXT_LEN, "Failed to set ObdSmsAlertInfoHash table memory pointer");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   return true;
}


//-------------------------------------------------------------
// NAME        : LoadClientAlertInfo
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::LoadClientAlertInfo()
{
   TEXT                  lHashKey[OBD_CLIENT_ALERT_DET_KEY_SIZE + 1] = "";
   TEXT                  lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT                  lLogText2[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes          lDbErr   = DB_NO_ERR;
   HashTableError        lHashErr = SHT_FAILURE;
   ObdClientAlertInfo    lObdClientAlertInfo;
   UINT32                lRecCount = 0;

   while( lDbErr == DB_NO_ERR )
   {
      memset(&lObdClientAlertInfo, '\0', sizeof(ObdClientAlertInfo));

      lDbErr = mObdDbManager.GetClientAlertDet(lObdClientAlertInfo);

      if(DB_NO_ERR == lDbErr)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CID:%d AM:%d ANum:%s Email:%s AEvt:%s\n",
               lObdClientAlertInfo.clientId,
               lObdClientAlertInfo.alertMode,
               lObdClientAlertInfo.alertNum,
               lObdClientAlertInfo.email,
               lObdClientAlertInfo.alertEvents
               );

         snprintf(lHashKey, OBD_CLIENT_ALERT_DET_KEY_SIZE,"%d", lObdClientAlertInfo.clientId);
         lHashErr = (HashTableError)mObdCADetHash.Insert(lHashKey, lObdClientAlertInfo);

         if(SHT_SUCCESS != lHashErr)
         {
            if(SHT_KEY_ALREADY_EXIST == lHashErr)
            {
               lHashErr = (HashTableError)mObdCADetHash.Replace(lHashKey, lObdClientAlertInfo);
               if(SHT_SUCCESS != lHashErr)
               {
                  snprintf(lLogText2,MAX_LOG_TEXT_LEN, "%s HTErr:%d", lLogText, lHashErr);
                  TERR(gTrace, printf("%s: %s Client AlertDet HTI failed\n", gProcessName, lLogText2););
                  gLog.GenerateLog(OBD_ALTMGR01, lLogText2); 
                  return false;
               }
            }
            else
            {
               snprintf(lLogText2,MAX_LOG_TEXT_LEN, "%s HTErr:%d", lLogText, lHashErr);
               TERR(gTrace, printf("%s: %s Client AlertDet HTI failed\n", gProcessName, lLogText););
               gLog.GenerateLog(OBD_ALTMGR01, lLogText2); 
               return false;
            }
         }
         T(gTrace, printf("%s: %s Client AlertDet HTI success\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR02, lLogText);
         lRecCount++;
      }
      else if(lDbErr !=  DB_NO_RECORD_FOUND_ERR) 
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to get Client Alert Det from DB DbErr:%d\n", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR03, lLogText);
         return false;
      }
   }

   snprintf(lLogText,MAX_LOG_TEXT_LEN, "%d Client Alert Det Loaded into CAHash", lRecCount);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR12, lLogText);
   return true;
}

//-------------------------------------------------------------
// NAME        : LoadSmsAlertInfo
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::LoadSmsAlertInfo()
{
   ObdSmsAlertInfo            lObdSmsAlertInfo;
   DbErrorCodes               lDbErr   = DB_NO_ERR;
   TEXT                       lHashKey[OBD_ALERT_EVT_DET_KEY_SIZE + 1] = "";
   HashTableError             lHashErr = SHT_FAILURE;
   TEXT                       lLogText[MAX_SMS_MSG_LEN + 1] = "";
   TEXT                       lLogText2[MAX_LOG_TEXT_LEN + 1] = "";
   UINT32                     lRecCount = 0;

   while( lDbErr == DB_NO_ERR )
   {
      memset(&lObdSmsAlertInfo, '\0', sizeof(lObdSmsAlertInfo));

      lDbErr = mObdDbManager.GetSmsAlertDet(lObdSmsAlertInfo);

      if(DB_NO_ERR == lDbErr)
      {

         snprintf(lLogText, MAX_SMS_MSG_LEN,
               "EvtNo:%d OA:%s SmsOT:%d SmsNP:%d SmsDcs:%d AlertSuper:%d AlertAdmin:%d sms:%s\n", 
               lObdSmsAlertInfo.eventNum,
               lObdSmsAlertInfo.origAddr,
               lObdSmsAlertInfo.smsOT,
               lObdSmsAlertInfo.smsNP,
               lObdSmsAlertInfo.smsDcs,
               lObdSmsAlertInfo.alertSuper,
               lObdSmsAlertInfo.alertAdmin,
               lObdSmsAlertInfo.smsMsg);

         snprintf(lHashKey, OBD_ALERT_EVT_DET_KEY_SIZE, "%d", lObdSmsAlertInfo.eventNum);
         lHashErr = (HashTableError)mObdSADetHash.Insert(lHashKey, lObdSmsAlertInfo);

         if(SHT_SUCCESS != lHashErr)
         {
            if(SHT_KEY_ALREADY_EXIST == lHashErr)
            {
               lHashErr = (HashTableError)mObdSADetHash.Replace(lHashKey, lObdSmsAlertInfo);

               if(SHT_SUCCESS != lHashErr)
               {
                  snprintf(lLogText2,MAX_LOG_TEXT_LEN, "%s HTErr:%d", lLogText, lHashErr);
                  TERR(gTrace, printf("%s: %s SmsAlert Det HTI failed\n", gProcessName, lLogText2););
                  gLog.GenerateLog(OBD_ALTMGR01, lLogText2);
                  return false;
               }
            }
            else
            {
               snprintf(lLogText2,MAX_LOG_TEXT_LEN, "%s HTErr:%d", lLogText, lHashErr);
               TERR(gTrace, printf("%s: %s SmsAlert Det HTI failed\n", gProcessName, lLogText2););
               gLog.GenerateLog(OBD_ALTMGR01, lLogText2);
               return false;
            }
         }
         T(gTrace, printf("%s: %s SmsAlert Det HTI success\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR02, lLogText);
         lRecCount++;
      }
      else if(lDbErr != DB_NO_RECORD_FOUND_ERR )
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to get SmsAlert Det from DB DbErr:%d\n", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR03, lLogText);
         return false;
      }

   }
   snprintf(lLogText,MAX_LOG_TEXT_LEN, "%d SmsAlert Det Loaded into SAHash", lRecCount);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR13, lLogText);
   return true;
}

//-------------------------------------------------------------
// NAME        : ReadRequest
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::ReadRequest()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   memset(&mAlertMsg, '\0', sizeof(mAlertMsg));

   if(false == mObdQueApi.ReadFromAlertQueue(mAlertMsg))
   {
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "Rcvd Alert Req. CID:%d, AEvt:%d, NotiTy:%d MaxIndx:%d"
         " P1:%s P2:%s P3:%s P4:%s P5:%s P6:%s P7:%s P8:%s P9:%s P10:%s",
         mAlertMsg.clientId, mAlertMsg.alert_evt, 
         mAlertMsg.noti_type, mAlertMsg.maxIndex,
         mAlertMsg.param[0], mAlertMsg.param[1], mAlertMsg.param[2], mAlertMsg.param[3],
         mAlertMsg.param[4], mAlertMsg.param[5], mAlertMsg.param[6], mAlertMsg.param[7], 
         mAlertMsg.param[8], mAlertMsg.param[9]);

   T(gTrace, printf("%s: %s\n", 
            gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR04, lLogText);
   return true;
}


//-------------------------------------------------------------
// NAME        : GetClientDet
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::GetClientDet()
{
   HashTableError    lHashErr = SHT_FAILURE;
   TEXT              lHashKey[OBD_CLIENT_ALERT_DET_KEY_SIZE + 1] = "";
   TEXT              lLogText[MAX_LOG_TEXT_LEN] = "";

   memset(&mObdClientAlertInfo, '\0', sizeof(mObdClientAlertInfo));

   snprintf(lHashKey, OBD_CLIENT_ALERT_DET_KEY_SIZE, "%d", mAlertMsg.clientId);
   lHashErr = (HashTableError)mObdCADetHash.Get(lHashKey, mObdClientAlertInfo);
   if(SHT_SUCCESS != lHashErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Client Alert Det HTG failed CID:%d \n",
            mAlertMsg.clientId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALTMGR05, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "Client Alert Det HTG Success CID:%d NotiTy:%d Email:%s DA:%s ",
         mAlertMsg.clientId,
         mObdClientAlertInfo.alertMode,
         mObdClientAlertInfo.email,
         mObdClientAlertInfo.alertNum);

   TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR06, lLogText);
   return true;
}

//-------------------------------------------------------------
// NAME        : GetSmsAlertDet
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::GetSmsAlertDet()
{
   HashTableError             lHashErr = SHT_FAILURE;
   TEXT                       lHashKey[OBD_ALERT_EVT_DET_KEY_SIZE + 1] = "";
   TEXT                       lLogText[MAX_SMS_MSG_LEN + 1] = "";

   memset(&mObdSmsAlertInfo, '\0', sizeof(mObdSmsAlertInfo));

   snprintf(lHashKey, OBD_ALERT_EVT_DET_KEY_SIZE, "%d", mAlertMsg.alert_evt);
   lHashErr = (HashTableError)mObdSADetHash.Get(lHashKey, mObdSmsAlertInfo);
   if(SHT_SUCCESS != lHashErr)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "SmsAlert Det HTG failed CID %d Evt:%d ",
            mAlertMsg.clientId, mAlertMsg.alert_evt);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_ALTMGR05, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_SMS_MSG_LEN,
         "SmsAlert Det HTG Success AEvt:%d OA:%s SmsOT:%d SmsNP:%d AlrtAdmin:%d AlertSuper:%d Sms:%s\n",
         mObdSmsAlertInfo.eventNum,
         mObdSmsAlertInfo.origAddr,
         mObdSmsAlertInfo.smsOT,
         mObdSmsAlertInfo.smsNP,
         mObdSmsAlertInfo.alertAdmin,
         mObdSmsAlertInfo.alertSuper,
         mObdSmsAlertInfo.smsMsg
         );
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR06, lLogText);
   return true;
}


//-------------------------------------------------------------
// NAME        :PopulateGgiMsg
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::PopulateGgiMsg()
{
   TEXT           lLogText[MAX_LOG_TEXT_LEN] = "";

   memset(&mGgiGenMsg, '\0', sizeof(mGgiGenMsg));

   time_t               lCurrTime = time(NULL);

   mGgiGenMsg.scheduledDeliveryTime = *localtime(&lCurrTime);
   mGgiGenMsg.eventNum   = RSN_OBD_ALT_SMS;
   mGgiGenMsg.appId      = 0;
   mGgiGenMsg.recordId   = mAlertMsg.clientId;

   mGgiGenMsg.origAddress.addrType     = mObdSmsAlertInfo.smsOT;
   mGgiGenMsg.origAddress.numPlan      = mObdSmsAlertInfo.smsNP;
   strncpy(mGgiGenMsg.origAddress.addrValue, mObdSmsAlertInfo.origAddr, strlen(mObdSmsAlertInfo.origAddr));

   mGgiGenMsg.destAddress.addrType     = ADDR_INTERNATIONAL;
   mGgiGenMsg.destAddress.numPlan      = PLAN_ISDN;
   mGgiGenMsg.instanceId               = 1;
   mGgiGenMsg.languageId               = mObdSmsAlertInfo.smsDcs;
   strcpy(mGgiGenMsg.destAddress.addrValue, mObdClientAlertInfo.alertNum);

   this->FormatSms();

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "Populating GGIMsg Success CID:%d AEvt:%d SmsOT:%d SmsNP:%d SmsDcs:%d ANum:%s\n",
         mGgiGenMsg.recordId,
         mGgiGenMsg.eventNum,
         mGgiGenMsg.origAddress.addrType,
         mGgiGenMsg.destAddress.numPlan,
         mGgiGenMsg.languageId,
         mGgiGenMsg.destAddress.addrValue);

   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR07, lLogText);   

   return true;
}

//-------------------------------------------------------------
// NAME        : SendSms
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::SendSms()
{
   DbErrorCodes   lDbErr  = DB_NO_ERR;
   TEXT           lLogText[MAX_LOG_TEXT_LEN] = "";
   TEXT           encodedSMS[TTS_MAX_LEN];
   INT16          itr = 0;
   INT16          index = 0;
   TEXT           url[TTS_MAX_LEN];
   TEXT           ttsCurlCmd[TTS_MAX_LEN];
   INT16          res;

   if( 0 ==  mObdConfigApi.mAlertNotiGgiInterface)
   {
      /* if(false == mObdQueApi.WriteToGgi(mGgiGenMsg))
         {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "CID:%d Evt:%d OA:%s DA:%s SDLen:%d InfcId:%d LangId:%d Send to GGI failed [Q]\n",
         mGgiGenMsg.recordId,
         mGgiGenMsg.eventNum,
         mGgiGenMsg.origAddress.addrValue,
         mGgiGenMsg.destAddress.addrValue,
         mGgiGenMsg.genDataLen[0],
         mGgiGenMsg.interfaceId,
         mGgiGenMsg.languageId);

         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR09, lLogText);
         return false;
         }

*/
      for (index = 0, itr = 0;
            mGgiGenMsg.genData[index] != '\0' && itr < (int)sizeof(encodedSMS) - 4;
            index++)
      {
         TEXT smsData = mGgiGenMsg.genData[index];
         if (smsData == ' ') { encodedSMS[itr++] = '%'; encodedSMS[itr++] = '2'; encodedSMS[itr++] = '0'; }
         else if (smsData == ',') { encodedSMS[itr++] = '%'; encodedSMS[itr++] = '2'; encodedSMS[itr++] = 'C'; }
         else if (smsData == ':') { encodedSMS[itr++] = '%'; encodedSMS[itr++] = '3'; encodedSMS[itr++] = 'A'; }
         else encodedSMS[itr++] = smsData;
      }
      encodedSMS[itr] = '\0';

/*      snprintf(url, sizeof(url),
            "http://127.0.0.1:13013/cgi-bin/sendsms?username=%s&password=%s&to=%s&from=%s&text=%s",
            "testuser",
            "testpass",
            mGgiGenMsg.destAddress.addrValue,
            mGgiGenMsg.origAddress.addrValue,
            encodedSMS
            );
*/

      snprintf(url, sizeof(url),
         "%s://%s/cgi-bin/sendsms?username=%s&password=%s&to=%s&from=%s&text=%s",
         gKannelApiType,          
         gKannelApiHost,          
         gKannelApiUserName,           
         gKannelApiPass,               
         mGgiGenMsg.destAddress.addrValue,
         mGgiGenMsg.origAddress.addrValue,
         encodedSMS
         );

      snprintf(ttsCurlCmd, sizeof(ttsCurlCmd), "curl -s \"%s\"", url);
      res = system(ttsCurlCmd);

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CID:%d Evt:%d OA:%s DA:%s SDLen:%d InfcId:%d LangId:%d Sent to kannel gateway and system output is %d: \n",
            mGgiGenMsg.recordId,
            mGgiGenMsg.eventNum,
            mGgiGenMsg.origAddress.addrValue,
            mGgiGenMsg.destAddress.addrValue,
            mGgiGenMsg.genDataLen[0],
            mGgiGenMsg.interfaceId,
            mGgiGenMsg.languageId,
            res);



      T(gTrace, printf("%s: %s\n%s: Sms:%s\n", 
               gProcessName, lLogText, gProcessName, mGgiGenMsg.genData););
      gLog.GenerateLog(OBD_ALTMGR10, lLogText);
      return true;
   }
   else
   {
      lDbErr = mObdDbManager.InsertAlertMsgToGgiFrmtr(mGgiGenMsg, mGgiDbName);
      if(DB_NO_ERR != lDbErr)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "CID:%d Evt:%d OA:%s DA:%s SDLen:%d InfcId:%d LangId:%d Send to GGI failed [DB]\n",
               mGgiGenMsg.recordId,
               mGgiGenMsg.eventNum,
               mGgiGenMsg.origAddress.addrValue,
               mGgiGenMsg.destAddress.addrValue,
               mGgiGenMsg.genDataLen[0],
               mGgiGenMsg.interfaceId,
               mGgiGenMsg.languageId);

         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_ALTMGR09, lLogText);
         return false;
      }
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CID:%d Evt:%d OA:%s DA:%s  SDLen:%d InfcId:%d LangId:%d  Sent to GGI [DB]\n",
            mGgiGenMsg.recordId,
            mGgiGenMsg.eventNum,
            mGgiGenMsg.origAddress.addrValue,
            mGgiGenMsg.destAddress.addrValue,
            mGgiGenMsg.genDataLen[0],
            mGgiGenMsg.interfaceId,
            mGgiGenMsg.languageId
            );

      T(gTrace, printf("%s: %s\n%s: Sms:%s\n", 
               gProcessName, lLogText, gProcessName, mGgiGenMsg.genData););
      gLog.GenerateLog(OBD_ALTMGR10, lLogText);
      return true;

   }

}

//-------------------------------------------------------------
// NAME        : ProcessRequest
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::ProcessRequest()
{
   TEXT        lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   memset(&mGgiGenMsg, '\0', sizeof(mGgiGenMsg));
   memset(&mObdSmsAlertInfo, '\0', sizeof(mObdSmsAlertInfo));
   memset(&mObdClientAlertInfo, '\0', sizeof(mObdClientAlertInfo));

   if(false == this->GetClientDet())
   {
      GenerateEvr(CAS_IVR_OBD_FAILURE); 
      return false;
   }

   switch(mAlertMsg.noti_type)
   {
      case OBD_ALERT_NONE:
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Dropping Alert Msg, Alert Mode:NONE\n");
            TERR(gTrace,printf("%s: %s", gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALTMGR11, lLogText);
            GenerateEvr(CAS_IVR_OBD_FAILURE);
         }
         break;
      case OBD_ALERT_SMS:
         {
            if(false == this->GetSmsAlertDet())
            {
               GenerateEvr(CAS_IVR_OBD_FAILURE);
               return false;
            }

            if(false == PopulateGgiMsg())
            {
               GenerateEvr(CAS_IVR_OBD_FAILURE);
               return false;
            }

            mGgiGenMsg.interfaceId = GGI_INTERFACE_SMS; 

            if(false == SendSms())
            {
               GenerateEvr(CAS_IVR_OBD_FAILURE);
               return false;
            }
            GenerateEvr(CAS_IVR_OBD_SUBMITTED);
         }
         break;
      case OBD_ALERT_MAIL:
         {
            //Do Nothing
         }
         break;
      case OBD_ALERT_IVR:
         {
            //IVR
         }
         break;
      default:
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Discarding Alert Msg, Alert Mode: UNKNOWN\n");
            TERR(gTrace,printf("%s:%s",  gProcessName, lLogText););
            gLog.GenerateLog(OBD_ALTMGR11, lLogText);
            GenerateEvr(CAS_IVR_OBD_FAILURE);
         }
         break;
   }

   return true;
}

//-------------------------------------------------------------
// NAME        : FormatSms
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : void
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::FormatSms()
{
   int      TemplateLen     = strlen(mObdSmsAlertInfo.smsMsg);
   int      lLoopCount1     = 0;
   int      lLoopCount2     = 0;
   int      lLoopCount3     = 0;
   int      lParamLen       = 0;
   int      lParamVal       = 0;

   UINT8    *GgiMsgPtr      = mGgiGenMsg.genData;
   TEXT     *TemplateMsgPtr = mObdSmsAlertInfo.smsMsg;
   TEXT     lTemp[1]        = "";
   TEXT     lLogText[MAX_SMS_MSG_LEN] = "";

   for (lLoopCount1 = 0; lLoopCount1 <= TemplateLen; lLoopCount1++)
   {
      if(*TemplateMsgPtr == '_' && *(TemplateMsgPtr+1) == '_' && *(TemplateMsgPtr +2 ) == '$' 
            && *(TemplateMsgPtr+4) == '_' && *(TemplateMsgPtr+5) == '_')
      {
         lTemp[0]    = *(TemplateMsgPtr + 3);
         lParamVal   = atoi(lTemp);

         if(!(9 < lParamVal  || 1 > lParamVal )) 
         {
            lParamLen = strlen(mAlertMsg.param[lParamVal - 1]);

            for(lLoopCount2 = 0; lLoopCount2 < lParamLen; lLoopCount2++)
            {
               if ('\0' != mAlertMsg.param[lParamVal - 1][lLoopCount2])
               {
                  *GgiMsgPtr = (UINT8) mAlertMsg.param[lParamVal - 1][lLoopCount2];
                  *GgiMsgPtr++;
               }
            }

            for (lLoopCount3 = 0; lLoopCount3 < 6 ; lLoopCount3++)
            {
               *TemplateMsgPtr++;
            }

         }
         lParamVal = 0;
         lTemp[0]='\0';
      
      }
      else
      {
         *GgiMsgPtr = (UINT8)*TemplateMsgPtr;
         GgiMsgPtr++;
         TemplateMsgPtr++;
      }

   }
   GgiMsgPtr++;
   *GgiMsgPtr = '\0';
   mGgiGenMsg.genDataLen[0] = strlen((const char*)mGgiGenMsg.genData); 

   snprintf(lLogText, MAX_SMS_MSG_LEN, "Formatted Alert Msg:%s", mGgiGenMsg.genData); 
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_ALTMGR08, lLogText);

   return true;
}


//-------------------------------------------------------------
// METHOD      : GenerateEvri
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdAlertMsgHdlr::GenerateEvr(EnumIvrCause Cause)
{
   IvrEvrMsg   lIvrEvrMsg;
   struct tm   *lGenTime;
   timeval     tmval;

   memset(&lIvrEvrMsg, '\0', sizeof(IvrEvrMsg));

   gettimeofday(&tmval, NULL);
   lGenTime = localtime(&(tmval.tv_sec));

   cout<<" ========================================================================= "<<endl;
   cout<<" mGgiGenMsg.genData "<<mGgiGenMsg.genData<<endl;
   cout<<" lIvrEvrMsg.content "<<lIvrEvrMsg.content<<endl;
   cout<<" ========================================================================= "<<endl;

   lIvrEvrMsg.reqMode         = GUI;
   lIvrEvrMsg.evrEvent        = EVT_IVR_OBD_ALERT;
   lIvrEvrMsg.evrCause        = Cause;
   lIvrEvrMsg.evrReason       = RSN_OBD_ALT_SMS;
   lIvrEvrMsg.genTime         = mktime(lGenTime);
   lIvrEvrMsg.refId           = mAlertMsg.clientId;

   strcpy(lIvrEvrMsg.cldNum   , mObdClientAlertInfo.alertNum);
   strcpy(lIvrEvrMsg.clgNum   , mObdSmsAlertInfo.origAddr);
   strncpy(lIvrEvrMsg.content , (const char*) mGgiGenMsg.genData, MAX_CONTENT_LEN);

   lIvrEvrMsg.content[MAX_CONTENT_LEN + 1] = '\0';

   if( false == mIvrEvrApi.GenerateEvr(lIvrEvrMsg))
      return false;

   return true;
}






