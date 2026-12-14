static const char *id = "@ (#) $Id: ObdScheduler.cc,v 1.1.4.3.2.1 2016/05/12 01:03:48 mram Exp $";
//----------------------------------------------------------------------
// NAME
// ObdScheduler.cc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright (C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : Roopa A M                                    23-APR-2013
//----------------------------------------------------------------------
#include "ObdScheduler.h"
#include <mutex>
std::mutex gDbMutexLock;
extern TEXT           *gBaseName;
extern TEXT           *gTTSBaseName;
TEXT                   gTTSApiKey[OBD_MAX_PATH_LEN];
TEXT                   gTTSApiUrl[OBD_MAX_PATH_LEN];
TEXT                   gTTSApiType[OBD_MAX_PATH_LEN];
TEXT                   gTTSDir[OBD_MAX_PATH_LEN];
TEXT                   gTTSCampDir[OBD_MAX_PATH_LEN];
INT16                  gMaxThread;
INT16                  gDbClient;
TEXT                   gTTSAudioFormat[OBD_MAX_PATH_LEN];
INT16                  gTTSConvModelID;

ObdConfigApi gObdCfgApi;
//----------------------------------------------------------------------
// METHOD      : ObdScheduler
// DESCRIPTION : Constructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdScheduler::ObdScheduler ()
{
   memset (mProductHomePath, '\0', sizeof (mProductHomePath));
}
//----------------------------------------------------------------------
// METHOD      : ~ObdScheduler
// DESCRIPTION : Destructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdScheduler::~ObdScheduler ()
{
}

