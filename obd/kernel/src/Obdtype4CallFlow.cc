static const char *id = "@(#) $Id: Obdtype4CallFlow.cc,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// Obdtype4CallFlow.cc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright (C) 2005
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION : Creates the Obd file with Audio/Dtmp Inputs.

//
// Originated: VIJAY M                               Date: 12-JUNE-2013
//----------------------------------------------------------------------
#include "Obdtype4CallFlow.h"
extern Log              gLog;
extern TEXT        gLogText[MAX_LOG_TEXT_LEN];
TEXT                   gTTSApiKey[OBD_MAX_PATH_LEN];
TEXT                   gTTSApiUrl[OBD_MAX_PATH_LEN];
TEXT                   gTTSApiType[OBD_MAX_PATH_LEN];
TEXT                   gTTSCampDir[OBD_MAX_PATH_LEN];
TEXT                   gTTSAudioFormat[OBD_MAX_PATH_LEN];
INT16                  gTTSConvModelID;
//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype4CallFlow::Obdtype4CallFlow()
{
}

//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype4CallFlow::~Obdtype4CallFlow()
{
}
/*
//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::Init()
{
TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

if (false == ReadConfig())
{
sprintf(lLogText, "ReadConfig failed");
gLog.GenerateLog(OBD_VXML01, lLogText);
TERR(gTrace, printf("%s: %s. Exiting...\n", gProcessName, lLogText);)
return false;
}

if(DB_NO_ERR != mObdDbManager.Init())
{
sprintf(lLogText, "DataBase Initialization failed.");
T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
gLog.GenerateLog(OBD_VXML02, lLogText);
return false;
}

return true;
}
*/
//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : ObdDbManager
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::Init()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (false == ReadConfig())
   {
      sprintf(lLogText, "ReadConfig failed");
      gLog.GenerateLog(OBD_VXML01, lLogText);
      TERR(gTrace, printf("%s: %s. Exiting...\n", gProcessName, lLogText);)
         return false;
   }

   if (false == ReadSystemCfg())
   {
      sprintf(lLogText, "ReadSystemConfig failed");
      gLog.GenerateLog(OBD_VXML01, lLogText);
      TERR(gTrace, printf("%s: %s. Exiting...\n", gProcessName, lLogText);)
         return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadConfig()
// DESCRIPTION : Reads Config Data
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
//--------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::ReadConfig()
{
   TEXT         lLogText[MAX_LOG_TEXT_LEN];
   CfgRead      lCfgRead(gProcessName);

   if (true != lCfgRead.CfgInit(IVR_KER_CFG) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Could not open file %s",
            IVR_KER_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigStr("VXML_DELIEVER_DIR",
            mAudioFileDir,
            IVR_MIN_XML_FILE_LEN,
            IVR_MAX_XML_FILE_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for VXML_DELIEVER_DIR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config VXML_DELIEVER_DIR: %s" ,mAudioFileDir);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   if (CFG_OK != lCfgRead.GetConfigStr("IVR_CCXML_FILE_PATH",
            mCcxmlFileDir,
            IVR_MIN_XML_FILE_LEN,
            IVR_MAX_XML_FILE_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for IVR_CCXML_FILE_PATH");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config IVR_CCXML_FILE_PATH: %s" ,mCcxmlFileDir);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   if (CFG_OK != lCfgRead.GetConfigStr("TYPE_NTTS_APP_PREFIX",
            mAppPrifix,
            IVR_MIN_APP_NAME_LEN,
            IVR_MAX_APP_NAME_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for TYPE_NTTS_APP_PREFIX");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config TYPE_NTTS_APP_PREFIX : %s" ,mAppPrifix);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););


   if ( CFG_OK != lCfgRead.GetConfigNum(
            "OBD_DTMF_TIMEOUT",
            mDtmfTimeout,
            OBD_MIN_DTMF_TIMEOUT,
            OBD_MAX_DTMF_TIMEOUT))
   {
      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s, taking default value  \n", "OBD_DTMF_TIMEOUT");
      TERR(gTrace, printf("%s: Config read failed for %s\n", gProcessName, "OBD_DTMF_TIMEOUT");)
         gLog.GenerateLog(GSYS11, lLogText);
      mDtmfTimeout = 5;
   }
   T(gTrace, printf("%s: Config OBD_DTMF_TIMEOUT = %d\n", gProcessName, mDtmfTimeout);)

      if ( CFG_OK != lCfgRead.GetConfigNum(
               "OBD_REPROMPT_REQUIRED",
               mRepromptRequired,
               MIN_BOOL,
               MAX_BOOL))
      {
         snprintf( lLogText, MAX_LOG_TEXT_LEN,
               "Error in Reading Parameter %s, taking default value \n", "OBD_REPROMPT_REQUIRED");
         TERR(gTrace, printf("%s: Config read failed for %s\n", gProcessName, "OBD_REPROMPT_REQUIRED");)
            gLog.GenerateLog(GSYS11, lLogText);
         mRepromptRequired = 0;
      }
   T(gTrace, printf("%s: Config OBD_REPROMPT_REQUIRED = %d\n", gProcessName, mRepromptRequired);)



      lCfgRead.CfgDeInit();

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadSystemCfg()
// DESCRIPTION : Reads Config Data from system.cfg
// PARAMETER   : no arguments
// RETURN      : BOOLEAN
// THROWS      : none
//--------------------------------------------------------------
BOOLEAN  Obdtype4CallFlow:: ReadSystemCfg()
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
   if (lCfgRead.GetConfigStr ("OBD_NTTS_CAMP_PATH", gTTSCampDir,
            OBD_MIN_PATH_LEN, OBD_MAX_PATH_LEN) != CFG_OK)
   {

      snprintf( lLogText, MAX_LOG_TEXT_LEN,
            "Error in Reading Parameter %s \n",
            "OBD_TTS_API_URL");
      TERR(gTrace, printf("%s: Config read failed for %s\n",
               gProcessName, "OBD_NTTS_CAMP_PATH");)
         gLog.GenerateLog(GSYS11, lLogText);
      lCfgRead.CfgDeInit();
      return false;

   }
   T (gTrace, printf ("%s: OBD_NTTS_CAMP_PATH = %s\n",
            gProcessName, gTTSCampDir););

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


   lCfgRead.CfgDeInit();


   return true;
}

//-------------------------------------------------------------
// METHOD      : FormatTTSMessage()
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::FormatTTSMessage(TEXT *ttsMsg, TEXT *formattedMsg, INT16 length)
{
    if (formattedMsg == NULL || ttsMsg == NULL || length <= 0)
        return false;

    INT16 index = 0;

    for (INT16 ind = 0; ttsMsg[ind] != '\0' && index < length - 1; ind++)
    {
        if (ttsMsg[ind] == '\n' || ttsMsg[ind] == '\r')
        {
            formattedMsg[index++] = ' ';
        }
        else if (ttsMsg[ind] == '\"' || ttsMsg[ind] == '\\')
        {
            if (index < length - 2)
            {
                formattedMsg[index++] = '\\';
                formattedMsg[index++] = ttsMsg[ind];
            }
            else
            {
                return false;
            }
        }
        else
        {
            formattedMsg[index++] = ttsMsg[ind];
        }
    }

    formattedMsg[index] = '\0';
    return true;
}
//-------------------------------------------------------------
// METHOD      : ConvertTTS()
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::ConvertTTS ( ObdCallFlow  &lObdCallFlow, NObdTTSText & lNObdTTSText)
{
   // File pointer for reading the generated audio file
   FILE*          lAudiofilePtr = NULL;
   TEXT           ffmpegCmd[OBD_MAX_TTS_LEN];
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1]= "";
   TEXT           lProcessName[OBD_MAX_PROCESS_NAME + 1] = "";
   INT16          lRetryAttempt = 0;
   TEXT           ttsFormatedMessage[OBD_MAX_TTS_LEN];
   // Status flag for TTS
   INT16          ttsStatus = -1;
   TEXT           outputPath[OBD_MAX_PATH_LEN];
   TEXT           lUpdateDir[OBD_MAX_PATH_LEN];
   TEXT           curlAPICmd[OBD_MAX_TTS_LEN];
   TEXT           dirCmd[OBD_MAX_PATH_LEN];
   TEXT           tempPath[OBD_MAX_PATH_LEN];
   TEXT           soxCmd[OBD_MAX_TTS_LEN];
   FILE*          lAudioTmpPtr = NULL;
   DbErrorCodes   lDbErr;
   INT32          lType = 5;
   EnumObdCampStatus          lCampStatus;

   strncpy(lNObdTTSText.audioType, gTTSAudioFormat, sizeof(lNObdTTSText.audioType) - 1);
   lNObdTTSText.audioType[sizeof(lNObdTTSText.audioType) - 1] = '\0';  // ensure null-termination

   if (lNObdTTSText.quota <= 0)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "NTTS campaign failed |QL_APP_ID:%d | CAMP_ID:%d | CLIENT_ID:%d |  Available quota is not enough | Available Quota:%d",
            lNObdTTSText.appId,
            lNObdTTSText.campId,
            lNObdTTSText.clientId,
            lNObdTTSText.quota);
      gLog.GenerateLog(OBD_SCH05, lLogText);
      lCampStatus = OBD_CAMP_STATUS_PAUSED;
      lDbErr = gObdDbManager.UpdateCampaignStatus(lNObdTTSText.appId, lCampStatus,lType);
      if(lDbErr != DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Update Campaign paused Failed |QL_APP_ID:%d | CAMP_ID:%d | Db Error Err:%d",
               lNObdTTSText.appId,
               lNObdTTSText.campId,
               lDbErr);

         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML05, lLogText);
         return false;
      }
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Update Campaign paused Successfully | QL_APP_ID:%d  | CAMP_ID:%d | STATUS:%d",
            lNObdTTSText.appId,
            lNObdTTSText.campId,
            lCampStatus);
      gLog.GenerateLog(OBD_SCH05, lLogText);
      return false;
   }

   // Construct the campaign-specific directory path for storing TTS data.
   // Created directory with postfix campid,

   snprintf(lUpdateDir, sizeof(lUpdateDir), "%sNTTS_%d",
         gTTSCampDir, lNObdTTSText.appId);

   snprintf(dirCmd, sizeof(dirCmd), "test -d '%s'", lUpdateDir);

   INT16 dirCheck = system(dirCmd);

   if (dirCheck != 0)
   {
      // Create the campaign directory.
      // To save audio and vxml for the campaign
      snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s'", lUpdateDir);
      system(dirCmd);
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "NTTS campaign directory created | QL_APP_ID:%d | CLIENT_ID:%d | Dir:%s",
            lNObdTTSText.appId,
            lNObdTTSText.clientId,
            lUpdateDir);
      gLog.GenerateLog(OBD_SCH05, lLogText);

      snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s/audio'", lUpdateDir);
      system(dirCmd);
      snprintf(dirCmd, sizeof(dirCmd), "mkdir -p '%s/temp'", lUpdateDir);
      system(dirCmd);
   }

   // Save the final campaign-specific TTS directory path into the TTS structure.
   snprintf(lNObdTTSText.ttsCampDir,sizeof(lNObdTTSText.ttsCampDir), "%s",lUpdateDir);
   snprintf(tempPath, sizeof(tempPath), "%s/temp/%d.%s",
         lNObdTTSText.ttsCampDir,
         lNObdTTSText.appId,
         lNObdTTSText.audioType);

   snprintf(outputPath, sizeof(outputPath), "%s/audio/%d.wav",
         lNObdTTSText.ttsCampDir, lNObdTTSText.appId);

   if (false == FormatTTSMessage(lNObdTTSText.message, ttsFormatedMessage, sizeof(ttsFormatedMessage)))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Failed Parse | QL_APP_ID:%d | CAMPID:%d | CLIENTID:%d | message:%s",
            lNObdTTSText.appId,
            lNObdTTSText.campId,
            lNObdTTSText.clientId,
            lNObdTTSText.message);

      gLog.GenerateLog(OBD_SCH05, lLogText);
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Parse Success | CAMPID:%d | CLIENTID:%d | message:%s | formattedMsg:%s",
            lNObdTTSText.campId,
            lNObdTTSText.clientId,
            lNObdTTSText.message,
            ttsFormatedMessage);

      gLog.GenerateLog(OBD_SCH05, lLogText);
   }

   if(gTTSConvModelID==2){
      snprintf(curlAPICmd, sizeof(curlAPICmd),
            "echo \"%s\" | /usr/local/bin/piper -m $PIPER_VOICE_DIR/%s-%s/%s-%s.onnx -f %s",
            lNObdTTSText.message,       // The text to convert to speech
            lNObdTTSText.modelId,
            lNObdTTSText.voiceId,
            lNObdTTSText.modelId,
            lNObdTTSText.voiceId,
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
            gTTSApiType, gTTSApiUrl, lNObdTTSText.voiceId,
            gTTSApiKey,
            ttsFormatedMessage,
            lNObdTTSText.modelId,
            tempPath);
   }
   int ret =  system(curlAPICmd);

   TEXT* ttsEngine = (gTTSConvModelID == 2) ? (TEXT*)"Piper" : (TEXT*)"ElevenLabs";

   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "%s API called for NTTS conversion | TTS_CON_MODEL_ID:%d | CAMPID:%d | CLIENTID:%d | voiceId:%s | modelId:%s | tempPath:%s",
         ttsEngine,
         gTTSConvModelID,
         lNObdTTSText.campId,
         lNObdTTSText.clientId,
         lNObdTTSText.voiceId ? lNObdTTSText.voiceId : "NULL",
         lNObdTTSText.modelId ? lNObdTTSText.modelId : "NULL",
         tempPath ? tempPath : "NULL");
   gLog.GenerateLog(OBD_SCH05, lLogText);

   lAudioTmpPtr = fopen(tempPath, "rb");

   if (lAudioTmpPtr == NULL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "NTTS API call FAILED | QL_APP_ID:%d | CAMPID:%d | CLIENTID:%d | Expected file not found:%s",
            lNObdTTSText.appId,
            lNObdTTSText.campId,
            lNObdTTSText.clientId,
            outputPath);
      gLog.GenerateLog(OBD_SCH05, lLogText);

      // Increment existing DB value
      lNObdTTSText.ttsRetryAttempt++;

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "NTTS Retry Attempt Incremented |Attempt:%d| CLIENT_ID:%d| APP_ID:%d",
            lNObdTTSText.ttsRetryAttempt,
            lNObdTTSText.clientId,
            lNObdTTSText.appId);

      gLog.GenerateLog(DBP08, lLogText);

      lDbErr = gObdDbManager.UpdateRetryAtmptObdType4(
            lObdCallFlow,
            lNObdTTSText.ttsRetryAttempt);
      return false;
   }
   else{
      // Construct the sox command to convert MP3 to WAV format suitable for playback.
      // Build sox command: convert MP3 → WAV (8kHz, mono, a-law)

      snprintf(soxCmd, sizeof(soxCmd),
            "sox %s -r 8000 -c 1 -e a-law %s",
            tempPath, outputPath);

      // Execute sox command
      INT16 convRet = system(soxCmd);

      // Log after conversion
      lAudiofilePtr = fopen(outputPath, "rb");


      if (lAudiofilePtr != NULL)
      {


         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "NTTS File Converted | QL_APP_ID:%d |CAMPID:%d |CLIENTID:%d |  File:%s",
               lNObdTTSText.appId,
               lNObdTTSText.campId,
               lNObdTTSText.clientId,
               outputPath);
         gLog.GenerateLog(OBD_SCH05, lLogText);

         strncpy(lObdCallFlow.audioFilePath,
               outputPath,
               sizeof(lObdCallFlow.audioFilePath) - 1);
         gLog.GenerateLog(OBD_SCH05, lLogText);
      }
      else
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "NTTS File Conversion Failed |QL_APP_ID:%d |CAMPID:%d |CLIENTID:%d  | File:%s ",
               lNObdTTSText.appId,
               lNObdTTSText.campId,
               lNObdTTSText.clientId,
               outputPath);
         gLog.GenerateLog(OBD_SCH05, lLogText);

         // Increment existing DB value
         lNObdTTSText.ttsRetryAttempt++;

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "NTTS Retry Attempt Incremented |Attempt:%d| CLIENT_ID:%d| APP_ID:%d",
               lNObdTTSText.ttsRetryAttempt,
               lNObdTTSText.clientId,
               lNObdTTSText.appId);

         gLog.GenerateLog(DBP08, lLogText);

         lDbErr = gObdDbManager.UpdateRetryAtmptObdType4(
               lObdCallFlow,
               lNObdTTSText.ttsRetryAttempt);

         return false;

      }
   }
   return true;
}
//-------------------------------------------------------------
// METHOD      : ReadRequest() 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::ReadRequest()
{
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes   lDbErr;
   INT16          lStatus  = 0;

   memset(&mObdCallFlow, 0, sizeof(ObdCallFlow));
   NObdTTSText lNObdTTSText;
   memset(&lNObdTTSText, 0, sizeof(lNObdTTSText));


   lDbErr = gObdDbManager.FetchObdType4Flow(mObdCallFlow,lNObdTTSText);
   //Fetch Request from Db

   if(lDbErr != DB_NO_ERR)

   {

      if(lDbErr == DB_NO_RECORD_FOUND_ERR)
      {

         return false;
      }
      else 
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Db Error occurred Err:%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML04, lLogText);
         return false;
      }
   }


   if(false == ConvertTTS(mObdCallFlow, lNObdTTSText))
   {
      sprintf(lLogText, "Noraml TTS Conversion failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   lStatus = 1;
   lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lStatus);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Failed. Db Error Err:%d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "Fetched Obd Flow Request ClientId : %d AppId:%d", mObdCallFlow.clientId, mObdCallFlow.appId);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_VXML06, lLogText);
   return true; 
}

