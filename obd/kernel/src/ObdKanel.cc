//----------------------------------------------------------------------
// NAME
// ObdKanel.cc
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
// Originated: Rithesh B V                        Date: 11-SEP-2025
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

