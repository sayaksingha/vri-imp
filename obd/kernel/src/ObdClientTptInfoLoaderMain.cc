static const char *id = "@(#) $Id: ObdClientTptInfoLoaderMain.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// ObdClientInfoLoaderMain.cc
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
// Originated : Divya K                                  26-APR-2013
//----------------------------------------------------------------------
#include "ProcessLock.h"
#include "Timer.h"
#include "ObdClientTptInfoLoader.h"

Log               gLog;
CTrace            gTrace (TRACE_OBD_CLIENT_INFO_LDR_ENV);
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
   ProcessLock               lProcessLock;
   ObdClientTptInfoLoader    lObdClientInfoLoaderObj;
   UINT32                    lClientId;
   INT16                     lOpt;

   strcpy (gProcessName, basename (argv[0]));

   if(argc != 3)
   {
      printf("Usage    : <exce> <LoadType> <Operation>\n");
      printf("Operation: Add - 1 / Modify - 2 / Delete - 3\n");
      printf("0        - Load all client details\n");
      printf("ClientId - Load particular client details\n");
      printf("Trace: export %s=1\n", TRACE_OBD_CLIENT_INFO_LDR_ENV);
      exit(0);
   }

   lClientId = atoi(argv[1]);
   lOpt      = atoi(argv[2]);

   ObdUtil::LoadSignals();

   gTrace.SetTraceKey(TRACE_OBD_CLIENT_INFO_LDR_ENV);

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

   gLog.GenerateLog(GSYS01 , "Process Starting..");
   if( false == lObdClientInfoLoaderObj.Init() )
   {
      TERR( gTrace, printf("%s: Object Init() failed, Exiting..\n",
                gProcessName ); );
      exit(1);
   }

   if(0 > atoi(argv[1]))
      return (-1);

   printf ("%s:\33[32m Process Initialization Okay...\33[0m\n",
         gProcessName);

   gLog.GenerateLog(GSYS03 , "Process Initialization Okay");
 
   lObdClientInfoLoaderObj.LoadClientThrottleDet(lClientId, lOpt);

   gLog.GenerateLog(GSYS02 , "Process Shutting down");

   printf ("%s:\33[91m Shutting down...\33[0m\n",
         gProcessName);

   return 0;
}
