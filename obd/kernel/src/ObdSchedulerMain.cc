static const char *id = "@(#) $Id: ObdSchedulerMain.cc,v 1.1.4.3 2016/04/12 21:59:54 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// ObdSchedulerMain.cc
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
// Originated : Roopa A M                                    23-APR-2013
//----------------------------------------------------------------------
#include "ProcessLock.h"
#include "Timer.h"
#include "ObdScheduler.h"

//----------------------------------------------------------------------
Log gLog;
CTrace gTrace (TRACE_OBD_SCHEDULER_ENV);
TEXT gProcessName[OBD_MAX_PROCESS_NAME + 1] = "";
//HealthCheckApi gHealthCheckObj;

pthread_mutex_t gDbMutex;

ObdScheduler gSchedulerObj;

TEXT           *gBaseName;
TEXT           *gTTSBaseName;

//----------------------------------------------------------------------
// METHOD      : main
// DESCRIPTION :  
// PARAMETER   : argc, argv[0] (used for process name)
// RETURN      : INT
//----------------------------------------------------------------------
int main (int argc, char *argv[])
{
   ObdCampaign lCampaign;
   ProcessLock lProcessLockObj;

   gBaseName = argv[0];
   gTTSBaseName = argv[0];
   strcpy (gProcessName, basename (argv[0]));
   printf
      ("//--------- Health Configuration ---------------------------------------//\n");
   printf (" File: health.cfg\n");
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_ALERT_THRESHOLD      = 3\n",
         OBD_SCHEDULER);
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_ERR_THRESHOLD        = 5\n",
         OBD_SCHEDULER);
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_PROCESS_MON_ERR_CODE = 1\n",
         OBD_SCHEDULER);

   printf (" File: ipc.cfg\n");
   printf( "HC_MODULE_%d_MSG_LEN = %lu\n", OBD_SCHEDULER, sizeof (ObdCampaign));
   printf ("MSG_HC_MODULE_%d_Q_RCV should be same as MSG_OBD_SCHEDULER_Q_RCV\n",
         OBD_SCHEDULER);
   printf
      ("//----------------- End ------------------------------------------------//\n");

   if (2 != argc)
   {
      printf ("Usage %s <Instance Number>\n", basename (argv[0]));
      printf ("Trace: export %s=1\n", TRACE_OBD_SCHEDULER_ENV);
      return 1;
   }

   strcat (gProcessName, basename (argv[1]));

   gLog.SetProcessName (gProcessName);
   printf ("%s:\33[32m Starting...\33[0m\n", gProcessName);

   if (true != gLog.Init ())
   {
      printf ("%s:\33[31m Log object Init Failed. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }

   ObdUtil::LoadSignals ();

   lProcessLockObj.SetProdProcName (OBD_NAME, gProcessName);
   if (LOCK_SUCCESS != lProcessLockObj.Lock ())
   {
      printf ("%s:\33[31m Process already running. Exiting...\33[0m\n", gProcessName);
      gLog.GenerateLog (GSYS16);
      return 1;
   }

   gLog.GenerateLog (GSYS01, "Process Starting...");

   gTrace.SetTraceKey (TRACE_OBD_SCHEDULER_ENV);

  /* if (true != gHealthCheckObj.Init (OBD_SCHEDULER))
   {
      gLog.GenerateLog (GSYS04, "Health Check Api Init Failed");
      printf ("%s: Health Check Api Init Failed. Exiting...\n", gProcessName);

      return 1;
   }*/

   pthread_mutex_init(&gDbMutex, NULL);

   if (true != gSchedulerObj.Init (argv[1]))
   {
      //gHealthCheckObj.WriteMsgToHealthCheck (HC_INIT_FAILURE, HC_CRITICAL);
      return 1;
   }

   printf ("%s:\33[32m Initialization Okay...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS03, "Process Initialization Okay");

   while (ObdUtil::KeepRunning ())
   {
      if (gSchedulerObj.GetCampaign (lCampaign))
      {
         gSchedulerObj.ScheduleCampaign (lCampaign);
      }
   }

   //gHealthCheckObj.WriteMsgToHealthCheck (HC_PROCESS_SHUTDOWN, HC_INFO);

   gLog.GenerateLog (GSYS02, "Process Shutting down");
   printf ("%s:\33[32m Shutting down...\33[0m\n", gProcessName);

   return 0;
}
