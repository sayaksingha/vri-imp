static const char *id = "@(#) $Id: ObdPriorityInt.cc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $";
//----------------------------------------------------------------------
// NAME : ObdPriorityInt.cc
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION:
//
// Originated: Roopa A M                       Date: 28-MAY-2013
//----------------------------------------------------------------------
#include "ObdPriorityInt.h"

//----------------------------------------------------------------------
// METHOD      : ObdPriorityInt
// DESCRIPTION : Constructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdPriorityInt::ObdPriorityInt()
{
}

//----------------------------------------------------------------------
// METHOD      : ~ObdPriorityInt
// DESCRIPTION : Destructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdPriorityInt::~ObdPriorityInt()
{
}

//----------------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION : Initializer
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdPriorityInt::Init()
{
   if (false == ReadConfig())
      return false;

   if (false == CreateMsgQ())
      return false;

   return true;
}

//----------------------------------------------------------------------
// METHOD      : InitClientChannelInfo 
// DESCRIPTION : Initializer
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdPriorityInt::ReadConfig()
{
   CfgRead        lCfgRead("OBD_API");
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if(false == lCfgRead.CfgInit(OBD_IPC_CFG))
   {
      printf("%s: CfgRead object(%s) intialization failed...\n", gProcessName, OBD_IPC_CFG);
      gLog.GenerateLog(GSYS09,"OBD_IPC_CFG CfgRead object initializaton failed");
      return false;
   }

   if( CFG_OK !=  lCfgRead.GetConfigNum("MSG_CHANNEL_MGMT_REQ_Q", reqMsgQKey,
            OBD_MIN_MSG_Q_KEY, OBD_MAX_MSG_Q_KEY))
   {
      sprintf(lLogText, "Config read Err for MSG_CHANNEL_MGMT_REQ_Q in %s", OBD_IPC_CFG);
      printf(":%s:%s\n", lLogText, gProcessName);
      lCfgRead.CfgDeInit();
      return false;
   }
   else
   {
      T(gTrace,printf("%s: MSG_CHANNEL_MGMT_REQ_Q = %d \n", gProcessName,
               reqMsgQKey););
   }

   if( CFG_OK !=  lCfgRead.GetConfigNum("MSG_CHANNEL_MGMT_RSP_Q", rspMsgQKey,
            OBD_MIN_MSG_Q_KEY, OBD_MAX_MSG_Q_KEY))
   {
      sprintf(lLogText, "Config read Err for MSG_CHANNEL_MGMT_RSP_Q in %s", OBD_IPC_CFG);
      printf(":%s:%s\n", lLogText,gProcessName);
      lCfgRead.CfgDeInit();
      return false;
   }
   else
   {
      T(gTrace,printf("%s: MSG_CHANNEL_MGMT_RSP_Q = %d \n", gProcessName, rspMsgQKey););
   }

   lCfgRead.CfgDeInit();

   return true;
}

//----------------------------------------------------------------------
// METHOD      : CreateMsgQ 
// DESCRIPTION :             
// PARAMETER   : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdPriorityInt::CreateMsgQ()
{
   msgQueueError lQueErr;

   lQueErr = reqQ.Create (reqMsgQKey, IPC_CREAT | IPC_PERM);

   if(Q_SUCCESS != lQueErr)
   {
      ObdUtil::HandleQueueCreateError (lQueErr,  reqQ);
      printf("%s: Error creating MSG_CHANNEL_MGMT_REQ_Q queue key:%d\n",
            gProcessName, reqMsgQKey);
      return false;
   }

   lQueErr = rspQ.Create (rspMsgQKey, IPC_CREAT | IPC_PERM);

   if(Q_SUCCESS != lQueErr)
   {
      ObdUtil::HandleQueueCreateError (lQueErr,  rspQ);
      printf("%s: Error creating MSG_CHANNEL_MGMT_RSP_Q queue key:%d\n",
            gProcessName, rspMsgQKey);
      return false;
   }

   return true;
}

