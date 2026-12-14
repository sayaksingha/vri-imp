// @(#) $Id: ObdRpcReqClient.c,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $
//-----------------------------------------------------------------------------
// NAME           : ObdRpcReqClient.c
//
// COPYRIGHT      : TSS -- Copyright (C) 2009 Tayana Software Solutions Pvt Ltd.,
//                  All rights reserved. No part of this computer program
//                  may be used or reproduced in any form by any
//                  means without prior written permission of
//                  Tayana Software Solutions Pvt Ltd.
//
// Originated  : Roopa A M                                     Date:25-JUN-2013
//-----------------------------------------------------------------------------
#include "ObdRpcReq.h"

#define TRACE_OBD_RPC_REQ_CLIENT_ENV     "TRACE_OBD_RPC_REQ_CLIENT"
#define MAX_NO_OF_CLNTS                  1000

Log            gLog;
CTrace         gTrace (TRACE_OBD_RPC_REQ_CLIENT_ENV);

key_t          gAlertQKey;
MsgQueue       gAlertQue;

ObdAlertMsg    gRawAlert;
ObdRpcAlertMsg    gAlertMsg;

BOOLEAN        gConnectionFlag=false;

BOOLEAN        Init ();
BOOLEAN        ReadConfigFromDb();
BOOLEAN        ReadConfig ();
BOOLEAN        ReloadConfig ();
BOOLEAN        CreateQueue ();
BOOLEAN        ReadAlertMsg ();

TEXT           gLogText[MAX_LOG_TEXT_LEN + 1] = "";
TEXT           gProcessName[MAX_PROCESS_NAME + 1] = "";

TEXT           *gServerIP = NULL;
TEXT           gClient[MAX_IP_LENGTH] = "";
TEXT           gAltClient[MAX_IP_LENGTH] = "";
UINT32         gPort = 0;
UINT32         gAltPort = 0;
UINT32         gSockPort = 0;
UINT32         gInstance = 0;
INT16          gRetryAttempts;
UINT32         gIpConRetryTime;

//-------------------------------------------------------------
// METHOD      : ReadConfig
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ReadConfig ()
{
	CfgRead     lCfgRead (gProcessName);

	if (lCfgRead.CfgInit ("ipc.cfg") != true)
	{
		snprintf (gLogText, MAX_LOG_TEXT_LEN, "Server: Could not open file %s", "ipc.cfg");
		TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
		gLog.GenerateLog (GSYS09, gLogText);
		return false;
	}

	if (lCfgRead.GetConfigNum ("MSG_ALERT_QUEUE_RCV", gAlertQKey, MSG_MIN, MSG_MAX) != CFG_OK)
	{
		snprintf (gLogText, MAX_LOG_TEXT_LEN,
				"Server: Parameter MSG_ALERT_QUEUE_RCV not found in file %s", "ipc.cfg");
		TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
		lCfgRead.CfgDeInit ();
		return false;
	}
	else
	{
		T (gTrace, printf ("%s: MSG_ALERT_QUEUE_RCV = %d\n", gProcessName, gAlertQKey););
	}

	lCfgRead.CfgDeInit ();

	if (false == lCfgRead.CfgInit(OBD_SYS_CFG))
	{
		snprintf(gLogText,MAX_LOG_TEXT_LEN, "Could not open file %s.", OBD_SYS_CFG);
		TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
		gLog.GenerateLog(GSYS09, gLogText);
		return false;
	}

	if (CFG_OK != lCfgRead.GetConfigNum("RPC_CONN_ATTEMPTS",
				gRetryAttempts,
				MIN_RPC_OBD_CONN_ATTEMPTS,
				MAX_RPC_OBD_CONN_ATTEMPTS
				))
	{
		snprintf(gLogText, MAX_LOG_TEXT_LEN, "RPC_CONN_ATTEMPTS parameter not found in %s file.",
				OBD_SYS_CFG);
		TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
		gLog.GenerateLog(GSYS11, gLogText);
		lCfgRead.CfgDeInit();
		return false;
	}
	else
	{
		T(gTrace, printf("%s: RPC_CONN_ATTEMPTS = %d\n", gProcessName, gRetryAttempts););
	}

	if (CFG_OK != lCfgRead.GetConfigNum("RPC_CONN_RETRY_TIME",
				gIpConRetryTime,
				MIN_RPC_OBD_CONN_RETRY_TIME,
				MAX_RPC_OBD_CONN_RETRY_TIME
				))
	{
		snprintf(gLogText, MAX_LOG_TEXT_LEN, "RPC_CONN_RETRY_TIME parameter not found in %s file.",
				OBD_SYS_CFG);
		TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
		gLog.GenerateLog(GSYS11, gLogText);
		lCfgRead.CfgDeInit();
		return false;
	}
	else
	{
      T(gTrace, printf("%s: RPC_CONN_RETRY_TIME = %d\n", gProcessName, gIpConRetryTime););
   }

   if (CFG_OK != lCfgRead.GetConfigStr ("RPC_REMOTE_IP", gClient, 1, 20))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "RPC_REMOTE_IP parameter not found in %s file.",
            OBD_SYS_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
      lCfgRead.CfgDeInit ();
      return false;
   }
   T (gTrace,
         printf ("%s: RPC_REMOTE_IP = %s\n", gProcessName, gClient););

   if (CFG_OK != lCfgRead.GetConfigNum("RPC_REMOTE_PORT", gPort, MIN_SERVER_PORT, MAX_SERVER_PORT))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "Configuration Error for RPC_REMOTE_PORT in %s file", 
            OBD_SYS_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
      return false;
   }
   else
   {
      T(gTrace, printf( "RPC_REMOTE_PORT: %d\n", gPort););
   }

   lCfgRead.CfgDeInit();
   return true;
}

