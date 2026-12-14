//----------------------------------------------------------------------
// NAME
// ObdClientPrMgrMain.cc 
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
// Originated: Divya K                        Date: 27-MAY-2013
//----------------------------------------------------------------------
#include "ObdClientPrMgr.h"

Log              gLog;
CTrace           gTrace (TRACE_OBD_CLI_PR_ENV);
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];
//HealthCheckApi   gHealthCheckObj;
ObdClientPrMgr   gClientPrMgrObj;

//-------------------------------------------------------------
// METHOD        : PrHandler 
// DESCRIPTION   : Thread
// PARAMETER     : NONE
// RETURN        : NONE
//-------------------------------------------------------------
void *PrHandler(void * Threadptr)
{
   ObdClientPrInfo    lObdClientPrInfo;

   while (true == ObdUtil::KeepRunning())
   {
      memset(&lObdClientPrInfo, '\0', sizeof(ObdClientPrInfo));

      if(true == gClientPrMgrObj.GetReq(lObdClientPrInfo))
      {
         gClientPrMgrObj.ProcessReq(lObdClientPrInfo);
      }
      else
         usleep(10);
   }
   pthread_exit(NULLPTR);
   return NULLPTR;
}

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
   
   if (argc != 2)
   {
      printf ("Usage %s <Instance> \n", gProcessName);
      printf ("Trace: export %s=1\n", TRACE_OBD_CLI_PR_ENV);
      return 1;
   }
   strcpy (gProcessName, basename(argv[0]));
   strcat (gProcessName, argv[1]);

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
   gLog.GenerateLog (GSYS01, "Process Startup");

   // Set Trace Key
   gTrace.SetTraceKey (TRACE_OBD_CLI_PR_ENV);

   if (false == gClientPrMgrObj.Init ())
      return 1;

   gLog.GenerateLog (GSYS03, "Process Initialization Okay");
   printf ("%s: \33[32mInitialization Okay...\33[0m\n", gProcessName);

   void* (*lpThreadPtr) (void *);
   pthread_t     clprthread_id;
   lpThreadPtr = PrHandler;
   int lRetVal = pthread_create(&clprthread_id, NULL, lpThreadPtr, NULL);

   if(lRetVal == -1)
   {
      TERR(gTrace, printf("%s: Failed to create thread. Exiting.....\n",gProcessName);)
      //gLog.GenerateLog(PRC12);

      return -1;
   }
    else
   {
      pthread_detach(clprthread_id);
   }

   while (ObdUtil::KeepRunning ())
   {
      if (ObdUtil::ReloadConfig ())
      {
         ObdUtil::ResetConfigFlag ();
      }

      if (true == gClientPrMgrObj.ReadandProcessReq())
      {
         //sleep(1);
      }
   }

   printf ("%s: \33[31mShutting down...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS02, "Process Shutting down");

   return 0;
}

