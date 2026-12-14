static const char *id = "@(#) $Id: ObdShmSharedPool.cc,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $";
//----------------------------------------------------------------------
// NAME              :  ObdShmReservedPool.cc
//
// COPYRIGHT         :  Tayana Software Solutions Ltd -- Copyright(C) 2006
//                      All rights reserved. No part of this computer program
//                      may be used or reproduced in any form by any
//                      means without prior written permission of
//                      Tayana Software Solutions Ltd
//
// DESCRIPTION       :  Element Pool in Shared Memory
//                      (Queue-Array Implementation)
//
// Originated :                                          04-JUNE-2013
//----------------------------------------------------------------------

#include "ObdShmSharedPool.h"

extern TEXT gProcessName[];

//----------------------------------------------------------------------
// METHOD NAME : ObdShmSharedPool 
// DESCRIPTION : Constructor
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
ObdShmSharedPool::ObdShmSharedPool()
{
}

//----------------------------------------------------------------------
// METHOD NAME : ObdShmSharedPool 
// DESCRIPTION : Destructor
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
ObdShmSharedPool::~ObdShmSharedPool()
{
}

//----------------------------------------------------------------------
// METHOD NAME : Init 
// DESCRIPTION : Initializer 
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
BOOLEAN ObdShmSharedPool::Init()
{
    TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
    ObdDbManager   lObdDbManager;

    if(false == ReadConfig())
    {
       snprintf(lLogText, MAX_LOG_TEXT_LEN, "ReadConfig failed");
       TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
       gLog.GenerateLog(GSYS04, lLogText);
       return false;
    }

    //if(false == mObdConfigApi.Init(CONFIG_OBD_SYSTEM))
    if(false == mObdConfigApi.Init(lObdDbManager, CONFIG_OBD_SYSTEM))
    {
       snprintf(lLogText, MAX_LOG_TEXT_LEN, "ConfigApi Init failed");
       TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
       gLog.GenerateLog(GSYS04, lLogText);
       return false;
    }

    if(SHP_NO_ERROR != mShPoolMgr.Init(mPoolShmKey, MAX_SHARED_POOL_SIZE, mShQShmKey, mObdConfigApi.mAgeFactor))
    {
       snprintf(lLogText, MAX_LOG_TEXT_LEN, "ShPoolMgr Init failed");
       TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
       gLog.GenerateLog(GSYS04, lLogText);
       return false;
    }

    return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ReadConfig 
// DESCRIPTION : 
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
BOOLEAN ObdShmSharedPool::ReadConfig()
{
   CfgRead lCfgRead (gProcessName);
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (lCfgRead.CfgInit (OBD_IPC_CFG) != true)
   {
      TERR (gTrace, printf ("%s: Could not open file %s\n",
               gProcessName, OBD_IPC_CFG););
      gLog.GenerateLog (GSYS09, OBD_IPC_CFG);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("SHM_SHARED_POOL_KEY", mPoolShmKey,
            MIN_SHM_KEY, MAX_SHM_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "SHM_SHARED_POOL_KEY", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: SHM_SHARED_POOL_KEY = %d\n",
               gProcessName, mPoolShmKey););
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("SHM_SHARED_QUE_MGMT_KEY", mShQShmKey,
            MIN_SHM_KEY, MAX_SHM_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "SHM_SHARED_QUE_MGMT_KEY", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: SHM_SHARED_QUE_MGMT_KEY = %d\n",
               gProcessName, mShQShmKey););
   }
   lCfgRead.CfgDeInit ();

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : AddToPool 
// DESCRIPTION : 
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
BOOLEAN ObdShmSharedPool::AddToPool(ObdClientPrInfo& lClientPrInfo)
{
   ShPoolReturnCode   SHPRC;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   SHPRC = mShPoolMgr.PushReq(lClientPrInfo);
   if(SHP_NO_ERROR != SHPRC)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Failed to Put Request into SHP Err:%d", SHPRC);
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d PR:%d AGE:%f CAT:%d",
            lClientPrInfo.campId, lClientPrInfo.clientId,
            lClientPrInfo.priority, lClientPrInfo.age, 
            lClientPrInfo.poolCategory);
   T(gTrace, printf("%s: %s SHPP Success\n", gProcessName, lLogText););
   //gLog.GenerateLog(, lLogText);
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : GetFromPool
// DESCRIPTION : 
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
BOOLEAN ObdShmSharedPool::GetFromPool(ObdClientPrInfo& lClientPrInfo)
{
   ShPoolReturnCode   SHPRC;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   SHPRC = mShPoolMgr.PopReq(lClientPrInfo);
   if(SHP_NO_ERROR != SHPRC)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "Failed to Get Request from SHP Err:%d", SHPRC);
      //T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      //gLog.GenerateLog(, lLogText);
      return false;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "CMPID:%d CID:%d PR:%d AGE:%f CAT:%d",
            lClientPrInfo.campId, lClientPrInfo.clientId,
            lClientPrInfo.priority, lClientPrInfo.age, 
            lClientPrInfo.poolCategory);
   T(gTrace, printf("%s: %s SHPG Success\n", gProcessName, lLogText););
   //gLog.GenerateLog(, lLogText);
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ShowSHPDet 
// DESCRIPTION : 
// PARAMETERS  : 
// RETURN      : 
//----------------------------------------------------------------------
BOOLEAN ObdShmSharedPool::ShowPoolContent()
{
   ShPoolReturnCode   SHPRC;

   SHPRC = mShPoolMgr.DisplayShPoolDetails();
   if(SHP_NO_ERROR != SHPRC)
      return false;

   return true;
}