//-------------------------------------------------------------
// METHOD      : ProcessRequest() 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::ProcessRequest()
{
   TEXT                       lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes               lDbErr = DB_NO_ERR;
   INT16                      lStatus  = 0;
   EnumObdCampStatus          lCampStatus;
   INT32                      lType = 5;

   if(false == writetovxmlFile())
   {

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Write to Vxml File Failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML07, lLogText);
      return false;
   }

   lStatus = 2;
   lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lStatus);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Failed. Db Error Err:%d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);
      return false;
   }

   lCampStatus = OBD_CAMP_STATUS_CREATED;
   lDbErr = gObdDbManager.UpdateCampaignStatus(mObdCallFlow.appId, lCampStatus, lType);
   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Failed. Db Error Err:%d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);
      return false;
   }
   else
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Request Processed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML08, lLogText);
      return false;
   }

}
//-------------------------------------------------------------
// METHOD      : writetovxmlFile()
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype4CallFlow::writetovxmlFile()
{
   INT16          lCount = 0;
   INT16          lDbStatus  = 0;
   //INT16          lPromptCount = 0;
   TEXT           lUpdateDir[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT           lFileName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lDirName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lMoveFile[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lCcxmlFile[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lCcxmlFilepath[IVR_MAX_XML_FILE_LEN];

   FILE *         lpVxmlFile;
   FILE*          lAudiofilePtr = NULL;
   DbErrorCodes   lDbErr;


   memset(&lDirName, 0, sizeof(lDirName));
   sprintf(lDirName , "mkdir -p %s/%s%d/xml\n", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   if(-1 == system(lDirName))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Created : %s" , lDirName);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }

   memset(&lDirName, 0, sizeof(lDirName));
   sprintf(lDirName , "mkdir -p %s/%s%d/audio", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   if(-1 == system(lDirName))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Created : %s" , lDirName);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }

   memset(&lDirName, 0, sizeof(lDirName));
   sprintf(lDirName , "mkdir -p %s/%s%d/script", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
   //lRetValue = system(lDirName);
   if(-1 == system(lDirName))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Created  : %s" , lDirName);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }
   memset(&lDirName, 0, sizeof(lDirName));

   sprintf(lFileName, "%s/%s%d/xml/main.vxml", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
   sprintf(lUpdateDir, "%s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   lpVxmlFile = fopen(lFileName ,"w+a");

   if(lpVxmlFile == NULL)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to Open File %s", lFileName);
      T(gTrace , printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML03, lLogText);

      memset(&lDirName, 0, sizeof(lDirName));
      sprintf(lDirName , "rm -rf  %s", mAudioFileDir);

      if(-1 == system(lDirName))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }
      memset(&lDirName, 0, sizeof(lDirName));
      return false;
   }

   fprintf(lpVxmlFile, "%s\n","<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
   fprintf(lpVxmlFile, "%s\n","<vxml version=\"2.1\" xmlns=\"http://www.w3.org/2001/vxml\"");
   fprintf(lpVxmlFile, "%s\n", "xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"");
   fprintf(lpVxmlFile, "%s\n", "xsi:schemaLocation=\"http://www.w3.org/2001/vxml");
   fprintf(lpVxmlFile, "%s\n", "http://www.w3.org/TR/voicexml20/vxml.xsd\">");
   fprintf(lpVxmlFile, "%s\n","<form id=\"OBD\">");

   fprintf(lpVxmlFile, "%s\n","<field name=\"feedback\">");
   fprintf(lpVxmlFile, "%s\n","<property name=\"maxdigits\" value=\"1\" />");
   fprintf(lpVxmlFile, "<property name=\"timeout\" value=\"%ds\" />\n", mDtmfTimeout);
   fprintf(lpVxmlFile, "<property name=\"interdigittimeout\" value=\"%ds\" />\n", mDtmfTimeout);

   if(mObdCallFlow.dtmfEnabledFlag == 1)
   {
      fprintf(lpVxmlFile, "%s\n","<property name=\"bargein\" value=\"true\" />");
      fprintf(lpVxmlFile, "%s\n","<grammar mode=\"dtmf\" root=\"MYRULE\">");
      fprintf(lpVxmlFile, "%s\n","<rule id=\"MYRULE\">");
      fprintf(lpVxmlFile, "%s\n","<one-of>");
      /// ================ First Itreation ==========

      for(lCount = 0; lCount <= 9; lCount++)
      {
         fprintf(lpVxmlFile, "%s","<item>");
         fprintf(lpVxmlFile, "%d",lCount);
         fprintf(lpVxmlFile, "%s\n","</item>");
      }

      fprintf(lpVxmlFile, "%s","<item>");
      fprintf(lpVxmlFile, "%s","*");
      fprintf(lpVxmlFile, "%s\n","</item>");

      fprintf(lpVxmlFile, "%s","<item>");
      fprintf(lpVxmlFile, "%s","#");
      fprintf(lpVxmlFile, "%s\n","</item>");

      fprintf(lpVxmlFile,"%s\n", "</one-of>");
      fprintf(lpVxmlFile,"%s\n", "</rule>");
      fprintf(lpVxmlFile,"%s\n", "</grammar>");

      fprintf(lpVxmlFile,"%s\n", "<property name=\"termchar\" value=\"1234567890\" />");
      fprintf(lpVxmlFile, "%s\n","<prompt>");

      //sprintf(lSourcePath,"<audio source=\"'%s'\"/>", mObdCallFlowParams[lCount].audioFilePath);
      TEXT           lSourcePath[OBD_MAX_AUDIO_FILE_LEN];
      TEXT           lAudioFile[OBD_MAX_AUDIO_FILE_LEN];

      sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/%d.wav'\"/>", mObdCallFlow.appId);

      fprintf(lpVxmlFile, "%s\n",lSourcePath);
      memset(&lSourcePath, 0, sizeof(lSourcePath));

      sprintf(lAudioFile, "%s/%s%d/audio/%d.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId, mObdCallFlow.appId);

      sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlow.audioFilePath, lAudioFile);
      // lRetValue = system(lMoveFile);
      if(-1 == system(lMoveFile))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lAudioFile);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }

      lAudiofilePtr = fopen(lAudioFile, "rb");

      if(lAudiofilePtr == NULL)
      {
         lDbStatus = 3;
         lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

         fclose(lpVxmlFile);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Audio File %s", mObdCallFlow.audioFilePath);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML03, lLogText);
         sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
         if(-1 == system(lDirName))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         }
         memset(&lDirName, 0, sizeof(lDirName));
         return false;
      }

      // lPromptCount++;
      fclose(lAudiofilePtr);
      memset(&lDirName, 0, sizeof(lDirName));
      memset(&lMoveFile, 0, sizeof(lMoveFile));

      fprintf(lpVxmlFile, "</prompt>\n");

      if(mRepromptRequired)
      {
         fprintf(lpVxmlFile, "<noinput count='1'>\n");
         fprintf(lpVxmlFile, "<reprompt/>\n</noinput>\n");
         fprintf(lpVxmlFile, "<noinput count='2'>\n");
         fprintf(lpVxmlFile, "<exit/>\n</noinput>\n");
      }
      else
      {
         fprintf(lpVxmlFile, "<noinput>\n");
         fprintf(lpVxmlFile, "<exit/>\n</noinput>\n");
      }

      fprintf(lpVxmlFile, "<nomatch>\n");
      fprintf(lpVxmlFile, "<exit/>\n");
      fprintf(lpVxmlFile, "</nomatch>\n");

      fprintf(lpVxmlFile, "</field>\n");
   }
   else
   {
      fprintf(lpVxmlFile, "%s\n","<property name=\"bargein\" value=\"false\" />");
      //fprintf(lpVxmlFile,"%s\n", "<property name=\"termchar\" value=\"1234567890\" />");
      fprintf(lpVxmlFile, "%s\n","<prompt>");

      //sprintf(lSourcePath,"<audio source=\"'%s'\"/>", mObdCallFlowParams[lCount].audioFilePath);
      TEXT           lSourcePath[OBD_MAX_AUDIO_FILE_LEN];
      TEXT           lAudioFile[OBD_MAX_AUDIO_FILE_LEN];

      sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/%d.wav'\"/>", mObdCallFlow.appId);

      fprintf(lpVxmlFile, "%s\n",lSourcePath);
      memset(&lSourcePath, 0, sizeof(lSourcePath));

      sprintf(lAudioFile, "%s/%s%d/audio/%d.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId, mObdCallFlow.appId);

      sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlow.audioFilePath, lAudioFile);
      // lRetValue = system(lMoveFile);
      if(-1 == system(lMoveFile))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lAudioFile);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }


      lAudiofilePtr = fopen(lAudioFile, "rb");

      if(lAudiofilePtr == NULL)
      {
         lDbStatus = 3;
         lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

         fclose(lpVxmlFile);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Audio File %s", mObdCallFlow.audioFilePath);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML03, lLogText);
         sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
         if(-1 == system(lDirName))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         }
         memset(&lDirName, 0, sizeof(lDirName));
         return false;
      }

      // lPromptCount++;
      fclose(lAudiofilePtr);
      memset(&lDirName, 0, sizeof(lDirName));
      memset(&lMoveFile, 0, sizeof(lMoveFile));
      fprintf(lpVxmlFile, "%s\n","</prompt>\n");
      fprintf(lpVxmlFile, "<noinput>\n");
      fprintf(lpVxmlFile, "<exit/>\n</noinput>\n");

      fprintf(lpVxmlFile, "<nomatch>\n");
      fprintf(lpVxmlFile, "<exit/>\n");
      fprintf(lpVxmlFile, "</nomatch>\n");
      fprintf(lpVxmlFile, "%s\n","</field>");
   }

   fprintf(lpVxmlFile, "%s\n","</form>\n</vxml>");

   sprintf(lCcxmlFile, "%s/main_ic.ccxml", mCcxmlFileDir);
   sprintf(lMoveFile,"cp '%s' '%s/xml/main_ic.ccxml'", lCcxmlFile, lUpdateDir);

   if(-1 == system(lMoveFile))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lCcxmlFile);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }

   sprintf(lCcxmlFilepath, "%s/%s%d/xml/main_ic.ccxml", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   lAudiofilePtr = fopen(lCcxmlFilepath, "rb");

   if(lAudiofilePtr == NULL)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

      fclose(lpVxmlFile);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Ccxml File %s", lCcxmlFile);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML03, lLogText);
      sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
      if(-1 == system(lDirName))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }
      memset(&lDirName, 0, sizeof(lDirName));
      return false;
   }

   sprintf(lCcxmlFile, "%s/main_og.ccxml", mCcxmlFileDir);
   sprintf(lMoveFile,"cp '%s' '%s/xml/main_og.ccxml'", lCcxmlFile, lUpdateDir);

   if(-1 == system(lMoveFile))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lCcxmlFile);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }

   sprintf(lCcxmlFilepath, "%s/%s%d/xml/main_og.ccxml", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   lAudiofilePtr = fopen(lCcxmlFilepath, "rb");

   if(lAudiofilePtr == NULL)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

      fclose(lpVxmlFile);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Ccxml File %s", lCcxmlFile);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML03, lLogText);
      sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
      if(-1 == system(lDirName))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }
      memset(&lDirName, 0, sizeof(lDirName));
      return false;
   }

   lDbErr = gObdDbManager.Updatetype4mast(mObdCallFlow, lUpdateDir);

   if(lDbErr != DB_NO_ERR)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdType4(mObdCallFlow, lDbStatus);

      fclose(lpVxmlFile);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Type Mast  Failed. Db Error Err:%d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);

      sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

      if(-1 == system(lDirName))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }

      memset(&lDirName, 0, sizeof(lDirName));
      return false;
   }
   fclose(lpVxmlFile);
   return true;
}




