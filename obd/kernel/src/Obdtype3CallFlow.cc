static const char *id = "@(#) $Id: Obdtype3CallFlow.cc,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// Obdtype3CallFlow.cc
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
// Originated: VIJAY M                               Date: 13-JUNE-2013
//----------------------------------------------------------------------
#include "Obdtype3CallFlow.h"
extern Log              gLog;
extern TEXT        gLogText[MAX_LOG_TEXT_LEN];
//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype3CallFlow::Obdtype3CallFlow()
{
}
//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype3CallFlow::~Obdtype3CallFlow()
{
}

/*
//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype3CallFlow::Init()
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
BOOLEAN Obdtype3CallFlow::Init()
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
BOOLEAN Obdtype3CallFlow::ReadConfig()
{
   TEXT         lLogText[MAX_LOG_TEXT_LEN];
   CfgRead      lCfgRead(gProcessName);

   if (true != lCfgRead.CfgInit(IVR_KER_CFG) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Could not open file %s",
            IVR_KER_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText);)
      gLog.GenerateLog(OBD_VXML03, lLogText);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigStr("VXML_DELIEVER_DIR",
            mAudioFileDir,
            IVR_MIN_XML_FILE_LEN,
            IVR_MAX_XML_FILE_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for VXML_DEPLOY_DIR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML02, lLogText);
         lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config VXML_DEPLOY_DIR: %s" ,mAudioFileDir);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   /*if (CFG_OK != lCfgRead.GetConfigStr("IVR_GLOBAL_LIB_PATH",
            mLibFileDir,
            IVR_MIN_XML_FILE_LEN,
            IVR_MAX_XML_FILE_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for IVR_GLOBAL_LIB_PATH");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
      gLog.GenerateLog(OBD_VXML02, lLogText);
         lCfgRead.CfgDeInit();
      return false;
   }
   
   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config IVR_GLOBAL_LIB_PATH: %s" ,mLibFileDir);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););*/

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

   if (CFG_OK != lCfgRead.GetConfigStr("TYPE_3_APP_PREFIX",
            mAppPrifix,
            IVR_MIN_APP_NAME_LEN,
            IVR_MAX_APP_NAME_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for TYPE_3_APP_PREFIX");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config TYPE_3_APP_PREFIX : %s" ,mAppPrifix);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   if (CFG_OK != lCfgRead.GetConfigStr("IVR_GLOBAL_AUDIO_PATH",
            mGlobalIvrPath,
            IVR_MIN_XML_FILE_LEN,
            IVR_MAX_XML_FILE_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for IVR_GLOBAL_AUDIO_PATH");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config IVR_GLOBAL_AUDIO_PATH : %s" ,mGlobalIvrPath);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););


   lCfgRead.CfgDeInit();

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadRequest() 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype3CallFlow::ReadRequest()
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes        lDbErr;
   INT16               lStatus  = 0;
   EnumObdCampStatus   lCampStatus;
   INT32               lType = 4;
   TEXT                lTableName[MAX_LOG_TEXT_LEN] = "OBD_QL_TYPE3_MAST";

   memset(&mObdCallFlow, 0, sizeof(ObdCallFlow));

   lDbErr = gObdDbManager.FetchDtmfCallFlow(mObdCallFlow);
   //Fetch Request from Db
   if(lDbErr != DB_NO_ERR)
   {
      if(lDbErr == DB_NO_RECORD_FOUND_ERR)
      {
         lCampStatus = OBD_CAMP_STATUS_CREATED;
         lDbErr = gObdDbManager.UpdateCampStatusType(lCampStatus, lType, lTableName);
         if(lDbErr != DB_NO_ERR)
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Failed. Db Error Err:%d", lDbErr);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_VXML05, lLogText);
            return false;
         }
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

   lStatus = 1;
   lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lStatus);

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
BOOLEAN Obdtype3CallFlow::ProcessRequest()
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes        lDbErr = DB_NO_ERR;
   INT16               lStatus  = 0;
   EnumObdCampStatus   lCampStatus;
   INT32               lType = 4;

   mTotalCount = 0;
   memset(&mTempCallFlow, 0, sizeof(mTempCallFlow));
   memset(&mObdCallFlowParams, 0, sizeof(mObdCallFlowParams));

   gObdDbManager.FetchDtmfCallFlowDet(mObdCallFlow, mObdCallFlowParams, mTotalCount);

   if(false == writetovxmlFile())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Write to Vxml File Failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML07, lLogText);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   lStatus = 2;
   lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lStatus);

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
   return true;
}
//-------------------------------------------------------------
// METHOD      : writetovxmlFile()
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype3CallFlow::writetovxmlFile()
{
   //   INT16          lCount = 0;
   UINT32         lCount = 0;  
   INT16          lDbStatus  = 0;
   TEXT           lUpdateDir[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT           lFileName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lDirName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lMoveFile[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lSourcePath[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lAudioFile[OBD_MAX_AUDIO_FILE_LEN];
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
      lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed to Open File %s", lFileName);
      T(gTrace , printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(OBD_VXML03, gLogText);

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
   //fprintf(lpVxmlFile, "%s\n", "<meta name=\"Maintainer\" content=\"komal@tayana.in\"/>");
   //if(mObdCallFlow.promptype == 0)

   fprintf(lpVxmlFile, "%s\n","<form id=\"OBD\">");
   fprintf(lpVxmlFile, "%s\n","<block>");
   fprintf(lpVxmlFile, "%s\n", "<prompt>");
   sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/welcome.wav'\"/>");

   fprintf(lpVxmlFile, "%s\n",lSourcePath);
   fprintf(lpVxmlFile, "%s\n","</prompt>");
   fprintf(lpVxmlFile, "%s\n","</block>");

   sprintf(lAudioFile, "%s/%s%d/audio/welcome.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
   sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlow.welcomeprompt, lAudioFile);

   // lRetValue = system(lMoveFile);
   if(-1 == system(lMoveFile))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lAudioFile);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }


   //      lAudiofilePtr = fopen(mObdCallFlowParams[lCount].audioFilePath, "rb");
   lAudiofilePtr = fopen(lAudioFile, "rb");

   if(lAudiofilePtr == NULL)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

      fclose(lpVxmlFile);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid welcome Audio File %s", mObdCallFlow.welcomeprompt);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML03, lLogText);
      sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
      if(-1 == system(lDirName))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      }
      return false;
   }
   fclose(lAudiofilePtr);

   memset(&lDirName, 0, sizeof(lDirName));
   memset(&lMoveFile, 0, sizeof(lMoveFile));
   memset(&lAudioFile, 0, sizeof(lAudioFile));
   memset(&lSourcePath, 0, sizeof(lSourcePath));

   fprintf(lpVxmlFile, "%s\n","<field name=\"feedback\">");
   fprintf(lpVxmlFile, "%s\n","<property name=\"maxdigits\" value=\"1\" />");
   fprintf(lpVxmlFile, "%s\n","<property name=\"timeout\" value=\"5s\" />");
   fprintf(lpVxmlFile, "%s\n","<property name=\"interdigittimeout\" value=\"2s\" />");
   fprintf(lpVxmlFile, "%s\n","<property name=\"bargein\" value=\"true\" />");
   fprintf(lpVxmlFile, "%s\n","<grammar mode=\"dtmf\" root=\"MYRULE\">");
   fprintf(lpVxmlFile, "%s\n","<rule id=\"MYRULE\">");
   fprintf(lpVxmlFile, "%s\n","<one-of>");
   /// ================ First Itreation ==========

   for(lCount = 0; lCount <= mTotalCount - 1; lCount++)
   {
      fprintf(lpVxmlFile, "%s","<item>");
      fprintf(lpVxmlFile, "%s",mObdCallFlowParams[lCount].dtmf);
      fprintf(lpVxmlFile, "%s\n","</item>");
   }
   fprintf(lpVxmlFile,"%s\n", "</one-of>");
   fprintf(lpVxmlFile,"%s\n", "</rule>");
   fprintf(lpVxmlFile,"%s\n", "</grammar>");

   fprintf(lpVxmlFile,"%s\n", "<property name=\"termchar\" value=\"1234567890*#\" />");
   fprintf(lpVxmlFile, "%s\n","<prompt>");

   /// ================ Second Itreation ==========
   for(lCount = 0; lCount <= mTotalCount - 1; lCount++)
   {

      //sprintf(lSourcePath,"<audio source=\"'%s'\"/>", mObdCallFlowParams[lCount].audioFilePath);
      sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/%d.wav'\"/>", mObdCallFlowParams[lCount].seqnum);

      fprintf(lpVxmlFile, "%s\n",lSourcePath);
      memset(&lSourcePath, 0, sizeof(lSourcePath));

      sprintf(lAudioFile, "%s/%s%d/audio/%d.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId, mObdCallFlowParams[lCount].seqnum);

      sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlowParams[lCount].dtmfprompt, lAudioFile);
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
         lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

         fclose(lpVxmlFile);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Audio File %s", mObdCallFlowParams[lCount].dtmfprompt);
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
      fclose(lAudiofilePtr);
   }

   memset(&lDirName, 0, sizeof(lDirName));
   memset(&lMoveFile, 0, sizeof(lMoveFile));
   memset(&lAudioFile, 0, sizeof(lAudioFile));
   memset(&lSourcePath, 0, sizeof(lSourcePath));

   fprintf(lpVxmlFile, "%s\n","</prompt>");

   if(mObdCallFlow.repromptNum > 1)
   {
      TEXT lTempStr[50];
      sprintf(lTempStr, "<noinput count='%d'>",  mObdCallFlow.repromptNum);
      fprintf(lpVxmlFile, lTempStr);
      fprintf(lpVxmlFile, "\n<exit/>\n");
      fprintf(lpVxmlFile, "</noinput>\n");

      if(strcmp(mObdCallFlow.noninputprompt, "") != 0)
      {
         fprintf(lpVxmlFile, "<noinput>\n<prompt>\n");
         fprintf(lpVxmlFile, "%s\n", "<audio expr=\"session.application.path+'/audio/noinput.wav'\"/>");
         fprintf(lpVxmlFile, "</prompt>\n<reprompt/>\n</noinput>\n");


         sprintf(lAudioFile, "%s/%s%d/audio/noinput.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

         sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlow.noninputprompt, lAudioFile);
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
            lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

            fclose(lpVxmlFile);

            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid NoInput Audio File %s", mObdCallFlow.noninputprompt);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_VXML03, lLogText);
            sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
            if(-1 == system(lDirName))
            {
               snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
               T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            }
            return false;
         }
         memset(&lDirName, 0, sizeof(lDirName));
         fclose(lAudiofilePtr);
      }
      else 
      {
         TEXT lTmpInvstr[50];
         fprintf(lpVxmlFile, "%s\n", "<noinput>");
         fprintf(lpVxmlFile, "%s\n", "<prompt>");
         sprintf(lTmpInvstr, "<audio expr=\"'%s/%d/noinput.wav'\"/>\n", mGlobalIvrPath, mObdCallFlow.langId);
         fprintf(lpVxmlFile, lTmpInvstr);
         fprintf(lpVxmlFile, "</prompt>\n<reprompt/>\n</noinput>\n");
      }
   }
   else
   {
      TEXT lTempStr[50];
      sprintf(lTempStr, "<noinput count='%d'>",  mObdCallFlow.repromptNum);
      fprintf(lpVxmlFile, lTempStr);
      fprintf(lpVxmlFile, "\n<exit/>\n");
      fprintf(lpVxmlFile, "</noinput>\n");
   }

   if(mObdCallFlow.repromptNum > 1)
   {
      TEXT lTempStr[50];
      sprintf(lTempStr, "<nomatch count='%d'>", mObdCallFlow.repromptNum);
      fprintf(lpVxmlFile, lTempStr);
      fprintf(lpVxmlFile, "\n<exit/>\n");
      fprintf(lpVxmlFile, "</nomatch>\n");

      if(strcmp(mObdCallFlow.invprompt, "") != 0)
      {
         fprintf(lpVxmlFile, "<nomatch>\n<prompt>\n");
         fprintf(lpVxmlFile, "%s\n", "<audio expr=\"session.application.path+'/audio/invalid.wav'\"/>");
         fprintf(lpVxmlFile, "</prompt>\n<reprompt/>\n</nomatch>\n");
      }
      else
      {
         TEXT lTmpInvstr[50];
         fprintf(lpVxmlFile, "%s\n", "<nomatch>");
         fprintf(lpVxmlFile, "%s\n", "<prompt>");
         sprintf(lTmpInvstr, "<audio expr=\"'%s/%d/invalid.wav'\"/>\n", mGlobalIvrPath, mObdCallFlow.langId);
         //fprintf(lpVxmlFile, "%s\n", "<audio expr=\"session.application.path+'/audio/invalid.wav'\"/>");
         fprintf(lpVxmlFile, lTmpInvstr);
         fprintf(lpVxmlFile, "</prompt>\n<reprompt/>\n</nomatch>\n");
      }
   }
   else
   {
      TEXT lTempStr[50];
      sprintf(lTempStr, "<nomatch count='%d'>", mObdCallFlow.repromptNum);
      fprintf(lpVxmlFile, lTempStr);
      fprintf(lpVxmlFile, "\n<exit/>\n");
      fprintf(lpVxmlFile, "</nomatch>\n");
   }

   fprintf(lpVxmlFile, "%s\n","</field>");
   fprintf(lpVxmlFile, "%s\n","<filled>");

   /// ================ Third Itreation ==========
   TEXT           lDtmfFile[OBD_MAX_AUDIO_FILE_LEN];

   for(lCount = 0; lCount <= mTotalCount - 1; lCount++)
   {

      if(lCount == 0)
      {
         sprintf(lDtmfFile, "%s%s%s", "<if cond=\"feedback == ", mObdCallFlowParams[lCount].dtmf, "\">");
      }
      else
      {
         sprintf(lDtmfFile, "%s%s%s", "<elseif cond=\"feedback == ", mObdCallFlowParams[lCount].dtmf, "\"/>");
      }

      fprintf(lpVxmlFile, "%s\n",lDtmfFile);
      fprintf(lpVxmlFile, "%s\n", "<prompt bargein=\"false\">");
      sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/confirmation_%d.wav'\"/>", mObdCallFlowParams[lCount].seqnum);
      fprintf(lpVxmlFile, "%s\n",lSourcePath);
      fprintf(lpVxmlFile, "%s\n","</prompt>");

      sprintf(lAudioFile, "%s/%s%d/audio/confirmation_%d.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId, mObdCallFlowParams[lCount].seqnum);

      //  sprintf(lMoveFile,"cp %s %s", mObdCallFlowParams[lCount].dtmfprompt, lAudioFile);
      sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlowParams[lCount].confermstring, lAudioFile);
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
         lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

         fclose(lpVxmlFile);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Audio File %s", mObdCallFlowParams[lCount].confermstring);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML03, lLogText);
         sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
         if(-1 == system(lDirName))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         }
         return false;
      }
      memset(&lDirName, 0, sizeof(lDirName));
      fclose(lAudiofilePtr);
   }

   memset(&lDirName, 0, sizeof(lDirName));
   memset(&lMoveFile, 0, sizeof(lMoveFile));
   memset(&lAudioFile, 0, sizeof(lAudioFile));
   memset(&lDtmfFile, 0, sizeof(lDtmfFile));

   if(strcmp(mObdCallFlow.invprompt, "") != 0)
   {
      fprintf(lpVxmlFile, "%s\n", "<else/>");
      fprintf(lpVxmlFile, "%s\n", "<prompt bargein=\"false\">");
      fprintf(lpVxmlFile, "%s\n", "<audio expr=\"session.application.path+'/audio/invalid.wav'\"/>");
      fprintf(lpVxmlFile, "%s\n", "</prompt>");
      fprintf(lpVxmlFile, "%s\n", "</if>");

      sprintf(lAudioFile, "%s/%s%d/audio/invalid.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
      sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlow.invprompt, lAudioFile);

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
         lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

         fclose(lpVxmlFile);

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Inv Audio File %s", mObdCallFlowParams[lCount].dtmfprompt);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(OBD_VXML03, lLogText);
         sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
         if(-1 == system(lDirName))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Removed : %s" , lDirName);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         }
         return false;
      }
      fclose(lAudiofilePtr);
   }
   else
   {
      TEXT lTmpInvstr[50];
      fprintf(lpVxmlFile, "%s\n", "<else/>");
      fprintf(lpVxmlFile, "%s\n", "<prompt bargein=\"false\">");
      sprintf(lTmpInvstr, "<audio expr=\"'%s/%d/invalid.wav'\"/>", mGlobalIvrPath, mObdCallFlow.langId); 
      fprintf(lpVxmlFile, lTmpInvstr);
      fprintf(lpVxmlFile, "%s\n", "\n</prompt>");
      fprintf(lpVxmlFile, "%s\n", "</if>");
   }

   fprintf(lpVxmlFile, "%s\n", "</filled>");
