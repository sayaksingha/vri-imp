static const char *id = "@(#) $Id: ObdConfigApi.cc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $";
//----------------------------------------------------------------------
// NAME : ObdConfigApi.cc
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION:
//              This libreary used for reading all configurations.
// message.

// Originated: Roopa A M                         Date: 24-APR-2013
//----------------------------------------------------------------------
#include "ObdConfigApi.h"

//----------------------------------------------------------------------
// METHOD      : GetVersion
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None 
//----------------------------------------------------------------------
const char* ObdConfigApi::GetVersion()
{
   return id;
}

//----------------------------------------------------------------------
// METHOD      : ObdConfigApi
// DESCRIPTION : Constructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdConfigApi::ObdConfigApi ()
{
   mConfigType = CONFIG_ALL;
}

//----------------------------------------------------------------------
// METHOD      : ~ObdConfigApi
// DESCRIPTION : Destructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdConfigApi::~ObdConfigApi ()
{
}

//----------------------------------------------------------------------
// METHOD NAME : Init
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::Init (UINT32 cfgType)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   mConfigType = cfgType;
   mIsObdEnabled = false;
   ObdDbManager  lDbObj;

   T(gTrace, printf("%s: ConfigAPI Init invoked\n", gProcessName);); 
   if(false == this->ReadConfig ())
      return false;

   if(DB_NO_ERR != lDbObj.Init(mDbClient))  // 1 - MySql DB Client , 0 - Oracle DB Client
   {
      sprintf(lLogText, "DataBase Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return this->Init(lDbObj, cfgType);
   /*if(false == this->ReadConfigFromDb (lDbObj))
   {
      return false;
   }
   return true;
   */
}


//----------------------------------------------------------------------
// METHOD NAME : Init
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::Init (ObdDbManager & dbObj, UINT32 cfgType)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   mConfigType = cfgType;
   mIsObdEnabled = false;

   if(false == this->ReadConfig ())
      return false;

   if(DB_NO_ERR != dbObj.Init(mDbClient))  // 1 - MySql DB Client , 0 - Oracle DB Client
   {
      sprintf(lLogText, "DataBase Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == this->ReadConfigFromDb (dbObj))
      return false;

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReadConfig
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::ReadConfig(BOOLEAN initial)
{
   CfgRead lCfgRead (gProcessName);
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (lCfgRead.CfgInit (OBD_KERNEL_CFG) != true)
   {
      TERR (gTrace, printf ("%s: Could not open file %s\n",
               gProcessName, OBD_KERNEL_CFG););
      gLog.GenerateLog (GSYS09, OBD_KERNEL_CFG);
      return false;
   }

#if 1
   if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_DB_CLIENT", mDbClient,
            0, 10))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "OBD_DB_CLIENT", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_DB_CLIENT = %d\n",
               gProcessName, mDbClient););
   }
