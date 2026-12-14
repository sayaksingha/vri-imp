//----------------------------------------------------------------------
// NAME
// ObdSchdlRespHandlerMain.cc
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
// Originated: Keerthini AB                                Date: 07-JUN-2013
//----------------------------------------------------------------------
#include "ObdSchdlRespHandler.h"

Log              gLog;
CTrace           gTrace (TRACE_OBD_SCHDL_RESP_ENV);
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
//HealthCheckApi   gHealthCheckObj;
//-------------------------------------------------------------
// METHOD      : Main
// DESCRIPTION :
// PARAMETER   : argc, argv[0] (used for process name)
// RETURN      : INT
//-------------------------------------------------------------
int main(int argc, char **argv)
{
   ProcessLock                 lProcessLock;
   ObdSchdlRespHandler         lObdSchdlRespHandlerObj;
   ObdDbManager   lObdDbManager;
  ObdConfigApi       mObdCfgApi;
  TEXT           lLogText[MAX_LOG_TEXT_LEN];

   strcpy(gProcessName, basename(argv[0]));

   if (argc != 2)
   {
      printf("Usage %s <Instance> \n", gProcessName);
      printf("export TRACE_OBD_SCHDL_RESP=1\n");
      exit(1);
   }
   else
   {
      strcat(gProcessName, argv[1]);
   }
   
   ObdUtil::LoadSignals ();

   gLog.SetProcessName (gProcessName);
   printf ("%s: Starting...\n", gProcessName);

   // Initialize log object
   if (true != gLog.Init ())
   {
      printf ("%s: \33[31mCould not initialize log object. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }

   lProcessLock.SetProdProcName (OBD_NAME, gProcessName);
   if (LOCK_SUCCESS != lProcessLock.Lock ())
   {
      gLog.GenerateLog (GSYS16);
      printf ("%s: \33[31mProcess already running. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }
   // Startup log
   gLog.GenerateLog (GSYS01, "Process Starting..");

   // Set Trace Key
   gTrace.SetTraceKey (TRACE_OBD_SCHDL_RESP_ENV);

   if (false == lObdSchdlRespHandlerObj.Init ())
   {
      gLog.GenerateLog(GSYS04);
      return false;
   }



   gLog.GenerateLog (GSYS03, "Process Initialization Okay");
   printf ("%s: \33[32mInitialization Okay...\33[0m\n", gProcessName);

   while (ObdUtil::KeepRunning ())
   {
      if (ObdUtil::ReloadConfig ())
      {   

         lObdSchdlRespHandlerObj.DeInit();
         if (lObdSchdlRespHandlerObj.Init () == false)
         {
            TERR( gTrace, printf("%s: ReSchedule  MANAGER Init Failed ReloadConfig\n", gProcessName););
            break;
         }
         ObdUtil::ResetConfigFlag ();
      }

      if (true == lObdSchdlRespHandlerObj.ReadResponse ())
      {
         lObdSchdlRespHandlerObj.ProcessResponse();
      }
   }

//   lObdSchdlRespHandlerObj.DeInit();
   printf ("%s: \33[31mShutting down...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS02, "Process Shutting down");
   return 0;
}