//-------------------------------------------------------------
// METHOD      : ReloadConfig
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ReloadConfig ()
{
   CfgRead     lCfgRead (gProcessName);
   if (false == lCfgRead.CfgInit(OBD_SYS_CFG))
   {
      snprintf(gLogText,MAX_LOG_TEXT_LEN, "Could not open file %s.", OBD_SYS_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS09, gLogText);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigNum("RPC_CONN_ATTEMPTS",
            gRetryAttempts,
            MIN_RPC_OBD_CONN_ATTEMPTS,
            MAX_RPC_OBD_CONN_ATTEMPTS
            ))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "Configuration Error for RPC_CONN_ATTEMPTS in %s, retaining old    value %d.", OBD_SYS_CFG, gRetryAttempts);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
   }
   else
   {
      T(gTrace, printf( "RPC_CONN_ATTEMPTS: %d\n", gRetryAttempts););
   }

   if (CFG_OK != lCfgRead.GetConfigNum("RPC_CONN_RETRY_TIME",
            gIpConRetryTime,
            MIN_RPC_OBD_CONN_RETRY_TIME,
            MAX_RPC_OBD_CONN_RETRY_TIME
            ))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "Configuration Error for RPC_CONN_RETRY_TIME in %s, retaining old  value %d.", OBD_SYS_CFG, gIpConRetryTime);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
   }
   else
   {
      T(gTrace, printf( "RPC_CONN_RETRY_TIME: %d\n", gIpConRetryTime););
   }

   if (CFG_OK != lCfgRead.GetConfigStr ("RPC_REMOTE_IP",
            gClient, 1, 20))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "RPC_REMOTE_IP parameter not found in %s file.",
            OBD_SYS_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
      lCfgRead.CfgDeInit ();
      return false;
   }
   T (gTrace,
         printf ("%s: RPC_REMOTE_IP = %s\n", gProcessName, gClient););

   if (CFG_OK != lCfgRead.GetConfigNum("RPC_REMOTE_PORT", gPort, MIN_SERVER_PORT, MIN_SERVER_PORT))
   {
      snprintf(gLogText, MAX_LOG_TEXT_LEN, "Configuration Error for RPC_REMOTE_PORT in %s file",
            OBD_SYS_CFG);
      TERR(gTrace, printf("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog(GSYS11, gLogText);
      return false;
   }
   else
   {
      T(gTrace, printf( "RPC_REMOTE_PORT: %d\n", gPort););
   }

   lCfgRead.CfgDeInit();
   return true;
}

//-------------------------------------------------------------
// METHOD      : CreateQueue
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN CreateQueue ()
{
   msgQueueError lQueErr;

   lQueErr = gAlertQue.Create (gAlertQKey, 0666 | IPC_CREAT);
   if (lQueErr != Q_SUCCESS)
   {
      snprintf (gLogText, MAX_LOG_TEXT_LEN,
            "Server: Error Creating MSG_ALERT_QUEUE_RCV with Id:%d Error: %d", gAlertQKey, lQueErr);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
      gLog.GenerateLog (GSYS06, gLogText);
      return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD      : Init
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN Init ()
{
   if (false == ReadConfig ())
      return false;

   if (false == CreateQueue ())
      return false;

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadAlertMsg
// DESCRIPTION :
// PARAMETER   :
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ReadAlertMsg ()
{
   msgQueueError     lQueErr;
   INT16             lRawLen = sizeof(gRawAlert);
   UINT32		      lMsgType;

   memset(&gRawAlert,   '\0', sizeof(gRawAlert));
   memset(&gAlertMsg, '\0', sizeof(ObdAlertMsg));
   lMsgType = gInstance;

   lQueErr = gAlertQue.ReadMsg (&gRawAlert, lRawLen, 0, BLOCKING);

   if (lQueErr != Q_SUCCESS)
   {
      lRawLen = sizeof(gRawAlert);
      ObdUtil::HandleQueueReadError (lQueErr, gAlertQue);
      T(gTrace, printf("%s: Failed to Read Message from MSG_ALERT_QUEUE_RCV \n", gProcessName););
      return false;
   }

   T(gTrace, printf("%s: \33[33mSuccess to Read Message from MSG_ALERT_QUEUE_RCV\33[0m\n", 
            gProcessName););

   gAlertMsg.clientId   = gRawAlert.clientId;
   gAlertMsg.maxIndex   = gRawAlert.maxIndex;
   gAlertMsg.alert_evt  = gRawAlert.alert_evt;
   gAlertMsg.noti_type  = gRawAlert.noti_type;
   memcpy(gAlertMsg.param, gRawAlert.param, sizeof(gRawAlert.param));

   T(gTrace, printf("%s: CLIENT - Sending: RawAlert Msg Contents:\n", gProcessName););
   T(gTrace, printf("==============================================\n"););
   T(gTrace,printf("ClientId:%d MaxIndx:%d Evt:%d NotiType:%d\n", 
            gRawAlert.clientId, gRawAlert.maxIndex, gRawAlert.alert_evt, 
            gRawAlert.noti_type););
   for(int i = 0; i < gRawAlert.maxIndex; i++)
      printf("gRawAlert %s\n", gRawAlert.param[i]);
  for(int i = 0; i < gAlertMsg.maxIndex; i++)    
      printf("gAlertMsg %s\n", gAlertMsg.param[i].str);
   
   T(gTrace, printf("==============================================\n"););

   return true;
}

//-------------------------------------------------------------
// METHOD      : getClient
// DESCRIPTION :
// PARAMETER   :
// RETURN      : CLIENT
//-------------------------------------------------------------
CLIENT* getClient(TEXT *ip, BOOLEAN lFlag)
{
   CLIENT                      *client = NULL;
   INT16               			 lAttempt = 0;
   TEXT            	   		 *errStr= NULL;
   struct        sockaddr_in   sockAddr;
   static struct timeval       lTimeOut = { 1, 0 };
   int                         sockfd;

   do
   {
      memset((void *) &sockAddr,0, sizeof(sockAddr));
      sockAddr.sin_family        = AF_INET;
      sockAddr.sin_addr.s_addr   = inet_addr(ip);
      sockAddr.sin_port          = htons(gSockPort);
      sockfd                     = RPC_ANYSOCK;

      //client = clnttcp_create (&sockAddr, OBD_REQ, OBD_REQ_V1, &sockfd, 0, 0) ;
      client = clnt_create (gServerIP, OBD_REQ, OBD_REQ_V1, "tcp") ;
      if (client != NULL)
      {
         gConnectionFlag = true;
         snprintf (gLogText, MAX_LOG_TEXT_LEN, "Client Connected to Server:%s Port:%d", ip, gSockPort);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););

         if ( true == (*(client)->cl_ops->cl_control)(client, CLSET_TIMEOUT, (char *) &lTimeOut))
            TERR (gTrace, printf ("%s: Client control Success\n", gProcessName););

         return client;
      }

      errStr = clnt_spcreateerror(ip);
      snprintf (gLogText, MAX_LOG_TEXT_LEN,
            "Client Failed to connect to server:%s Port:%d Attempt:%d RspStr:%s",
            ip, gSockPort, ++lAttempt, errStr);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
      sleep(gIpConRetryTime);
   }while(lAttempt < gRetryAttempts && client == NULL && lFlag == true);

   gConnectionFlag = false;
   return client;
}

//-------------------------------------------------------------
// METHOD      : main
// DESCRIPTION :
// PARAMETER   :
// RETURN      : int
//-------------------------------------------------------------
int main (int argc, char *argv[])
{
   ProcessLock       lProcessLock;
   CLIENT            *client = NULL;
   int               *result;

   if (argc != 2)
   {
      printf ("Usage %s <Instance>\n", gProcessName);
      printf ("Trace: export %s=1\n", TRACE_OBD_RPC_REQ_CLIENT_ENV);
      return 1;
   }
   else
   {
      gInstance= atoi(argv[1]);
      sprintf(gProcessName, "%s_%s", basename(argv[0]), argv[1]);
   }

   ObdUtil::LoadSignals ();

   gLog.SetProcessName (gProcessName);
   printf ("%s: Starting...\n", gProcessName);

   if (true != gLog.Init ())
   {
      printf ("%s: Could not initialize log object. Exiting...\n", gProcessName);
      return 1;
   }

   gLog.GenerateLog (GSYS01);

   gTrace.SetTraceKey (TRACE_OBD_RPC_REQ_CLIENT_ENV);

   if (false == Init())
   {
      return 1;
   }

   gServerIP = gClient;
   gSockPort = gPort;
   if('\0' == gServerIP[0])
   {
      printf ("%s:\33[31m Ip for CID:%d not Configure. Exiting...\33[0m\n", gProcessName, atoi(argv[1]));
      return -1;
   }

   while(gConnectionFlag == false && ObdUtil::KeepRunning())
   {
      if((client = getClient(gServerIP, true)) != NULL)
      {
         printf ("%s:\33[32m Initialization Okay Active Server connected: %s Port:%d ...\33[0m\n",
               gProcessName, gServerIP, gSockPort);
         gLog.GenerateLog (GSYS03);
         gConnectionFlag = true;
      }
      else
      {
         snprintf (gLogText, MAX_LOG_TEXT_LEN, 
               "Client Failed to connect to %s Server with Port:%d", gServerIP, gSockPort);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););

         snprintf (gLogText, MAX_LOG_TEXT_LEN, 
               "Client Failed to connect to %s server with Port:%d", gServerIP, gSockPort);
         TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
         printf ("%s: Keep retrying...\n", gProcessName);
         gServerIP = gClient;
         gSockPort  = gPort;
      }
   }

   gLog.GenerateLog (GSYS03);

   while (ObdUtil::KeepRunning())
   {
      if (ObdUtil::ReloadConfig() )
      {
         ReloadConfig();
         ObdUtil::ResetConfigFlag();
      }

      if (ReadAlertMsg())
      {
         sleep(3);
         if(client != NULL)
            result = req_q_operation_1(&gAlertMsg, client);

         if (result == NULL)
         { 
            gConnectionFlag = false;
            snprintf (gLogText, MAX_LOG_TEXT_LEN, "Client Lost Connection to server:%s", gServerIP);
            TERR (gTrace, printf ("%s: %s\n", gProcessName, gLogText););
         }
         else
         {
            T(gTrace, printf("%s: Got Success Response from Server %d\n", gProcessName, *result););
         }
      }
   }  

   printf ("%s: Shutting down...\n", gProcessName);
   gLog.GenerateLog (GSYS02);
   return 0;
}