#endif

   /*if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_OVER_LOAD_RESERVED_CHANNEL_POOL", mOverloadReservedChannelPool,
            0, 1))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "OBD_OVER_LOAD_RESERVED_CHANNEL_POOL", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_OVER_LOAD_RESERVED_CHANNEL_POOL = %d\n",
               gProcessName, mOverloadReservedChannelPool););
   }

   if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_CHANNEL_RESET_INTERVAL", mChannelRefereshInterval,
            0, 1))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "OBD_CHANNEL_RESET_INTERVAL", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_CHANNEL_RESET_INTERVAL = %d\n",
               gProcessName, mChannelRefereshInterval););
   }*/

   if (CFG_OK != lCfgRead.GetConfigStr ("OBD_COUNTRY_CODE",
            mCountryCode,
            OBD_MIN_COUNTRY_CODE_LEN,
            OBD_MAX_COUNTRY_CODE_LEN))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s from file %s\n",
            "OBD_COUNTRY_CODE", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_COUNTRY_CODE = %s\n",
               gProcessName, mCountryCode););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("OBD_HOME_TIME_ZONE", mHomeTz, 0, 1440))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s from file %s\n",
            "OBD_HOME_TIME_ZONE", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_HOME_TIME_ZONE = %d\n",
               gProcessName, mHomeTz););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("OBD_CAMP_DB_SLEEP", mCampDbSleep, 0, 100))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s from file %s\n",
            "OBD_CAMP_DB_SLEEP", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_CAMP_DB_SLEEP = %d\n",
               gProcessName, mCampDbSleep););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("OBD_CLIENT_DB_SLEEP", mClientDbSleep, 0, 100))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s from file %s\n",
            "OBD_CLIENT_DB_SLEEP", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_CLIENT_DB_SLEEP = %d\n",
               gProcessName, mClientDbSleep););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("OBD_ALERT_NOTI_GGI_INTERFACE", mAlertNotiGgiInterface, 0, 1))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s from file %s\n",
            "OBD_ALERT_NOTI_GGI_INTERFACE", OBD_KERNEL_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_ALERT_NOTI_GGI_INTERFACE = %d\n",
               gProcessName, mAlertNotiGgiInterface););
   }

   if( CONFIG_OBD_APPL & mConfigType)
   {
      if (CFG_OK != lCfgRead.GetConfigStr ("TYPE_1_APP_PREFIX",
               mQLType1AppPrefix,
               IVR_MIN_APP_NAME_LEN,
               IVR_MAX_APP_NAME_LEN))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s from file %s\n",
               "TYPE_1_APP_PREFIX", OBD_KERNEL_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: TYPE_1_APP_PREFIX = %s\n",
                  gProcessName, mQLType1AppPrefix););
      }

      if (CFG_OK != lCfgRead.GetConfigStr ("TYPE_TTS_APP_PREFIX",
               mTTSTypeAppPrefix,
               IVR_MIN_APP_NAME_LEN,
               IVR_MAX_APP_NAME_LEN))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s from file %s\n",
               "TYPE_TTS_APP_PREFIX", OBD_KERNEL_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: TYPE_TTS_APP_PREFIX = %s\n",
                  gProcessName, mNTTSTypeAppPrefix););
      }

      if (CFG_OK != lCfgRead.GetConfigStr ("TYPE_NTTS_APP_PREFIX",
               mNTTSTypeAppPrefix,
               IVR_MIN_APP_NAME_LEN,
               IVR_MAX_APP_NAME_LEN))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s from file %s\n",
               "TYPE_NTTS_APP_PREFIX", OBD_KERNEL_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: TYPE_NTTS_APP_PREFIX = %s\n",
                  gProcessName, mNTTSTypeAppPrefix););
      }


      if (CFG_OK != lCfgRead.GetConfigStr ("TYPE_2_APP_PREFIX",
               mQLType2AppPrefix,
               IVR_MIN_APP_NAME_LEN,
               IVR_MAX_APP_NAME_LEN))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s from file %s\n",
               "TYPE_2_APP_PREFIX", OBD_KERNEL_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: TYPE_2_APP_PREFIX = %s\n",
                  gProcessName, mQLType2AppPrefix););
      }

      if (CFG_OK != lCfgRead.GetConfigStr ("TYPE_3_APP_PREFIX",
               mQLType3AppPrefix,
               IVR_MIN_APP_NAME_LEN,
               IVR_MAX_APP_NAME_LEN))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s from file %s\n",
               "TYPE_3_APP_PREFIX", OBD_KERNEL_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: TYPE_3_APP_PREFIX = %s\n",
                  gProcessName, mQLType3AppPrefix););
      }
   }
   lCfgRead.CfgDeInit ();
   


   if( CONFIG_OBD_IPC & mConfigType)
   {
      if (lCfgRead.CfgInit (OBD_IPC_CFG) != true)
      {
         TERR (gTrace, printf ("%s: Could not open file %s\n",
                  gProcessName, OBD_IPC_CFG););
         gLog.GenerateLog (GSYS09, OBD_IPC_CFG);
         return false;
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SHM_CLIENT_TPT_INFO_KEY", mClientThrottleShmKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SHM_CLIENT_TPT_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SHM_CLIENT_TPT_INFO_KEY = %d\n",
                  gProcessName, mClientThrottleShmKey););
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SEM_CLIENT_TPT_HT_INFO_KEY", mClientThrottleHTSemKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SEM_CLIENT_TPT_HT_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SEM_CLIENT_TPT_HT_INFO_KEY = %d\n",
                  gProcessName, mClientThrottleHTSemKey););
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SHM_SYSTEM_TPT_INFO_KEY", mSystemThrottleShmKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SHM_SYSTEM_TPT_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SHM_SYSTEM_TPT_INFO_KEY = %d\n",
                  gProcessName, mSystemThrottleShmKey););
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SHM_CLIENT_CHANNEL_INFO_KEY", mChannelInfoShmKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SHM_CLIENT_CHANNEL_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SHM_CLIENT_CHANNEL_INFO_KEY = %d\n",
                  gProcessName, mChannelInfoShmKey););
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SHM_OBD_CLIENT_ALRT_DET_INFO_KEY", mClientAlertDetInfoKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SHM_OBD_CLIENT_ALRT_DET_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SHM_OBD_CLIENT_ALRT_DET_INFO_KEY = %d\n",
                  gProcessName, mClientAlertDetInfoKey););
      }

      if (CFG_OK !=
            lCfgRead.GetConfigNum ("SHM_OBD_SMS_ALRT_DET_INFO_KEY", mSmsAlertDetInfoKey,
               MIN_SHM_KEY, MAX_SHM_KEY))
      {
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Config read failed for %s. File:%s.",
               "SHM_OBD_SMS_ALRT_DET_INFO_KEY", OBD_IPC_CFG);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         lCfgRead.CfgDeInit ();
         return false;
      }
      else
      {
         T (gTrace, printf ("%s: SHM_OBD_SMS_ALRT_DET_INFO_KEY = %d\n",
                  gProcessName, mSmsAlertDetInfoKey););
      }

      lCfgRead.CfgDeInit ();
   }

   return true;
}