//----------------------------------------------------------------------
// METHOD      : Init
// DESCRIPTION : Initializes all the private variables and
//               objects used by the MapMsgHandler process
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdScheduler::Init (TEXT * pInstance)
{
   this->SetFilePaths ();
   TEXT    lLogText[MAX_LOG_TEXT_LEN + 1]= "";

   if (true != mObdCfgApi.Init ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN, "ObdCfgApi Init failed. Exiting...");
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

   if (false == ReadConfigData())
   {
      return false;
   }

   if(false == mIvrEvrApi.Init())
   {
      sprintf(lLogText, "EvrApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : TtsWorker
// DESCRIPTION : Thread function to process TTS audio generation
// PARAMETER   : void* arg
// RETURN      : void*
//----------------------------------------------------------------------

void ObdScheduler::TtsWorker(void* arg)
{
   // Create a database manager object to fetch and update TTS records
   ObdDbManager lObdDbMgr;

   ObdTTSText lObdTTSText = *(ObdTTSText*)arg;

   delete (ObdTTSText*)arg;

   ObdCampaign lCampaign;


   // File pointer for reading the generated audio file
   FILE*          lAudiofilePtr = NULL;
   TEXT           ffmpegCmd[OBD_MAX_TTS_LEN];
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1]= "";
   TEXT           lProcessName[OBD_MAX_PROCESS_NAME + 1] = "";

   // Status flag for TTS
   INT16          ttsStatus = -1;
   TEXT           outputPath[OBD_MAX_PATH_LEN];
   TEXT           lUpdateDir[OBD_MAX_PATH_LEN];
   TEXT           curlAPICmd[OBD_MAX_TTS_LEN];
   TEXT           dirCmd[OBD_MAX_PATH_LEN];
   TEXT           tempPath[OBD_MAX_PATH_LEN];
   TEXT           soxCmd[OBD_MAX_TTS_LEN];
   FILE*          lAudioTmpPtr = NULL;

   INT16          myDbClient = lObdTTSText.dbClient;
   TEXT           threadLogName[OBD_MAX_PATH_LEN];

   // Retrieve the current thread ID. This will be used for 
   // logging to identify which thread is processing which record.
   pthread_t tid = pthread_self(); 

   tid = pthread_self();

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "THRD [%lu]: TTS conversion started", (unsigned long)tid);
   gLog.GenerateLog(OBD_SCH05, lLogText);


   DbErrorCodes lDbErr = lObdDbMgr.Init(myDbClient);

   if (lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "THRD [%lu]: DB Initialization failed.");
      gLog.GenerateLog(OBD_SCH05, lLogText);
      return;
   }

   while (true)
   {

      tid = pthread_self();
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "THRD [%lu]: TTS campaign conversion started | ScheduleId:%d | CampId:%d | ClientId:%d",
            (unsigned long)tid,
            lObdTTSText.scheduleId,
            lObdTTSText.campId,
            lObdTTSText.clientId);
      gLog.GenerateLog(OBD_SCH05, lLogText);

      // Lock the global DB mutex before fetching records.
      // This prevents multiple threads from fetching or updating the same record simultaneously.
      pthread_mutex_lock(&gDbMutex);

      // Fetch the next available TTS record for this thread from the database.
      DbErrorCodes lDbError = lObdDbMgr.ObdShdTTSParamFetch(lCampaign, lObdTTSText);

      // Unlock the DB mutex so that other threads can access the database.
      pthread_mutex_unlock(&gDbMutex);

      // Check for no more records
      // if no records then exit from thread
      if (lDbError == DB_NO_RECORD_FOUND_ERR)
      {
         tid = pthread_self();
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "THRD [%lu]: No more TTS records to process for the TTS campaign. Exiting thread. | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d",
               (unsigned long)tid,
               lObdTTSText.scheduleId,
               lObdTTSText.campId,
               lObdTTSText.clientId);
         gLog.GenerateLog(OBD_SCH05, lLogText);
         break;
      }
      // If a database error occurred, log the error and exit.
      else if (lDbError != DB_NO_ERR)
      {
         tid = pthread_self();
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "THRD [%lu]: DB fetch failed for TTS campaign | ErrorCode:%d | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d",
               (unsigned long)tid,
               lDbError,
               lObdTTSText.scheduleId,
               lObdTTSText.campId,
               lObdTTSText.clientId);
         gLog.GenerateLog(OBD_SCH05, lLogText);
         break;
      }
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "THRD [%lu]: Fetched TTS campaign number | SCHEDULE_ID:%d | CAMPID:%d | PARAM:%s | DIALNUMBER:%s | DL_ID:%d | DL_TYPE:%d | CLIENTID:%d",
            (unsigned long)tid,
            lObdTTSText.scheduleId,
            lObdTTSText.campId,
            lObdTTSText.param,
            lObdTTSText.dialNumber,
            lObdTTSText.dlId,
            lObdTTSText.dlType,
            lObdTTSText.clientId); 
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_SCH05, lLogText);


      // Prepare temporary and output paths for TTS audio files.
      //     snprintf(tempPath, sizeof(tempPath), "%s/temp/%s.mp3",
      //         lObdTTSText.ttsCampDir, lObdTTSText.dialNumber);

      snprintf(tempPath, sizeof(tempPath), "%s/temp/%s.%s",
            lObdTTSText.ttsCampDir,
            lObdTTSText.dialNumber,
            lObdTTSText.audioType);   

      snprintf(outputPath, sizeof(outputPath), "%s/audio/%s.wav",
            lObdTTSText.ttsCampDir, lObdTTSText.dialNumber);

      tid = pthread_self();

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "THRD [%lu]: Fetched records | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d | tempPath:%s | outputPath:%s",
            (unsigned long)tid,
            lObdTTSText.scheduleId,
            lObdTTSText.campId,
            lObdTTSText.clientId,
            tempPath,
            outputPath);
      gLog.GenerateLog(OBD_SCH05, lLogText);

      if(gTTSConvModelID==2){

         snprintf(curlAPICmd, sizeof(curlAPICmd),
               "echo \"%s\" | /usr/local/bin/piper -m $PIPER_VOICE_DIR/%s-%s/%s-%s.onnx -f %s",
               lObdTTSText.param,       // The text to convert to speech
               lObdTTSText.modelId,
               lObdTTSText.voiceId,
               lObdTTSText.modelId,
               lObdTTSText.voiceId,
               tempPath                 // Output wav file
               );

      }
      else{
         snprintf(curlAPICmd, sizeof(curlAPICmd),
               "curl -s -S -X POST \"%s://%s/%s\" "
               "-H \"xi-api-key: %s\" "
               "-H \"Content-Type: application/json\" "
               "-d '{\"text\": \"%s\",\"model_id\": \"%s\",\"output_format\": \"alaw_8000\"}' "
               "--output %s --max-time 10  --connect-timeout 5",
               gTTSApiType, gTTSApiUrl, lObdTTSText.voiceId,
               gTTSApiKey,
               lObdTTSText.param,
               lObdTTSText.modelId,
               tempPath);
      }


      // Execute the curl command to generate the MP3 file.
      tid = pthread_self();

      TEXT* ttsEngine = (gTTSConvModelID == 2) ? (TEXT*)"Piper" : (TEXT*)"ElevenLabs";

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "THRD [%lu]: Calling %s TTS conversion | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d | voiceId:%s | modelId:%s | tempPath:%s",
            (unsigned long)tid,
            ttsEngine,
            lObdTTSText.scheduleId,
            lObdTTSText.campId,
            lObdTTSText.clientId,
            lObdTTSText.voiceId,
            lObdTTSText.modelId,
            tempPath);
      gLog.GenerateLog(OBD_SCH05, lLogText);

      int ret =  system(curlAPICmd);

      tid = pthread_self();

      lAudioTmpPtr = fopen(tempPath, "rb");
      tid = pthread_self();

      if (lAudioTmpPtr == NULL)
      {

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "THRD [%lu]: TTS API Call failed | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d | DialNum:%s | ExpectedFile Not found :%s | ",
               (unsigned long)tid,
               lObdTTSText.scheduleId,
               lObdTTSText.campId,
               lObdTTSText.clientId,
               lObdTTSText.dialNumber,
               outputPath);
         gLog.GenerateLog(OBD_SCH05, lLogText);
         lObdTTSText.ttsRetryAttempt += 1;
         // Update DB for file not found
         lObdTTSText.ttsEnabled = 0;
         DbErrorCodes upd = lObdDbMgr.ObdUpdateTTSStatus(lObdTTSText);

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "THRD [%lu]: Success DB Update  FAILURE | CAMPID:%d | DIALNUM:%s | SCHEDULE_ID:%d",
               (unsigned long)tid,
               lObdTTSText.campId,
               lObdTTSText.dialNumber,
               lObdTTSText.scheduleId);
         gLog.GenerateLog(OBD_SCH05, lLogText);

      }
      else{
         // Construct the sox command to convert MP3 to WAV format suitable for playback.
         // Build sox command: convert MP3 → WAV (8kHz, mono, a-law)
         snprintf(soxCmd, sizeof(soxCmd),
               "sox %s -r 8000 -c 1 -e a-law %s",
               tempPath, outputPath);

         tid = pthread_self();

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "THRD[%lu]: Converting MP3 to WAV | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d | DialNum:%s | tempPath:%s | outputPath:%s",
               (unsigned long)tid,
               lObdTTSText.scheduleId,
               lObdTTSText.campId,
               lObdTTSText.clientId,
               lObdTTSText.dialNumber,
               tempPath,
               outputPath);
         gLog.GenerateLog(OBD_SCH05, lLogText);

         // Execute sox command
         INT16 convRet = system(soxCmd);

         // Open the WAV file to verify if it was successfully created.
         lAudiofilePtr = fopen(outputPath, "rb");
         tid = pthread_self();


         if (lAudiofilePtr != NULL)
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "THRD [%lu]: WAV file generated successfully | SCHEDULE_ID:%d | CAMPID:%d | CLIENTID:%d | DialNum:%s | File:%s",
                  (unsigned long)tid,
                  lObdTTSText.scheduleId,
                  lObdTTSText.campId,
                  lObdTTSText.clientId,
                  lObdTTSText.dialNumber,
                  outputPath);

            gLog.GenerateLog(OBD_SCH05, lLogText);
            // Mark TTS as successful (ready to play)
            lObdTTSText.ttsEnabled = 2;
            DbErrorCodes upd = lObdDbMgr.ObdUpdateTTSStatus(lObdTTSText);

            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "THRD [%lu]: DB status updated  WAV success | CAMPID:%d | DialNum:%s |SCHEDULE_ID:%d",
                  (unsigned long)tid,
                  lObdTTSText.campId,
                  lObdTTSText.dialNumber,
                  lObdTTSText.scheduleId);

            gLog.GenerateLog(OBD_SCH05, lLogText);
            gLog.GenerateLog(OBD_SCH05, lLogText);
         }
         else
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "THRD [%lu]: WAV file Conversion failed |SCHEDULE_ID:%d CAMPID:%d CLIENTID:%d | DialNum:%s | File:%s",
                  (unsigned long)tid,
                  lObdTTSText.scheduleId,
                  lObdTTSText.campId,
                  lObdTTSText.clientId,
                  lObdTTSText.dialNumber,
                  outputPath);
            gLog.GenerateLog(OBD_SCH05, lLogText);
            lObdTTSText.ttsRetryAttempt += 1;
            // Update DB for file not found
            lObdTTSText.ttsEnabled = 0;
            DbErrorCodes upd = lObdDbMgr.ObdUpdateTTSStatus(lObdTTSText);

            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                 "THRD [%lu]: Conversion Failed Status DB Updated | CAMPID:%d DIALNUM:%s | SCHEDULE_ID:%d",
                  (unsigned long)tid,
                  lObdTTSText.campId,
                  lObdTTSText.dialNumber,
                  lObdTTSText.scheduleId);
            gLog.GenerateLog(OBD_SCH05, lLogText);


         }

      }
   }

   lObdDbMgr.Disconnect();
}
//----------------------------------------------------------------------
// METHOD      : SetFilePath
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdScheduler::SetFilePaths ()
{
   TEXT *lpEnv = NULL;

   if ( (lpEnv = getenv ("PRODUCT_HOME")) != NULL)
   {
      strcpy (mProductHomePath, lpEnv);
   }
   else
   {
      strcpy (mProductHomePath, OBD_HOME);
      TERR (gTrace, cout << gProcessName
            << ": Product path not set, Using default value:"
            << OBD_HOME << endl;);
   }

   return;
}

