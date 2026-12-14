static const char *id = "@(#) $Id: ObdCallFlowMain.cc,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// Obdtype3CallFlowMain.cc 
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
// Originated: Vijay M                                Date: 13-JUNE-2013
//----------------------------------------------------------------------
#include "Obdtype1CallFlow.h"
#include "Obdtype2CallFlow.h"
#include "Obdtype3CallFlow.h"
 #include "ObdConfigApi.h"
#include "Obdtype4CallFlow.h"

Log              gLog;
CTrace           gTrace (TRACE_OBD_VXML_CALLFLOW_ENV);
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];
//HealthCheckApi   gHealthCheckObj;
unsigned int     gReferenceNum;
ObdDbManager     gObdDbManager;

//-------------------------------------------------------------
// METHOD      :
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//-------------------------------------------------------------
int main(int argc, char **argv)
{
   //KernelMsg        lKernelMsg;
   ProcessLock      lProcessLock;
   Obdtype1CallFlow  lObdtype1CallFlowObj;
   Obdtype2CallFlow  lObdtype2CallFlowObj;
   Obdtype3CallFlow  lObdtype3CallFlowObj;
   Obdtype4CallFlow  lObdtype4CallFlowObj;
   BOOLEAN           lNewFlowFound = false;
   ObdConfigApi         lObdConfigApi;

   if (argc < 2)
   {
      printf ("Usage %s <Instance> \n", gProcessName);
      printf ("Trace: export %s=1\n", TRACE_OBD_VXML_CALLFLOW_ENV);
      return 1;
   }
   else
   {
      strcpy (gProcessName, basename(argv[0]));
      strcat (gProcessName, argv[1]);
   }

   IvrUtil::LoadSignals ();

   gLog.SetProcessName (gProcessName);
   printf ("%s: Starting...\n", gProcessName);

   // Initialize log object
   if (true != gLog.Init ())
   {
      printf ("%s: \33[31mCould not initialize log object. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }

   lProcessLock.SetProdProcName (IVR_NAME, gProcessName);
   if (LOCK_SUCCESS != lProcessLock.Lock ())
   {
      gLog.GenerateLog (GSYS16);
      printf ("%s: \33[31mProcess already running. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }
   // Startup log
   gLog.GenerateLog (GSYS01, "Process Startup");

   // Set Trace Key
   gTrace.SetTraceKey (TRACE_OBD_VXML_CALLFLOW_ENV);

    if(false == lObdConfigApi.Init(gObdDbManager, CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
 {
    sprintf(gLogText, "ConfigApi Initialization failed.");
    T(gTrace, printf("%s: %s\n", gProcessName, gLogText););
    gLog.GenerateLog(GSYS04, gLogText);
    return false;
 }
 //  if(DB_NO_ERR != gObdDbManager.Init())
 //  {
   //   sprintf(gLogText, "DataBase Initialization failed.");
     // T(gTrace, printf("%s: %s\n", gProcessName, gLogText););
  //    gLog.GenerateLog(OBD_VXML02, gLogText);
  //    return 1;
  // }
   //Initialise OBD Type1 Object
   if (false == lObdtype1CallFlowObj.Init ())
      return 1;

   //Initialise OBD Type2 Object
   if (false == lObdtype2CallFlowObj.Init ())
      return 1;

   //Initialise OBD Type3 Object
   if (false == lObdtype3CallFlowObj.Init ())
      return 1;

   //Initialise OBD Type4 Object
   if (false == lObdtype4CallFlowObj.Init ())
      return 1;

   gLog.GenerateLog (GSYS03, "Process Initialization Okay");
   printf ("%s: \33[32mInitialization Okay...\33[0m\n", gProcessName);

   while (IvrUtil::KeepRunning ())
   {
      if (IvrUtil::ReloadConfig ())
      {
         IvrUtil::ResetConfigFlag ();
      }
      lNewFlowFound = false;

      if (true == lObdtype1CallFlowObj.ReadRequest ())
      {
         lObdtype1CallFlowObj.ProcessRequest();
         lNewFlowFound = true;
      }

      if (true == lObdtype2CallFlowObj.ReadRequest ())
      {
         lObdtype2CallFlowObj.ProcessRequest();
         lNewFlowFound = true;
      }
      if (true == lObdtype3CallFlowObj.ReadRequest ())
      {
         lObdtype3CallFlowObj.ProcessRequest();
         lNewFlowFound = true;
      }

      if (true == lObdtype4CallFlowObj.ReadRequest ())
      {
         lObdtype4CallFlowObj.ProcessRequest();
         lNewFlowFound = true;
      }

      if(!lNewFlowFound)
         sleep(2);
   }

   printf ("%s: \33[31mShutting down...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS02, "Process Shutting down");

   return 0;
}

