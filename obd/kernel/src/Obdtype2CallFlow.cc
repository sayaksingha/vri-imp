static const char *id = "@(#) $Id: Obdtype2CallFlow.cc,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// Obdtype2CallFlow.cc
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
#include "Obdtype2CallFlow.h"
extern Log              gLog;
extern TEXT        gLogText[MAX_LOG_TEXT_LEN];
//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype2CallFlow::Obdtype2CallFlow()
{
}

//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
Obdtype2CallFlow::~Obdtype2CallFlow()
{
}
/*
//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Obdtype2CallFlow::Init()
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
BOOLEAN Obdtype2CallFlow::Init()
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
BOOLEAN Obdtype2CallFlow::ReadConfig()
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

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config VXML_DELIEVER_DIR: %s" ,mAudioFileDir);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   if (CFG_OK != lCfgRead.GetConfigStr("IVR_GLOBAL_LIB_PATH",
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
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

   if (CFG_OK != lCfgRead.GetConfigStr("TYPE_2_APP_PREFIX",
            mAppPrifix,
            IVR_MIN_APP_NAME_LEN,
            IVR_MAX_APP_NAME_LEN) )
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config read failed for TYPE_2_APP_PREFIX");
      TERR(gTrace, printf("%s:%s", gProcessName, lLogText);)
         gLog.GenerateLog(OBD_VXML02, lLogText);
      lCfgRead.CfgDeInit();
      return false;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN, " Config TYPE_2_APP_PREFIX : %s" ,mAppPrifix);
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
BOOLEAN Obdtype2CallFlow::ReadRequest()
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes        lDbErr;
   INT16               lStatus  = 0;
   EnumObdCampStatus   lCampStatus;
   INT32               lType = 3;
   TEXT                lTableName[MAX_LOG_TEXT_LEN] = "OBD_QL_TYPE2_MAST";

   memset(&mObdCallFlow, 0, sizeof(ObdCallFlow));

   lDbErr = gObdDbManager.FetchObdCallFlow(mObdCallFlow);
   //Fetch Request from Db
   if(lDbErr != DB_NO_ERR)
   {
      if(lDbErr == DB_NO_RECORD_FOUND_ERR)
      {
         //1. Db Api to check if any campaign with application id of status 2
         //2. YES - Update the Campstatus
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
   lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lStatus);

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
BOOLEAN Obdtype2CallFlow::ProcessRequest()
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes        lDbErr = DB_NO_ERR;
   INT16               lStatus  = 0;
   EnumObdCampStatus   lCampStatus;
   INT32               lType = 3;

   mTotalCount = 0;
   memset(&mTempCallFlow, 0, sizeof(mTempCallFlow));
   memset(&mObdCallFlowParams, 0, sizeof(mObdCallFlowParams));

   gObdDbManager.FetchObdCallFlowDet(mObdCallFlow, mObdCallFlowParams, mTotalCount);

   if(false == writetovxmlFile())
   {

      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Write to Vxml File Failed");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_VXML07, lLogText);
      return false;
   }

   lStatus = 2;
   lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lStatus);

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
BOOLEAN Obdtype2CallFlow::writetovxmlFile()
{
   // INT16          lCount = 0;
   INT16          lDbStatus  = 0;
   INT16          lPromptCount = 0;
   INT16          lParamCount = 0;

   UINT32         lCount = 0;

   TEXT           lUpdateDir[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT           lFileName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lDirName[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lMoveFile[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           ltempBuff[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lCcxmlFile[OBD_MAX_AUDIO_FILE_LEN];
   TEXT           lCcxmlFilepath[IVR_MAX_XML_FILE_LEN];


   FILE *         lpVxmlFile;
   FILE*          lAudiofilePtr = NULL;
   DbErrorCodes   lDbErr;
   //int lRetValue = 0;

   memset(&lDirName, 0, sizeof(lDirName));
   sprintf(lDirName , "mkdir -p %s/%s%d/xml\n", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);

   if(-1 == system(lDirName))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Directory Created : %s" , lDirName);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   }

   memset(&lDirName, 0, sizeof(lDirName));
   sprintf(lDirName , "mkdir -p %s/%s%d/audio", mAudioFileDir, mAppPrifix, mObdCallFlow.appId);
   //   lRetValue = system(lDirName);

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
      lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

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

   for(lCount = 0; lCount <= mTotalCount - 1; lCount++)
   {
      TEXT           lAudioFile[OBD_MAX_AUDIO_FILE_LEN];   

      if(mObdCallFlowParams[lCount].promptype == 0)
      {
         fprintf(lpVxmlFile, "%s\n","<block>");
         fprintf(lpVxmlFile, "%s\n","<prompt>");

         TEXT lSourcePath[OBD_MAX_AUDIO_FILE_LEN];
         //sprintf(lSourcePath,"<audio source=\"'%s'\"/>", mObdCallFlowParams[lCount].audioFilePath); 
         sprintf(lSourcePath,"<audio expr=\"session.application.path+'/audio/%d.wav'\"/>", mObdCallFlowParams[lCount].seqnum); 
         fprintf(lpVxmlFile, "%s\n",lSourcePath);

         fprintf(lpVxmlFile, "%s\n","</prompt>");
         fprintf(lpVxmlFile, "%s\n","</block>");

         sprintf(lAudioFile, "%s/%s%d/audio/%d.wav", mAudioFileDir, mAppPrifix, mObdCallFlow.appId, mObdCallFlowParams[lCount].seqnum);

         sprintf(lMoveFile,"cp '%s' '%s'", mObdCallFlowParams[lCount].audioFilePath, lAudioFile);   
         // lRetValue = system(lMoveFile);
         if(-1 == system(lMoveFile))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Moved File: %s" , lAudioFile);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         }

         lAudiofilePtr = fopen(mObdCallFlowParams[lCount].audioFilePath, "rb");

         if(lAudiofilePtr == NULL)
         {
            lDbStatus = 3;
            lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

            fclose(lpVxmlFile);

            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Invalid Audio File %s", mObdCallFlowParams[lCount].audioFilePath);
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
         lPromptCount++;
         fclose(lAudiofilePtr);
      }
      else
      {
         sprintf(ltempBuff,"<subdialog name=\"Speak%d\" src=\"%s/IvrSpeakVariable.vxml\" >", mObdCallFlowParams[lCount].seqnum, mLibFileDir);

         fprintf(lpVxmlFile, "%s\n",ltempBuff);

         memset(&ltempBuff, 0 , sizeof(ltempBuff));

         TEXT           lType[50];
         TEXT           lStatus[50];
         TEXT           ltempTextVal[20];  

         sprintf(ltempBuff, "<param name=\"Data\"  expr=\"session.input.tssvar%s\" />", mObdCallFlowParams[lCount].audioFilePath);
         fprintf(lpVxmlFile, "%s\n",ltempBuff);
         memset(&ltempBuff, 0 , sizeof(ltempBuff));
         sprintf(ltempBuff, "<param name=\"Language\"  expr=\"'%d'\" />", mObdCallFlow.langId);
         fprintf(lpVxmlFile, "%s\n",ltempBuff);

         strcpy(ltempTextVal, mObdCallFlowParams[lCount].paramFormate);

         lDbErr = gObdDbManager.FetchObdLangDet(ltempTextVal, lType, lStatus);

         if(lDbErr != DB_NO_ERR)
         {
            lDbStatus = 3;
            lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

            fclose(lpVxmlFile);

            snprintf(lLogText, MAX_LOG_TEXT_LEN, "Select language details Failed. Db Error Err:%d", lDbErr);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_VXML04, lLogText);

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

         memset(&ltempBuff, 0 , sizeof(ltempBuff));
         sprintf(ltempBuff, "<param name=\"Type\"  expr=\"'%s'\" />", lType);
         fprintf(lpVxmlFile, "%s\n",ltempBuff);
         memset(&ltempBuff, 0 , sizeof(ltempBuff));
         sprintf(ltempBuff, "<param name=\"Format\"  expr=\"'%s'\" />", lStatus);
         fprintf(lpVxmlFile, "%s\n",ltempBuff);
         memset(&ltempBuff, 0 , sizeof(ltempBuff));
         fprintf(lpVxmlFile, "%s\n","</subdialog>");
         lPromptCount++;
         lParamCount++;
      }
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
     // lDbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);
      lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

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
//      DbErr = gObdDbManager.UpdateObdType1(mObdCallFlow, lDbStatus);
      lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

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

   lDbErr = gObdDbManager.Updatetypemast(mObdCallFlow, lUpdateDir, lPromptCount, lParamCount);

   if(lDbErr != DB_NO_ERR)
   {
      lDbStatus = 3;
      lDbErr = gObdDbManager.UpdateObdCallFlow(mObdCallFlow, lDbStatus);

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