//-------------------------------------------------------------
// METHOD      : ReadKernelCfg()
// DESCRIPTION : Reads Config Data from system.cfg
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
// THROWS      : none
//--------------------------------------------------------------

BOOLEAN  ObdScheduler:: ReadKernelCfg()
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

   if (lCfgRead.GetConfigStr ("OBD_TTS_PATH", gTTSDir,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_PATH");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_PATH");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_PATH = %s\n",
            gProcessName, gTTSDir););

   if (lCfgRead.GetConfigStr ("OBD_TTS_API_URL", gTTSApiUrl,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_API_URL");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_API_URL = %s\n",
            gProcessName, gTTSApiUrl););


   if (lCfgRead.GetConfigStr ("OBD_TTS_API_URL_Type", gTTSApiType,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL_Type");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_API_URL_Type");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_API_URL_Type = %s\n",
            gProcessName, gTTSApiType););


   if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_TTS_CONV_MODEL_ID", gTTSConvModelID,
            0, 200))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s:",
            "OOBD_TTS_CONV_MODEL_ID");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_TTS_CONV_MODEL_ID = %d\n",
               gProcessName, gTTSConvModelID););
   }

   if (lCfgRead.GetConfigStr ("OBD_TTS_API_KEY", gTTSApiKey,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_API_KEY");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_API_KEY = %s\n",
            gProcessName, gTTSApiKey););
   if (lCfgRead.GetConfigStr ("OBD_TTS_CAMP_PATH", gTTSCampDir,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_CAMP_PATH");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_CAMP_PATH = %s\n",
            gProcessName, gTTSCampDir););


   if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_MAX_THREAD", gMaxThread,
            0, 200))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s:",
            "OOBD_MAX_THREAD");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_MAX_THREAD = %d\n",
               gProcessName, gMaxThread););
   }

   if (lCfgRead.GetConfigStr ("OBD_TTS_AUDIO_FORMAT", gTTSAudioFormat,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_TTS_AUDIO_FORMAT");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_TTS_AUDIO_FORMAT = %s\n",
            gProcessName, gTTSAudioFormat););

   if (CFG_OK !=
         lCfgRead.GetConfigNum ("OBD_DB_CLIENT", gDbClient,
            0, 10))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. ",
            "OBD_DB_CLIENT");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: OBD_DB_CLIENT = %d\n",
               gProcessName, gDbClient););
   }

   lCfgRead.CfgDeInit();

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadConfigData()
// DESCRIPTION : Reads Config Data
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
// THROWS      : none
//-------------------------------------------------------------
BOOLEAN  ObdScheduler:: ReadConfigData()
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


