static const char* id="@(#) $Id: ObdAlertMsgHdlrMain.cc,v 1.1.4.2 2016/04/12 21:59:52 shijuc Exp $";
//--------------------------------------------------------------
//    NAME
//  ObdAlertMsgHdlrMain.cc
//
// COPYRIGHT
// BITL -- Copyright (C) 2001 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
// Originated : Prajwal S                   Dated :18-NOV-2013
//-------------------------------------------------------------
#include "ObdAlertMsgHdlr.h"

Log        gLog;
CTrace     gTrace(TRACE_OBD_ALERT_MSG_HDLR_ENV);
TEXT       gLogText[MAX_LOG_TEXT_LEN + 1];
TEXT       gProcessName[MAX_PROCESS_NAME + 1];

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
   ObdAlertMsgHdlr      lObdAlertMsgHdlrObj;

   strcpy (gProcessName, basename (argv[0]));

   if (argc != 2)
   {
      printf("Usage %s <Instance> \n", gProcessName);
      printf("export %s=1 \n", TRACE_OBD_ALERT_MSG_HDLR_ENV);
   return 1;
   }

    strcat (gProcessName, basename (argv[1]));



   gLog.SetProcessName (gProcessName);

   if (true != gLog.Init ())
   {
      printf ("%s: \33[31mCould not initialize log object. Exiting...\33[0m\n",
            gProcessName);
      return 1;
   }
   ObdUtil::LoadSignals ();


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
   gTrace.SetTraceKey (TRACE_OBD_ALERT_MSG_HDLR_ENV);

   if (false == lObdAlertMsgHdlrObj.Init ())
   {

      TERR(gTrace, printf("%s: ObdAlrtMgr Init Failed. Exiting...\n", gProcessName););
  //    gLog.GenerateLog(GSYS04);
       exit(1);
   }


   while (ObdUtil::KeepRunning ())
   {

      if (true == ObdUtil::ReloadConfig())
      {
         lObdAlertMsgHdlrObj.DeInit();
         if(lObdAlertMsgHdlrObj.Init() == false)
         {
            TERR( gTrace, printf("%s:  ALERT MANAGER Init Failed ReloadConfig\n", gProcessName););
            break;
         }

         ObdUtil::ResetConfigFlag();  
      }
      
      lObdAlertMsgHdlrObj.LoadClientAlertInfo ();
      
      if (true == lObdAlertMsgHdlrObj.ReadRequest())
      {
         lObdAlertMsgHdlrObj.LoadClientAlertInfo ();
         lObdAlertMsgHdlrObj.ProcessRequest();
      }

   }
   printf ("%s: \33[31mShutting down...\33[0m\n", gProcessName);
   gLog.GenerateLog (GSYS02, "Process Shutting down");
   return 0;
}




