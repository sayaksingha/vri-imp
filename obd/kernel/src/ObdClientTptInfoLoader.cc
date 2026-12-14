static const char *id = "@(#) $Id: ObdClientTptInfoLoader.cc,v 1.1.4.3 2016/04/12 21:59:53 shijuc Exp $";
//----------------------------------------------------------------------
// NAME : ObdClientTptInfoLoader.cc
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION:

// Originated: Divya K                         Date: 25-APR-2013
//----------------------------------------------------------------------
#include "ObdClientTptInfoLoader.h"
//----------------------------------------------------------------------
// METHOD      : GetVersion
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
const char* ObdClientTptInfoLoader::GetVersion()
{
   return id;
}

//----------------------------------------------------------------------
// METHOD      : ObdClientTptInfoLoader
// DESCRIPTION : Constructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdClientTptInfoLoader::ObdClientTptInfoLoader()
{
}

//----------------------------------------------------------------------
// METHOD      : ObdClientTptInfoLoader
// DESCRIPTION : Destructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdClientTptInfoLoader::~ObdClientTptInfoLoader()
{
//   mObdDbManager.Disconnect();
}

//----------------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION : Initializer
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdClientTptInfoLoader::Init()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if(false == mObdConfigApi.Init(mObdDbManager, CONFIG_OBD_SYSTEM|CONFIG_OBD_APPL))
   {
      sprintf(lLogText, "ConfigApi Initialization failed.");
      T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }
   /*  if(DB_NO_ERR != mObdDbManager.Init(1))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Db Init Failed..");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }
*/
   if(false == mObdThrottleMgr.Init())
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ChannelTpt Init Failed..");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : LoadClientThrottleDet 
// DESCRIPTION : Loads client Throttle details
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdClientTptInfoLoader::LoadClientThrottleDet(UINT32& lClientId, INT16& lOpt)
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes        lDbErr;
   ObdClientTptInfo    lObdClientTptInfo;

   memset(&lObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));
 
   if(lClientId > 0)
   {
      if(lOpt == 1 || lOpt == 2)
      {
         lDbErr = mObdDbManager.GetClientTptDetails(lClientId, lObdClientTptInfo);

         if(lDbErr == DB_NO_ERR)
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d TC:[%d,%d] CAT:%d PR:%d AvQu:%d Opt:%d CLI Det",
                  lObdClientTptInfo.clientId, lObdClientTptInfo.totalChannels, 
                  lObdClientTptInfo.totalchannelsAllocated,
                  lObdClientTptInfo.poolCategory, lObdClientTptInfo.priority,
                  lObdClientTptInfo.availableQuota, lOpt);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

            mObdThrottleMgr.InsertClientThrottleInfo(lClientId, lObdClientTptInfo, true);
            gLog.GenerateLog(OBD_CIL01, lLogText);
         }
      }
      else if(lOpt == 3)
      {

         if(true == mObdThrottleMgr.DeleteTptInfo(lClientId))
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d Opt:%d CLI Tpt Delete Success",
                  lClientId, lOpt);
            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_CIL02, lLogText);
         }
         else
         {
            snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d Opt:%d CLI Tpt Delete Failed",
                  lClientId, lOpt);
            TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(OBD_CIL03, lLogText);
         }
      }
   }
   else
   {
      lDbErr = mObdDbManager.GetClientTptDetails(lObdClientTptInfo);

      while(lDbErr == DB_NO_ERR)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d TC:[%d,%d] CAT:%d PR:%d AvQu:%d CLI Det",
             lObdClientTptInfo.clientId, lObdClientTptInfo.totalChannels, 
             lObdClientTptInfo.totalchannelsAllocated,
             lObdClientTptInfo.poolCategory, lObdClientTptInfo.priority,
             lObdClientTptInfo.availableQuota);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););

         if(lOpt == 1 || lOpt == 2)
         {
            mObdThrottleMgr.InsertClientThrottleInfo(lObdClientTptInfo.clientId, lObdClientTptInfo);
            gLog.GenerateLog(OBD_CIL01, lLogText);
         }
         else if(lOpt == 3)
         {
            if(true == mObdThrottleMgr.DeleteTptInfo(lClientId))
               gLog.GenerateLog(OBD_CIL02, lLogText);
            else
               gLog.GenerateLog(OBD_CIL03, lLogText);
         }

         memset(&lObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

         lDbErr = mObdDbManager.GetClientTptDetails(lObdClientTptInfo);
      }
   }
     
   mObdThrottleMgr.DisplayHashTable();
   return true;
}

//----------------------------------------------------------------------
// METHOD      : DisplayClientDetails 
// DESCRIPTION : Display client Throttle details
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdClientTptInfoLoader::DisplayClientDetails()
{
   mObdThrottleMgr.DisplayHashTable();
   return true;
}