//-------------------------------------------------------------
// METHOD      : GenerateEvr
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdScheduler::GenerateEvr(ObdCampaign& lObdCampReq, 
      EnumIvrEvent Evt, EnumIvrCause Cause, EnumIvrReason Rsn)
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
   lIvrEvrMsg.refId           = lObdCampReq.campId;
   lIvrEvrMsg.genTime         = mktime(lGenTime);
   sprintf(lIvrEvrMsg.callRefNum, "%d-%d-%d", 
         lObdCampReq.clientId, lObdCampReq.campId, lObdCampReq.listId);
   lIvrEvrMsg.campId          = lObdCampReq.campId;

   if( false == mIvrEvrApi.GenerateEvr(lIvrEvrMsg))
      return false;

   return true;
}

//----------------------------------------------------------------------
// METHOD      : SendAlert
// DESCRIPTION :
// PARAMETER   :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdScheduler::SendAlert (ObdCampInfo & rCampInfo, ObdAlertMsg & rAlertMsg)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending Alert CLINTID:%d\n", rCampInfo.clientId);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_SCH09, lLogText);

   if (rCampInfo.alertMode & OBD_ALERT_SMS)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending SMS Alert CLINTID:%d Msisdn:%s",
            rCampInfo.clientId, rCampInfo.msisdn);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_SCH10, lLogText);
      //mObdQueApi.WriteToAlertQueue (rAlertMsg);
   }

   if (rCampInfo.alertMode & OBD_ALERT_MAIL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Sending E-Mail Alert CLINTID:%d Mail:%s",
            rCampInfo.clientId, rCampInfo.email);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_SCH11, lLogText);
      //mObdQueApi.WriteToAlertQueue (rAlertMsg);
   }
   if(false == mObdQueApi.WriteToAlertQueue (rAlertMsg))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d AEvt:%d AMode:%d failed to send ALERT",
            rCampInfo.campId, rCampInfo.clientId, rAlertMsg.alert_evt, rCampInfo.alertMode);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "CMPID:%d CID:%d AEvt:%d AMode:%d Sent ALERT",
         rCampInfo.campId, rCampInfo.clientId, rAlertMsg.alert_evt, rCampInfo.alertMode);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   //gLog.GenerateLog(, lLogText);


   //if (rCampInfo.alertMode & OBD_ALERT_IVR)

   return true;
}

