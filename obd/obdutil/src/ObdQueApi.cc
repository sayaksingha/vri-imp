static const char* id="@(#) $Id: ObdQueApi.cc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// ObdQueApi.cc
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
// Originated : Roopa A M                           DATE:24-APR-2013
//----------------------------------------------------------------------
#include "ObdQueApi.h"

//----------------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
ObdQueApi::ObdQueApi ()
{

}

//----------------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
ObdQueApi::~ObdQueApi ()
{

}

//----------------------------------------------------------------------
// METHOD      : Init
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::Init ()
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   // Read Configuration
   if (false == this->ReadConfig ())
   {
      strncpy (lLogText, "ReadConfig failed, Exiting ....", MAX_LOG_TEXT_LEN);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS04, lLogText);
      return false;
   }

   if (false == this->CreateQueues ())
   {
      strncpy (lLogText, "CreateQueue failed, Exiting ....",
            MAX_LOG_TEXT_LEN);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS04, lLogText);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : ReadConfig
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::ReadConfig ()
{
   CfgRead lCfgRead (gProcessName);
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   // Read message queue key values
   if (lCfgRead.CfgInit (OBD_IPC_CFG) != true)
   {
      TERR (gTrace, printf ("%s: Could not open file %s\n",
               gProcessName, OBD_IPC_CFG););
      gLog.GenerateLog (GSYS09, OBD_IPC_CFG);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_SCHEDULE_RSP_Q_RCV", mScheduleRspQKey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_SCHEDULE_RSP_Q_RCV", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_SCHEDULE_RSP_Q_RCV = %d\n",
               gProcessName, mScheduleRspQKey););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_CALL_ALERT_Q_RCV", mIvrCallQKey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_CALL_ALERT_Q_RCV", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_CALL_ALERT_Q_RCV = %d\n",
               gProcessName, mIvrCallQKey););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_CHANNEL_MGMT_REQ_Q", mClPrQKey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_CHANNEL_MGMT_REQ_Q", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_CHANNEL_MGMT_REQ_Q = %d\n",
               gProcessName, mClPrQKey););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_CHANNEL_MGMT_RSP_Q", mClPrRspQKey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_CHANNEL_MGMT_RSP_Q", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_CHANNEL_MGMT_RSP_Q = %d\n",
               gProcessName, mClPrRspQKey););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_ALERT_QUEUE_RCV", mAlertQKey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_ALERT_QUEUE_RCV", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_ALERT_QUEUE_RCV = %d\n",
               gProcessName, mAlertQKey););
   }


   if (CFG_OK != lCfgRead.GetConfigNum ("MSG_GGI_SM_FORMATTER_Q_RCV", mGgiFrmtrQkey,
            OBD_MIN_IPC_KEY, OBD_MAX_IPC_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "MSG_GGI_SM_FORMATTER_Q_RCV", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: MSG_GGI_SM_FORMATTER_Q_RCV = %d\n",
               gProcessName, mAlertQKey););
   }

   lCfgRead.CfgDeInit ();

   return true;
}

