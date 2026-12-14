//----------------------------------------------------------------------
// NAME
// ObdClientPrMgr.cc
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

//-------------------------------------------------------------
// METHOD      : Constructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdClientPrMgr::ObdClientPrMgr()
{
}

//-------------------------------------------------------------
// METHOD      : Destructor
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdClientPrMgr::~ObdClientPrMgr()
{
}

//-------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientPrMgr::Init()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if(false == mObdConfigApi.Init(CONFIG_ALL))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdConfigApi Init failed.");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

  
   if(false == mObdQueApi.Init())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdQuegApi Init failed.");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == mResPool.Init())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Reserve Pool Init failed.");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == mSharePool.Init())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Shared Pool Init failed.");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == mObdChannelPool.Init(mObdConfigApi.mObdNumOfChannels))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdChannel Pool Init failed.");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return true;
}

//-------------------------------------------------------------
// METHOD      : ReadandProcessReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientPrMgr::ReadandProcessReq()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   BOOLEAN  lRetVal = true;

   memset(&mObdClientPrInfo, '\0', sizeof(ObdClientPrInfo));

   if(false == mObdQueApi.ReadPrReq(mObdClientPrInfo))
      return false;

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d CID:%d CAT:%d PR:%d Rcvd Req",
             mObdClientPrInfo.campId, mObdClientPrInfo.clientId, 
             mObdClientPrInfo.poolCategory, mObdClientPrInfo.priority);
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_CPRM01, lLogText);

   mObdClientPrInfo.age = mObdClientPrInfo.priority;
   ObdUtil::getCurrentTime(&mObdClientPrInfo.allocatedTime);

   switch(mObdClientPrInfo.poolCategory)
   {
      case OBD_QUOTA_RESERVED:
         {
            if( false == mResPool.AddToPool(mObdClientPrInfo))
            {
               TERR(gTrace, printf("%s: %s Add To ResvPool Failed\n",
                         gProcessName, lLogText););
               gLog.GenerateLog(OBD_CPRM02, lLogText);
               lRetVal = false;
            }
            else
            {
               T(gTrace, printf("%s: %s Added To ResvPool\n",
                         gProcessName, lLogText););
               gLog.GenerateLog(OBD_CPRM04, lLogText);
               lRetVal = true;
            }
         }
         break;
      case OBD_QUOTA_SHARED:
         {
            if( false == mSharePool.AddToPool(mObdClientPrInfo))
            {
               TERR(gTrace, printf("%s: %s Add To SharedPool Failed\n",
                         gProcessName, lLogText););
               gLog.GenerateLog(OBD_CPRM03, lLogText);
               lRetVal = false;
            }
            else
            {
               T(gTrace, printf("%s: %s Added To SharedPool\n",
                         gProcessName, lLogText););
               gLog.GenerateLog(OBD_CPRM05, lLogText);
               lRetVal = true;
            }
         }
         break;

      default: break;
   }

   if(lRetVal == false)
   {
      mObdClientPrInfo.channelId = 100;
      mObdClientPrInfo.errorCode = 1;

      if(false == mObdQueApi.SendPrRsp(mObdClientPrInfo, mObdClientPrInfo.campId))
         return false;

      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CMPID:%d CID:%d CAT:%d PR:%d CH:%d EC:%d[AddTpPool Failure] Success to Send Resp\n",
            mObdClientPrInfo.campId, mObdClientPrInfo.clientId,
            mObdClientPrInfo.poolCategory, mObdClientPrInfo.priority,
            mObdClientPrInfo.channelId, mObdClientPrInfo.errorCode);
      T(gTrace, 
            printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(OBD_CPRM06, lLogText);
   }
   return true;
}

//-------------------------------------------------------------
// METHOD      : GetReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientPrMgr::GetReq(ObdClientPrInfo& lObdClientPrInfo)
{
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   BOOLEAN            lProcFlag = false;

   memset(&lObdClientPrInfo, '\0', sizeof(ObdClientPrInfo));

   if(mResPool.GetFromPool(lObdClientPrInfo))
   {
      lProcFlag = true;
   }

   if(!lProcFlag)
   {
      if(mSharePool.GetFromPool(lObdClientPrInfo))
      {
         lProcFlag = true;
      }
   }

   if(lProcFlag)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d CID:%d CAT:%d PR:%d PF:%d",
            lObdClientPrInfo.campId, lObdClientPrInfo.clientId, 
            lObdClientPrInfo.poolCategory, lObdClientPrInfo.priority, lProcFlag);
      T(gTrace, printf("%s: %s Success to Get Req from Pool\n", gProcessName, lLogText););
   }
   return lProcFlag;
}

//-------------------------------------------------------------
// METHOD      : ProcessReq
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
BOOLEAN ObdClientPrMgr::ProcessReq(ObdClientPrInfo& rClientPrInfo)
{
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   //Added for Testing
   //Check For Free channel Available or Not
   if(false == mObdChannelPool.GetChannel())
   {
      TERR(gTrace, printf("%s: Channel not available.\n", gProcessName););
      return false;
   }
   else
   {
      T(gTrace, printf("%s: Channel allocated.\n", gProcessName););
   }
   rClientPrInfo.channelId = 100;
   rClientPrInfo.errorCode = 0;

   if(false == mObdQueApi.SendPrRsp(rClientPrInfo, rClientPrInfo.campId))
      return false;

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CMPID:%d CID:%d CAT:%d PR:%d CH:%d EC:%d Success to Send Resp\n",
         rClientPrInfo.campId, rClientPrInfo.clientId,
         rClientPrInfo.poolCategory, rClientPrInfo.priority,
         rClientPrInfo.channelId, rClientPrInfo.errorCode);
   T(gTrace, 
         printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(OBD_CPRM06, lLogText);

   return true;
}