//----------------------------------------------------------------------
// METHOD      : ProcessPushReqMsg
// DESCRIPTION :
// PARAMETER   :
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdScheduler::ScheduleCampaign (ObdCampaign & rCampaign)
{
   ObdDisp       lDispatcher;
   ObdAlertMsg   lAlertMsg;
   ObdCampInfo   lCampInfo;
   EnumIvrReason lScheduler = RSN_IVR_NONE;
   TEXT          lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   ObdTTSText lObdTTSText;
   memset(&lObdTTSText, 0, sizeof(lObdTTSText));

   TEXT    outputPath[OBD_MAX_PATH_LEN];
   TEXT    lUpdateDir[OBD_MAX_PATH_LEN];
   TEXT    dirCmd[OBD_MAX_PATH_LEN];
   TEXT    tempPath[OBD_MAX_PATH_LEN];

   memset(&lCampInfo, 0, sizeof(lCampInfo));
   memset(&lAlertMsg, 0, sizeof(lAlertMsg));


   DbErrorCodes lDbError = mObdDbMgr.ObdValSchCampaign (rCampaign, mObdCfgApi.mHomeTz, lScheduler, lObdTTSText);

   switch (lDbError)
   {
      case DB_NO_ERR:
         {
            pid_t lPid;

            if (lScheduler == RSN_OBD_SCHLD_SUCCESS || 
                  lScheduler == RSN_OBD_DSPTCH_SUCCESS ||
                  lScheduler == RSN_OBD_RETRY_RESCHLD_SUCCESS)
            {

               lPid = fork ();

               if(lPid > 0)
                  break;

               if (lPid == 0)
               {

                  // Dispatcher child forked. 
                  //  Check if the campaign is TTS-enabled (dlType 4 means TTS Campaign) 
                  //  If Campaign is TTS type create thread for text-to-speech
                  if (lObdTTSText.dlType == 4)
                  {


                     lObdTTSText.dbClient = gDbClient;
                     strncpy(lObdTTSText.audioType, gTTSAudioFormat, sizeof(lObdTTSText.audioType) - 1);
                     lObdTTSText.audioType[sizeof(lObdTTSText.audioType) - 1] = '\0';  // ensure null-termination

                     // Construct the campaign-specific directory path for storing TTS data.
                     // Created directory with postfix campid,
                     snprintf(lUpdateDir, sizeof(lUpdateDir), "%sTTS_%d",
                           gTTSCampDir, lObdTTSText.campId);

                     snprintf(dirCmd, sizeof(dirCmd), "test -d '%s'", lUpdateDir);

                     // Prepare a shell command that tests whether this directory already exists.
                     INT16 dirCheck = system(dirCmd);
                     if (dirCheck != 0)
                     {
                        // Create the campaign directory.
                        // To save audio and vxml for the campaign
                        snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s'", lUpdateDir);
                        system(dirCmd);
                        snprintf(lLogText, MAX_LOG_TEXT_LEN,
                              "THRD : TTS campaign directory created: %s", lUpdateDir);
                        gLog.GenerateLog(OBD_SCH05, lLogText);

                        // Copy TTS xml file from TTS direcoty
                        // into campaign directory
                        snprintf(dirCmd, sizeof(dirCmd), "cp -r '%s'/* '%s/'", gTTSDir, lUpdateDir);
                        system(dirCmd);

                        snprintf(lLogText, MAX_LOG_TEXT_LEN,
                              "THRD : Copied TTS files from %s to %s", gTTSDir, lUpdateDir);
                        gLog.GenerateLog(OBD_SCH05, lLogText);

                        // Create a "temp" subdirectory inside the campaign folder.
                        // This is used to store temporary mp3 files that 
                        // are generated by the TTS API before conversion.
                        snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s/temp'", lUpdateDir);
                        system(dirCmd);

                        // Create an "audio" subdirectory inside the campaign folder.
                        // This is used to store the final wav audio files that are ready for playback.
                        snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s/audio'", lUpdateDir);
                        system(dirCmd);

                     }

                     // Save the final campaign-specific TTS directory path into the TTS structure.
                     // This makes the path accessible later during processing.
                     snprintf(lObdTTSText.ttsCampDir,sizeof(lObdTTSText.ttsCampDir), "%s",lUpdateDir);

                     // Create a heap-allocated copy of the ObdTTSText.
                     // Using 'new' ensures the object persists across threads.
                     ObdTTSText* ttsTextPtr = new ObdTTSText(lObdTTSText); 


                     // gMaxThread Define  how many worker threads we want to use for TTS generation in the thread pool.
                     // Initialize the thread pool by attaching it to the current scheduler object (`this`)
                     // and creating  worker threads inside the pool.
                     mTTSpool.AddObject(this, gMaxThread);

                     snprintf(lLogText, MAX_LOG_TEXT_LEN, "TTS Thread pool created with %d threads", gMaxThread);
                     gLog.GenerateLog(OBD_SCH05, lLogText);

                     // Loop through each thread in the pool and dispatch a TTS job for it.
                     for (int i = 0; i < gMaxThread; i++)
                     {

                        // Create an independent copy of the TTS object for this worker thread.
                        // Each thread gets its own copy → avoids race conditions and shared-memory corruption.
                        ObdTTSText* ttsTextCopy = new ObdTTSText(lObdTTSText); 

                        // Dispatch this copy to the worker thread function (TtsWorker).
                        // Each dispatched job runs asynchronously inside the thread pool.
                        mTTSpool.dispatch(&ObdScheduler::TtsWorker, ttsTextCopy);

                        snprintf(lLogText, MAX_LOG_TEXT_LEN,
                              "THRD : Dispatched TTS worker thread #%d for CAMPID:%d CLIENTID:%d",
                              i + 1, ttsTextCopy->campId, ttsTextCopy->clientId);
                        gLog.GenerateLog(OBD_SCH05, lLogText);
                     }

                  }
                  // Thread code ends here 

                  snprintf(lLogText, MAX_LOG_TEXT_LEN, "Campaign Schedule Success (lScheduler:%d[%s])...", 
                        lScheduler, IvrUtil::ConvertEvrReasonToStr(lScheduler));
                  T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(OBD_SCH03, lLogText);

                  snprintf(lLogText, MAX_LOG_TEXT_LEN, "Starting Dispatcher[%lu] for Campaign:%d"
                        "Client:%d",syscall(224), rCampaign.campId, rCampaign.clientId);
                  T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(OBD_SCH04, lLogText);

                  memset(gBaseName, 0x00, strlen(gBaseName));
                  sprintf(gBaseName, "OBD_DISP_%d_%lu", rCampaign.campId, syscall(224));
                  strcpy(gProcessName, "");
                  sprintf(gProcessName , "OBD_DISP_%d_%lu", rCampaign.campId, syscall(224));
                  gLog.SetProcessName( gProcessName );

                  this->GenerateEvr(rCampaign, EVT_IVR_OBD_SCHEDULE, 
                        CAS_IVR_OBD_SUCCESS, (EnumIvrReason)lScheduler);

                  lAlertMsg.clientId = lCampInfo.clientId;
                  lAlertMsg.noti_type = lCampInfo.alertMode;

                  if (lScheduler == RSN_OBD_SCHLD_SUCCESS)
                  {
                     lAlertMsg.maxIndex = 5;
                     lAlertMsg.alert_evt = OBD_ALERT_CAMP_STARTED;
                     sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
                     sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);
                     strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.startTime);
                     strftime(lAlertMsg.param[3], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.endTime);
                     sprintf(lAlertMsg.param[4], "%d", lCampInfo.listRecCnt);

                     if(lCampInfo.alertEvt[OBD_ALERT_CAMP_STARTED - 1] == '1')
                        SendAlert (lCampInfo, lAlertMsg);
                  }

                  if (lScheduler == RSN_OBD_DSPTCH_SUCCESS)
                  {
                     lAlertMsg.maxIndex = 6;
                     sprintf(lAlertMsg.param[0], "%s", lCampInfo.clientName);
                     sprintf(lAlertMsg.param[1], "%s", lCampInfo.campName);
                     strftime(lAlertMsg.param[2], 25, "%d-%b-%y %H:%M:%S", &lCampInfo.startTime);
                     sprintf(lAlertMsg.param[3], "%d", lCampInfo.listRecCnt);
                     sprintf(lAlertMsg.param[4], "%d", lCampInfo.successCnt);
                     sprintf(lAlertMsg.param[5], "%d", lCampInfo.failureCnt);
                     lAlertMsg.alert_evt = OBD_ALERT_CAMP_RESTARTED;

                     lCampInfo.alertFlg[OBD_CAMP_FLG_PAUSED_FORCE] = 0;
                     DbErrorCodes lDbError = mObdDbMgr.ObdUpdateCampAlrtFlg (lCampInfo.clientId, lCampInfo.campId, lCampInfo.alertFlg);
                     if (DB_NO_ERR != lDbError)
                     {
                        snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d CLINTID:%d Camp AlertFlg Update Failed",
                              lCampInfo.campId, lCampInfo.clientId);
                        TERR (gTrace, printf("%s: \33[31m%s\33[0m\n", gProcessName, lLogText););
                        //gLog.GenerateLog(OBD_ALRT09, lLogText);
                        return false;
                     }

                     if(lCampInfo.alertEvt[OBD_ALERT_CAMP_RESTARTED - 1] == '1')
                     {
                        if (true != SendAlert (lCampInfo, lAlertMsg))
                        {
                           snprintf (lLogText, MAX_LOG_TEXT_LEN, "Failed to Send %s Alert CLINTID:%d",
                                 ObdUtil::ConvertAlertEvtToStr(lAlertMsg.alert_evt), lCampInfo.clientId);
                           TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                           gLog.GenerateLog(OBD_SCH06, lLogText);
                           return false;
                        }
                     }

                  }

                  lDispatcher.StartCampDisp(rCampaign.campId, lCampInfo.clientId,lObdTTSText);

                  snprintf (lLogText, MAX_LOG_TEXT_LEN,
                        "CMPID:%d CLINTID:%d Type:%d Status:%d AppId:%d TzFlg:%d Dispatcher Exit[%lu]",
                        rCampaign.campId, rCampaign.clientId, rCampaign.campType, rCampaign.campStatus,
                        rCampaign.campAppId, rCampaign.timeZoneFlg, syscall(224));
                  T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(OBD_SCH05, lLogText);

                  // Dispatcher child process exiting.
                  exit(2);
               }
            }
            else if (lScheduler == RSN_OBD_RESCHLD_SUCCESS)
            {
               snprintf (lLogText, MAX_LOG_TEXT_LEN, "Campaign Rescheduling Success "
                     "CAMPID:%d CLINTID:%d Rsn:%d[%s]",rCampaign.campId, rCampaign.clientId, 
                     lScheduler, IvrUtil::ConvertEvrReasonToStr(lScheduler));
               T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(OBD_SCH07, lLogText);
               this->GenerateEvr(rCampaign, EVT_IVR_OBD_SCHEDULE, CAS_IVR_OBD_SUCCESS, 
                     (EnumIvrReason)lScheduler);
            }
            else
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                     "Scheduling Failed CMPID:%d CLINTID:%d Type:%d Status:%d AppId:%d EC:%d[%s]",
                     rCampaign.campId, rCampaign.clientId, rCampaign.campType, rCampaign.campStatus,
                     rCampaign.campAppId, lScheduler,
                     IvrUtil::ConvertEvrReasonToStr(lScheduler));
               TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(OBD_SCH12, lLogText);
               this->GenerateEvr(rCampaign, EVT_IVR_OBD_SCHEDULE, 
                     CAS_IVR_OBD_FAILURE, lScheduler);
            }
         }
         return true;

      default:
         TERR (gTrace, printf ("%s: Db Exception in ObdValSchCampaign\n", gProcessName););
         gLog.GenerateLog(OBD_SCH08, lLogText); 
         this->GenerateEvr(rCampaign, EVT_IVR_OBD_SCHEDULE, 
               CAS_IVR_OBD_FAILURE, RSN_OBD_DB_ERR);
         return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : GetCampaign
// DESCRIPTION : Reads from the DB - CAMPAIGN MAST tabel
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdScheduler::GetCampaign (ObdCampaign & rCampaign)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   memset (&rCampaign, 0, sizeof (rCampaign));


   //pthread_mutex_lock (&gDbMutexLock);
   std::lock_guard<std::mutex> lock(gDbMutexLock);
   DbErrorCodes lDbError = mObdDbMgr.ObdGetCampaign (mInstanceId, mNodeId, rCampaign);
   // pthread_mutex_unlock (&gDbMutexLock);
   switch (lDbError)
   {
      case DB_NO_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "GetCampaign CMPID:%d CLINTID:%d", rCampaign.campId, rCampaign.clientId);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););               
         gLog.GenerateLog(OBD_SCH01, lLogText);
         return true;

      case DB_NO_RECORD_FOUND_ERR:
         sleep(1);
         return false;

      default:
         TERR (gTrace, printf ("%s: Db Eception in GetCampaign\n", gProcessName););
         gLog.GenerateLog(OBD_SCH02, lLogText);
         // No need to sleep in error conditions , imediate retry
         //sleep (1);
         return false;
   }
}
