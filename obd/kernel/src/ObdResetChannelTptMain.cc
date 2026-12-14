static const char *id = "@(#) $Id: ObdResetChannelTptMain.cc,v 1.1.4.3 2016/04/12 21:59:54 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// ObdResetChannelTptMain.cc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : Divya K                                  30-APR-2013
//----------------------------------------------------------------------
#include "ProcessLock.h"
#include "Timer.h"
#include "ObdThrottleMgr.h"
#include "ObdConfigApi.h"

Log               gLog;
CTrace            gTrace (TRACE_OBD_RESET_TPT_ENV);
TEXT              gProcessName[OBD_MAX_PROCESS_NAME + 1] = "";
//HealthCheckApi    gHealthCheckObj;

//----------------------------------------------------------------------
// METHOD      : main
// DESCRIPTION :
// PARAMETER   : argc, argv[0] (used for process name)
// RETURN      : INT
//----------------------------------------------------------------------
int main (int argc, char *argv[])
{
   ProcessLock          lProcessLock;
   ObdThrottleMgr       lObdThrottleMgr;
   ObdConfigApi         lObdConfigApi;

   strcpy (gProcessName, basename (argv[0]));

   if(argc > 1)
   {
      printf("Usage: <exce>\n");
      printf("Trace: %s=1\n", TRACE_OBD_RESET_TPT_ENV);
      exit(0);
   }


   ObdUtil::LoadSignals();

   gTrace.SetTraceKey(TRACE_OBD_RESET_TPT_ENV);

   printf("%s: Starting...\n", gProcessName);

   gLog.SetProcessName(gProcessName);

   if(false == gLog.Init())
   {
      TERR( gTrace, printf("%s: Log Init failed..\n", gProcessName););
      exit(1);
   }

   lProcessLock.SetProdProcName( OBD_NAME, gProcessName);

   if (LOCK_SUCCESS != lProcessLock.Lock())
   {
      printf ("%s:\33[31m Process already running. Exiting...\33[0m\n", gProcessName);
      return 1;
   }

   if( false == lObdConfigApi.Init() )
   {
      TERR( gTrace, printf("%s: Config Object Init() failed, Exiting..\n",
                gProcessName ); );
      exit(1);
   }

   if( false == lObdThrottleMgr.Init() )
   {
      TERR( gTrace, printf("%s: Tpt Object Init() failed, Exiting..\n",
                gProcessName ); );
      exit(1);
   }

   printf ("%s:\33[32m Process Initialization Okay...\33[0m\n",
         gProcessName);

   gLog.GenerateLog(GSYS03 , "Process Initialization Okay");

   while(ObdUtil::KeepRunning())
   {
      if (ObdUtil::ReloadConfig ())
      {
         gLog.ReloadConfig ();
         lObdConfigApi.ReloadConfig();

         ObdUtil::ResetConfigFlag ();
      }

      lObdThrottleMgr.RefreshTpt();

      sleep(lObdConfigApi.mChannelRefereshInterval);
   }

   gLog.GenerateLog(GSYS02 , "Process Shutting down");

   printf ("%s:\33[91m Shutting down...\33[0m\n",
         gProcessName);

   return 0;
}