//----------------------------------------------------------------------
// METHOD      : CreateQueues
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::CreateQueues ()
{
   TEXT          lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   msgQueueError lQueErr;

   lQueErr = mSchduleRspQue.Create (mScheduleRspQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d", 
            "MSG_SCHEDULE_RSP_Q_RCV", mScheduleRspQKey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   lQueErr = mIvrCallQue.Create (mIvrCallQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d", 
            "MSG_CALL_ALERT_Q_RCV", mIvrCallQKey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   lQueErr = mClPrQue.Create (mClPrQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d", 
            "MSG_CHANNEL_MGMT_REQ_Q", mClPrQKey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   lQueErr = mClPrRspQue.Create (mClPrRspQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d", 
            "MSG_CHANNEL_MGMT_RSP_Q", mClPrRspQKey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   lQueErr = mAlertQue.Create (mAlertQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d",
            "MSG_ALERT_QUEUE_RCV", mAlertQKey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   lQueErr = mGgiFrmtrQue.Create (mGgiFrmtrQkey, IPC_CREAT | IPC_PERM);
   
   if (Q_SUCCESS != lQueErr)
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Error creating %s queue with QueKey:%d",
            "MSG_GGI_SM_FORMATTER_Q_RCV", mGgiFrmtrQkey);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

  return true;
}

//----------------------------------------------------------------------
// METHOD      : ReadShcdRsp
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::ReadSchdRsp (ScheduleRsp& rScheduleRsp, INT16 msgType)
{
   TEXT             lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16            lMsgLen = sizeof (ScheduleRsp);
   msgQueueError    lQueErr;

   memset (&rScheduleRsp, 0, sizeof (ScheduleRsp));

   lQueErr = mSchduleRspQue.ReadMsg ((void *) &rScheduleRsp, lMsgLen, msgType, BLOCKING);
   if (Q_SUCCESS != lQueErr)
   {
      if(false == ObdUtil::HandleQueueReadError (lQueErr, mSchduleRspQue))
      {
         TERR (gTrace, printf ("%s: %s Read from SchdRsp Q Failed\n",
                  gProcessName, lLogText););
         return false;
      }
   }

   T(gTrace, printf("%s: Queue Read Success Key:%d MsgType:%d\n", 
            gProcessName, mScheduleRspQKey, msgType););

   return true;
}

//----------------------------------------------------------------------
// METHOD      : WriteToIvr
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::WriteToIvr(KernelMsg & lKernelMsg)
{
   TEXT             lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16            lMsgLen = sizeof (lKernelMsg);
   msgQueueError    lQueErr;

   lQueErr = mIvrCallQue.WriteMsg ((void *) &lKernelMsg, lMsgLen, 1, BLOCKING);
   if (lQueErr != Q_SUCCESS)
   {
      lMsgLen = sizeof (lKernelMsg);
      if (false ==
            ObdUtil::HandleQueueWriteError (lQueErr, mIvrCallQue,
               &lKernelMsg, lMsgLen, 1, BLOCKING))
      {
         TERR (gTrace, printf ("%s: %s Write to IVR Call Queue Failed\n",
                  gProcessName, lLogText););
         return false;
      }
   }


   return true;
}

//----------------------------------------------------------------------
// METHOD      : ReadPrReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::ReadPrReq(ObdClientPrInfo& rClientPrInfo)
{
   INT16            msgType = 0;
   INT16            lMsgLen = sizeof (ObdClientPrInfo);
   msgQueueError    lQueErr;

   memset (&rClientPrInfo, 0, sizeof (ObdClientPrInfo));

   lQueErr = mClPrQue.ReadMsg ((void *) &rClientPrInfo, lMsgLen, msgType, BLOCKING);
   if (Q_SUCCESS != lQueErr)
   {
      return ObdUtil::HandleQueueReadError (lQueErr, mClPrQue);
   }

   //T(gTrace, printf("%s: Rcvd Req(Pr)\n", gProcessName););
   return true;
}

//----------------------------------------------------------------------
// METHOD      : SendPrRsp 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
BOOLEAN ObdQueApi::SendPrRsp(ObdClientPrInfo& rClientPrRsp, INT16 msgType)
{
   TEXT             lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16            lMsgLen = sizeof (ObdClientPrInfo);
   msgQueueError    lQueErr;

   lQueErr = mClPrRspQue.WriteMsg ((void *) &rClientPrRsp, lMsgLen, msgType, BLOCKING);
   if (lQueErr != Q_SUCCESS)
   {
      lMsgLen = sizeof (ObdClientPrInfo);
      if (false == ObdUtil::HandleQueueWriteError (lQueErr, mClPrRspQue,
               &rClientPrRsp, lMsgLen, 1, BLOCKING))
      {
         TERR (gTrace, printf ("%s: %s Failed to Send ClientPr Rsp\n",
                  gProcessName, lLogText););
         return false;
      }
   }

   return true;
}

//-------------------------------------------------------------
// METHOD
// NAME        : SendSmsAlert
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdQueApi::WriteToAlertQueue (ObdAlertMsg & lAlertMsg)
{
   TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16    lMsgLen = sizeof(lAlertMsg);
   msgQueueError lQueErr;

   lQueErr = mAlertQue.WriteMsg ((void*) &lAlertMsg, lMsgLen, 1, BLOCKING);

   if (lQueErr != Q_SUCCESS)
   {
      lMsgLen = sizeof(lAlertMsg);

      if (false ==
            ObdUtil::HandleQueueWriteError (lQueErr, mAlertQue,
               &lAlertMsg, lMsgLen, 1, BLOCKING))
      {
         TERR (gTrace, printf ("%s: %s Write to ALERT Q Failed\n",
                  gProcessName, lLogText););
         return false;
      }

      return false;
   }

   T (gTrace, printf ("%s: %s Write to ALERT Q Success\n",
            gProcessName, lLogText););

   return true;
}


//-------------------------------------------------------------
// METHOD
// NAME        : ReadFromAlertQueue
// DESCRIPTION :
// PARAMETER   : ObdAlertMsg
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdQueApi:: ReadFromAlertQueue (ObdAlertMsg & lAlertMsg)
{
   //TEXT     lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16    lMsgLen = sizeof(lAlertMsg);
   msgQueueError lQueErr;

   memset (&lAlertMsg, 0, sizeof (ObdAlertMsg));

   lQueErr = mAlertQue.ReadMsg ((void *) &lAlertMsg, lMsgLen, 0, BLOCKING);

   if (Q_SUCCESS != lQueErr)
   {
      return ObdUtil::HandleQueueReadError (lQueErr,  mAlertQue);
   }

   return true;
}


//-------------------------------------------------------------
// METHOD
// NAME        : WriteToGgi
// DESCRIPTION :
// PARAMETER   : 
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdQueApi::WriteToGgi (GgiGenMsg & lGgiGenMsg)
{
   TEXT            lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16           lMsgLen = sizeof(GgiGenMsg);
   msgQueueError   lQueErr;
   
   lQueErr = mGgiFrmtrQue.WriteMsg ((void*) &lGgiGenMsg, lMsgLen, 1, BLOCKING);

   if (lQueErr != Q_SUCCESS)
   {
      lMsgLen = sizeof(lGgiGenMsg);

      if (false == ObdUtil::HandleQueueWriteError (lQueErr, mGgiFrmtrQue,
               &lGgiGenMsg, lMsgLen, 1, BLOCKING))
      {
         TERR (gTrace, printf ("%s: %s Write to MsgGgiFrmtrQ Failed\n",
                  gProcessName, lLogText););
         return false;
      }
   }

   return true;
}

