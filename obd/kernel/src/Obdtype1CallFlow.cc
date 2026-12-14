static const char *id = "@(#) $Id: Obdtype1CallFlow.cc,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// Obdtype1CallFlow.cc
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
#include "Obdtype1CallFlow.h"
extern Log              gLog;
extern TEXT        gLogText[MAX_LOG_TEXT_LEN];
//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype1CallFlow::Obdtype1CallFlow()
{
}

//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype1CallFlow::~Obdtype1CallFlow()
{
}
/*
//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype1CallFlow::Init()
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
BOOLEAN Obdtype1CallFlow::Init()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (false == ReadConfig())
   {
      sprintf(lLogText, "ReadConfig failed");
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
BOOLEAN Obdtype1CallFlow::ReadConfig()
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

   if (CFG_OK != lCfgRead.GetConfigStr("TYPE_1_APP_PREFIX",
            mAppPrifix,
            IVR_MIN_APP_NAME_LEN,
            IVR_MAX_APP_NAME_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for TYPE_1_APP_PREFIX");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config TYPE_1_APP_PREFIX : %s" ,mAppPrifix);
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
// METHOD      : ReadRequest() 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype1CallFlow::ReadRequest()
{
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes   lDbErr;
   INT16          lStatus  = 0;

   memset(&mObdCallFlow, 0, sizeof(ObdCallFlow));

   lDbErr = gObdDbManager.FetchObdType1Flow(mObdCallFlow);
   //Fetch Request from Db
   if(lDbErr != DB_NO_ERR)
   {
      if(lDbErr == DB_NO_RECORD_FOUND_ERR)
         return false;
      else 
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Db Error occurred Err:%d", lDbErr);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML04, lLogText);
         return false;
      }
   }

   lStatus = 1;
   lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lStatus);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to update status for VXML creation start. Db Error Err:%d", lDbErr);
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
BOOLEAN Obdtype1CallFlow::ProcessRequest()
{
   TEXT                       lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes               lDbErr = DB_NO_ERR;
   INT16                      lStatus  = 0;
   EnumObdCampStatus          lCampStatus;
   INT32                      lType = 2;

   if(false == writetovxmlFile())
   {

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Write to Vxml File Failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML07, lLogText);
      return false;
   }

   lStatus = 2;
   lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lStatus);

   if(lDbErr != DB_NO_ERR)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to update VXML to active state. DB Error: %d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);
      return false;
   }

   lCampStatus = OBD_CAMP_STATUS_CREATED;
   lDbErr = gObdDbManager.UpdateCampaignStatus(mObdCallFlow.appId, lCampStatus, lType);
   if(lDbErr != DB_NO_ERR)
   {
       snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to set campaign status to CREATED. DB Error: %d", lDbErr);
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
BOOLEAN Obdtype1CallFlow::writetovxmlFile()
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
      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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
         lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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
         lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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
      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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
      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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

   lDbErr = gObdDbManager.Updatetype1mast(mObdCallFlow, lUpdateDir);

   if(lDbErr != DB_NO_ERR)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);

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