//------------------------------------------------------------------------------
// METHOD NAME : GetModuleId
// DESCRIPTION : Destructor
// PARAMETERS  : None
// RETURN      : None
//------------------------------------------------------------------------------
BOOLEAN ObdPriorityInt::RxResponse(const UINT16 lMsgType, ObdClientPrInfo & rRsp, modeOption & lMode)
{
   msgQueueError  lQErr;
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   INT16          lMsgLen = sizeof(ObdClientPrInfo);

   lMsgLen = sizeof(rRsp);
   lQErr = rspQ.ReadMsg((void*)& rRsp, lMsgLen, lMsgType, lMode);

   sprintf(lLogText,"CID:%d CMPID:%d CAT:%d Pr:%d TotalTCA:%d "
         "CahhlId:%d ErrorCode:%d" , rRsp.clientId, rRsp.campId, rRsp.poolCategory, 
         rRsp.priority, rRsp.totalchannelsAllocated, rRsp.channelId, rRsp.errorCode);

   if(Q_SUCCESS != lQErr)
   {
      //TERR(gTrace,printf("%s: %s Q Read Failed\n", gProcessName, lLogText););
      ObdUtil::HandleQueueReadError (lQErr, rspQ);
      return false;
   }

   //T(gTrace, printf("%s: %s Q Read Success\n", gProcessName, lLogText););

   return true;
}

//------------------------------------------------------------------------------
// METHOD NAME : GetModuleId
// DESCRIPTION : Destructor
// PARAMETERS  : None
// RETURN      : None
//------------------------------------------------------------------------------
BOOLEAN ObdPriorityInt::TxRequest(ObdClientPrInfo & lReq, long &lMsgType)
{
   msgQueueError      lQErr;
   INT16              lMsgLen = sizeof(lReq);

   lQErr = reqQ.WriteMsg((void*)& lReq, lMsgLen, lMsgType, NON_BLOCKING);

   if(lQErr != Q_SUCCESS)
   {
      ObdUtil::HandleQueueWriteError(lQErr, reqQ,(void*)& lReq, lMsgLen, lMsgType, NON_BLOCKING);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : ProcessChannMgmtReq
// DESCRIPTION : Reads from CLI PR Req Q and writes req to MSG_CHANNEL_MGMT_REQ_Q
// PARAMETER   : NONE
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
UINT8 ObdPriorityInt::ProcessChannMgmtReq(ObdClientTptInfo & rReq, UINT32& ScheduleId)
{
   long          lMsgType = 0;
   TEXT          lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   modeOption    lMode = BLOCKING;
   ObdClientPrInfo  rRsp;

   snprintf(lLogText, MAX_LOG_TEXT_LEN , "CMPID:%d CID:%d SID:%d TC:%d TCA:%d " 
         "QU:%d ReqP:%d CAT:%d Pr:%d BM:%d QF:%d", rReq.campId, 
         rReq.clientId, ScheduleId,rReq.totalChannels, rReq.totalchannelsAllocated, 
         rReq.totalQuotaUsed, rReq.requestPending, rReq.poolCategory, 
         rReq.priority, rReq.availableQuota, rReq.clientQuotaUpdateFlag);

   lMsgType = rReq.clientId;         

   memset(&rRsp, 0, sizeof(rRsp));
   rRsp.clientId               = rReq.clientId;
   rRsp.campId                 = rReq.campId;
   rRsp.scheduleId             = ScheduleId;
   rRsp.poolCategory           = rReq.poolCategory;
   rRsp.priority               = rReq.priority;
   rRsp.totalchannelsAllocated = rReq.totalchannelsAllocated;

   if(true == TxRequest (rRsp, lMsgType))      
   {
      T(gTrace, printf("%s: %s Sent Req to ChannelMgmt Q\n", 
               gProcessName, lLogText););

      if(true == RxResponse(rReq.campId, rRsp, lMode))
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN , "CMPID:%d CID:%d SID:%d TC:%d TCA:%d " 
               "CAT:%d Pr:%d BM:%d RspEC:%d", rReq.campId, rReq.clientId, 
               ScheduleId,rReq.totalChannels, rReq.totalchannelsAllocated, 
               rReq.poolCategory, rReq.priority, rReq.availableQuota, rRsp.errorCode);
         
         T(gTrace, printf("%s: %s Rcvd Rsp from ChannelMgmt\n", 
                  gProcessName, lLogText););
      }
      else
      {
         TERR(gTrace, printf("%s: %s Failed to Rcv Rsp from ChannelMgmt\n", 
                  gProcessName, lLogText););
         return false;
      }
   }
   else
   {
      TERR(gTrace, printf("%s: %s Failed to Send Req to ChannelMgmt Q\n", 
               gProcessName, lLogText););
      return false;
   }

   return rRsp.errorCode;
}

