static const char* id="@(#) $Id: ObdClientAlrtMgrMain.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//--------------------------------------------------------------
//  NAME  ObdClientAlrtMgrMain.cc
//
// COPYRIGHT
// BITL -- Copyright (C) 2001 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
// Originated : Roopa A M                Dated : 01-JUL-2013  
//-------------------------------------------------------------
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <libgen.h>
#include <sched.h>
#include "ProcessLock.h"
#include "ObdClientAlrtMgr.h"

Log        gLog;
ConfigInfo gConfig;
CTrace     gTrace("TRACE_OBD_CLIENT_ALERT_MGR");

TEXT  gLogText[MAX_LOG_TEXT_LEN + 1];
TEXT  gProcessName[MAX_PROCESS_NAME + 1];

//HealthCheckApi    gHealthCheckObj;

//--------------------------------------------------
//--------------------------------------------------
int main(int argc, char* argv[])
{
   ProcessLock       lProcessLock;
   ObdClientInfo     lClientInfo;
   ObdClientAlrtMgr  lObdAlrtMgr;

   strcpy (gProcessName, basename(argv[0]));

   printf
      ("//--------- Health Configuration ---------------------------------------//\n");
   printf (" File: health.cfg\n");
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_ALERT_THRESHOLD      = 3\n",
         OBD_ALERT_MGR);
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_ERR_THRESHOLD        = 5\n",
         OBD_ALERT_MGR);
   printf ("HC_MODULE_%d_HEARTBEAT_FAILURE_PROCESS_MON_ERR_CODE = 1\n",
         OBD_ALERT_MGR);
   printf
      ("//----------------- End ------------------------------------------------//\n");

   if (2 != argc)
   {
      printf ("Usage %s <Instance Number>\n", basename (argv[0]));
      printf ("Trace: export %s=1\n", TRACE_OBD_CLIENT_ALERT_MGR);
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

   lProcessLock.SetProdProcName(OBD_NAME, gProcessName);  
   if (LOCK_SUCCESS != lProcessLock.Lock ())
   {
      printf ("%s:\33[31m Process already running. Exiting...\33[0m\n", gProcessName);
      gLog.GenerateLog (GSYS16);
      return 1;
   }

   gLog.GenerateLog(GSYS01, "Process Startup");

   gTrace.SetTraceKey (TRACE_OBD_CLIENT_ALERT_MGR);

   /*if (true != gHealthCheckObj.Init (OBD_ALERT_MGR))
   {
      gLog.GenerateLog (GSYS04, "Health Check Api Init Failed");
      printf ("%s:\33[31m Health Check Init Failed. Exiting...\33[0m\n",  gProcessName);

      return 1;
   }*/

   if (lObdAlrtMgr.Init() == false)
   {
      TERR(gTrace, printf("%s: ObdAlrtMgr Init Failed. Exiting...\n", gProcessName););
      exit(1);
   }

   printf ("%s:\33[32m Initialization Okay...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS03, "Process Initialization Okay");

   while (ObdUtil::KeepRunning ())
   {
      if (true == ObdUtil::ReloadConfig())
      {
         lObdAlrtMgr.DeInit();

         if (lObdAlrtMgr.Init() == false)
         {
            TERR( gTrace, printf("%s: CLIENT ALERT MANAGER Init Failed ReloadConfig\n", gProcessName););
            break;
         }

         ObdUtil::ResetConfigFlag();
      }

      lObdAlrtMgr.FetchInfo(lClientInfo);
   }

   gLog.GenerateLog (GSYS02, "Process Shutting down");
   printf ("%s:\33[32m Shutting down...\33[0m\n", gProcessName);

   return 0;
}