////////////////////////////////////////////////////////////////////////
//---------------------- Read Config From Database -------------------//
////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------
// METHOD NAME : ReadConfigFromDb
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::ReadConfigFromDb (ObdDbManager & dbObj, BOOLEAN initial)
{
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT            lKey[50] = "";
   DbErrorCodes    lDbErr;

   INT32 lKeyVal=0;

#if 0
   // Commom supporting configuration items for all modules

   // 1. All Logs Required
   strcpy(lKey, "SYS_ALL_LOGS_REQUIRED");
   lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal, 0, 1);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Db Error in reading configuration SYS_ALL_LOGS_REQUIRED Err:%d",
            lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS11, lLogText);
      return false;
   }
   if(lKeyVal)
      mAllLogsRequired = true;

   T(gTrace, printf("%s: SYS_ALL_LOGS_REQUIRED = %d\n",gProcessName, mAllLogsRequired););

   // 2. OBD License enabled or not
   strcpy(lKey, "KER_OBD_LICENSE");
   lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal, 0, 1);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Db Error in reading configuration KER_OBD_LICENSE Err:%d",
            lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS11, lLogText);
      return false;
   }
   if(lKeyVal)
      mIsObdEnabled = true;

   T(gTrace, printf("%s: KER_OBD_LICENSE = %d\n",
            gProcessName, mIsObdEnabled););

   // OBD Kernel Configuration parameters
   if(mConfigType & CONFIG_OBD_KERNEL)
   {
   }