//   fprintf(lpVxmlFile, "%s\n", "<block>");
//   fprintf(lpVxmlFile, "%s\n", "<assign name=\"option\" expr=\"feedback\"/>");
//   fprintf(lpVxmlFile, "%s\n", "<goto next=\"#SubmitResult\"/>");
//   fprintf(lpVxmlFile, "%s\n", "</block>");
   fprintf(lpVxmlFile, "%s\n", "</form>");
//   fprintf(lpVxmlFile, "%s\n", "<form id=\"SubmitResult\">"); 
//   fprintf(lpVxmlFile, "%s\n", "<block>");
//   fprintf(lpVxmlFile, "%s\n", "<log expr=\"'*** Logging results by invoking DB Client'\"/>");
//   fprintf(lpVxmlFile, "%s\n", "</block>");
//   fprintf(lpVxmlFile, "<subdialog name=\"sd\" src=\"/opt/ivr/obd//global/lib/obdSubmitResult.vxml\">\n<param name=\"AppName\" expr=\"session.connection.local.uri\"/>\n<param name=\"DestNum\" expr=\"session.connection.remote.uri\"/>\n<param name=\"ScheduleId\" expr=\"session.input.scheduleId\"/>\n<param name=\"Feedback\" expr=\"document.option\"/>");
//
//   fprintf(lpVxmlFile, "\n</subdialog>");
//   fprintf(lpVxmlFile, "\n</form>");
   fprintf(lpVxmlFile, "\n</vxml>");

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
//      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);
      lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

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
      fclose(lAudiofilePtr);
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
//      lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);
      lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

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
      fclose(lAudiofilePtr);
      return false;
   }

   lDbErr = gObdDbManager.Updatenewtypemast(mObdCallFlow, lUpdateDir);

   if(lDbErr != DB_NO_ERR)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateDtmfCallFlow(mObdCallFlow, lDbStatus);

      fclose(lpVxmlFile);

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Update Type Mast  Failed. Db Error Err:%d", lDbErr);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML05, lLogText);

      sprintf(lDirName , "rm -rf  %s/%s%d", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
      //   sprintf(lDirName , "rm -rf  %s", mAudioFileDir);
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


