static const char *id = "@(#) $Id: ObdChannelPool.cc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $";
//----------------------------------------------------------------------
// NAME              :  ObdChannelPool.cc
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
// Originated : Komal Kothari                               Sep 25, 2008
//----------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>                  
#include "ObdChannelPool.h"       

extern TEXT gProcessName[];

//----------------------------------------------------------------------
// METHOD NAME : Init
// DESCRIPTION : Create Channel Pool Semaphore with given Num Of Channels 
// PARAMETERS  : int numOfChannels
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdChannelPool::Init(int numOfChannels)
{
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";
   // Read the Semaphore Key from configuration
   mNumOfChannels = numOfChannels;
   T(gTrace, printf("%s: ObdChannelPool - NumOfChannels = %d\n", gProcessName, mNumOfChannels););
   
   if (false == this->ReadConfig ())
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN, "ObdChannelPool - ReadConfig failed");
      TERR (gTrace, printf ("%s: %s.\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS04, lLogText);
      return false;
   }

   return SemInit();
}

//----------------------------------------------------------------------
// METHOD      : ReadConfig
// DESCRIPTION : Reads Configuration 
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdChannelPool::ReadConfig ()
{
   CfgRead lCfgRead (gProcessName);

   if (false == lCfgRead.CfgInit (IVR_IPC_CFG))
   {
      TERR (gTrace, printf ("%s: Could not open file %s\n",
               gProcessName, IVR_IPC_CFG););
      gLog.GenerateLog (GSYS09, IVR_IPC_CFG);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("SEM_IVR_OBD_CHANNEL_KEY",
            mSemKey, IVR_MIN_SEM_KEY, IVR_MAX_SEM_KEY))
   {
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: SEM_IVR_OBD_CHANNEL_KEY= %d\n",
               gProcessName, (int)mSemKey););
   }

   lCfgRead.CfgDeInit ();

   return true;
}

//----------------------------------------------------------------------
// METHOD      : SemInit
// DESCRIPTION : Initializes the Semaphore for Dlg and Client Access
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdChannelPool::SemInit()
{
   BOOLEAN lFlagExists = false;
   // Create the Semapore
   mSemId = semget(mSemKey,1, IPC_PERM|IPC_CREAT|IPC_EXCL);
  
   if(mSemId < 0)
   {
      lFlagExists = true;
      T(gTrace, printf("%s : Channel Pool Semaphore Already Exists(Key:%d).\n", gProcessName, mSemKey););
      mSemId = semget(mSemKey,1, IPC_PERM);
      if (-1 == mSemId)
      {
         TERR(gTrace, printf("%s : Channel Pool Semaphore Creation (Key:%d) - Failed (Error: %d).\n",
                  gProcessName, mSemKey, errno););
         return false;
      }
   }
   T(gTrace, printf("%s : Channel Pool Semaphore Creation (Key:%d SemID:%d) - Success.\n",
            gProcessName, (int)mSemKey, mSemId););

   if(!lFlagExists)
   {
      if (0!= semctl(mSemId, 0, SETVAL, mNumOfChannels))
      {
         TERR(gTrace, printf("%s : Channel Pool Semaphore SETVAL (Key:%d) - Failed (Error: %d).\n",
                  gProcessName, (int)mSemKey, errno););
         return false;
      }
      T(gTrace, printf("%s : Channel Pool Semaphore SETVAL = %d (Key:%d SemID:%d) - Success.\n",
               gProcessName, mNumOfChannels, (int)mSemKey, mSemId););
   }
   return true;
}


//----------------------------------------------------------------------
// METHOD      : ShowPoolContent
// DESCRIPTION : Displays Channel Pool parameters 
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
void ObdChannelPool::ShowPoolContent()
{
   int lTempVal=0;

   printf("################# Channel Pool #################\n");
   printf(" Key      = %d\n", mSemKey);
   printf(" Count    = %d\n", mNumOfChannels);
   lTempVal = semctl(mSemId, 0, GETVAL);
   printf(" Available= %d\n", lTempVal);
   lTempVal = semctl(mSemId, 0, GETNCNT);
   printf(" Incr Req = %d\n", lTempVal);
   lTempVal = semctl(mSemId, 0, GETZCNT);
   printf(" Zero Req = %d\n", lTempVal);
   lTempVal = semctl(mSemId, 0, GETPID);
   printf(" Last Proc= %d\n", lTempVal);
   printf("################# Channel Pool #################\n");
}

//----------------------------------------------------------------------
// METHOD      : GetChannel
// DESCRIPTION : Get Channel locks the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdChannelPool::GetChannel()
{
   struct sembuf   lsemLocker[2];
   int             lReturnVal;
   int             lnsops;
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";

   lsemLocker[0].sem_num = 0 ;
   lsemLocker[0].sem_op  = -1 ;
   lsemLocker[0].sem_flg = 0; //SEM_UNDO ;

//   lsemLocker[1].sem_num = 0 ;
//   lsemLocker[1].sem_op  = 1 ;
//   lsemLocker[1].sem_flg = SEM_UNDO | IPC_NOWAIT ;

   lnsops = 1;

   if (0 == mSemId)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdChannelPool Lock: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
   if (-1 == lReturnVal)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdChannelPool Lock: SemLock failed (SemId:%d) RetVal=%d, Error=%d", 
            mSemId, lReturnVal, errno);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   T(gTrace, printf("%s : ObdChannelPool GetChannel - Success.\n", gProcessName););
   return true;
}

//----------------------------------------------------------------------
// METHOD      : FreeChannel
// DESCRIPTION : FreeChannel UnLock the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdChannelPool::FreeChannel()
{
   struct sembuf   lsemLocker[2];
   int             lReturnVal;
   int             lnsops;
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";

   lsemLocker[0].sem_num = 0 ;
   lsemLocker[0].sem_op  = 1;
   lsemLocker[0].sem_flg = 0; //SEM_UNDO | IPC_NOWAIT ;

   lnsops = 1;

   if (0 == mSemId)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdChannelPool UnLock: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }
   int lTempVal = semctl(mSemId, 0, GETVAL);
   if(lTempVal < mNumOfChannels)
   {
      lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
      if (-1 == lReturnVal)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "ObdChannelPool UnLock: SemUnLock failed (SemId:%d)", mSemId);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS04, lLogText);

         SemInit();

         return false;
      }
      T(gTrace, printf("%s : ObdChannelPool FreeChannel - Success.\n", gProcessName););
      return true;
   }
   else
   {
      TERR(gTrace, printf("%s : ObdChannelPool FreeChannel - Failed (All channels are already free).\n", gProcessName););
      return false;
   }
}