#endif

   if(mConfigType & CONFIG_OBD_SYSTEM)
   {
      strcpy(lKey, "SYS_OBD_AGE_FACTOR");
      TEXT   lBuffer[10] = "";

      lDbErr = dbObj.ReadCfgStr(lKey, lBuffer, 1, 5);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration SYS_OBD_AGE_FACTOR:%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      mAgeFactor = atof(lBuffer);
      T(gTrace, printf("%s: SYS_OBD_AGE_FACTOR = %f\n",
               gProcessName, mAgeFactor););

      strcpy(lKey, "SYS_OBD_AVG_CALL_DUR");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdAvgCallDur, 1, 1000);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration SYS_OBD_AVG_CALL_DUR :%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: SYS_OBD_AVG_CALL_DUR = %d\n",
               gProcessName, mObdAvgCallDur););

      //SYS_OBD_PULSE_CFG_FACTOR
      strcpy(lKey, "SYS_OBD_PULSE_CFG_FACTOR");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdQuotaFactor, 1,2);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration SYS_OBD_PULSE_CFG_FACTOR:%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: SYS_OBD_PULSE_CFG_FACTOR = %d\n",
               gProcessName, mObdQuotaFactor););
      //SYS_OBD_PULSE_CFG_FACTOR

      //SYS_OBD_CALL_DUR_CONSIDERATION
      strcpy(lKey, "SYS_OBD_CALL_DUR_CONSIDERATION");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdCalDurConsd, 1,2);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration SYS_OBD_CALL_DUR_CONSIDERATION:%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: SYS_OBD_CALL_DUR_CONSIDERATION = %d\n",
               gProcessName, mObdCalDurConsd););
      //SYS_OBD_CALL_DUR_CONSIDERATION

      strcpy(lKey, "SYS_OBD_NUM_OF_CHANNELS");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdNumOfChannels, 1, 1000);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mObdNumOfChannels););

      strcpy(lKey, "SYS_OBD_PERCENTAGE_OF_RESERVED_CHANNELS");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdReservedPoolPercentage, OBD_MIN_RESERVE_POOL_PERCENT,OBD_MAX_RESERVE_POOL_PERCENT);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mObdReservedPoolPercentage););

      strcpy(lKey, "SYS_OBD_SHARED_POOL_OVERLOAD_FACTOR");
      lDbErr = dbObj.ReadCfgNum(lKey, mObdSharedPoolOverloadFactor, OBD_MIN_SHARED_POOL_OVERLOAD,OBD_MAX_SHARED_POOL_OVERLOAD);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mObdSharedPoolOverloadFactor););

      strcpy(lKey, "SYS_OBD_CHANNEL_RESET_INTERVAL");
      lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal , OBD_MIN_CHANNEL_RESET_INTERVAL,
            OBD_MAX_CHANNEL_RESET_INTERVAL);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      mChannelRefereshInterval = lKeyVal;
      T(gTrace, printf("%s: %s = %ld\n",
               gProcessName, lKey, mChannelRefereshInterval););

      strcpy(lKey, "SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL");
      lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal , 0,1);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      mOverloadReservedChannelPool = lKeyVal;
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mOverloadReservedChannelPool););
      
      strcpy(lKey, "SYS_OBD_NA_INPRG_POLL_INTERVAL");
      lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal , 0,3600);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      mDispNAInprgSleepInterval = lKeyVal;
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mDispNAInprgSleepInterval););

      strcpy(lKey, "SYS_OBD_MIN_RECORDS_FOR_PERCENTAGE_ALERT");
      lDbErr = dbObj.ReadCfgNum(lKey, lKeyVal , 1,10000);

      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Db Error in reading configuration %s:%d",lKey, lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS11, lLogText);
         return false;
      }
      mMinPercentAlertRecords = lKeyVal;
      T(gTrace, printf("%s: %s = %d\n",
               gProcessName, lKey, mMinPercentAlertRecords););


   }  

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReloadConfig
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::ReloadConfig()
{
   return this->ReadConfig(false);
}

//----------------------------------------------------------------------
// METHOD NAME : ReloadConfig
// DESCRIPTION :
// PARAMETERS  :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdConfigApi::ReloadConfig(ObdDbManager &dbObj)
{
   return this->ReadConfigFromDb(dbObj, false);
}

