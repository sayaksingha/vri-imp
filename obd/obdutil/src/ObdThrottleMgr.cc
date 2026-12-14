static const char *id = "@(#) $Id: ObdThrottleMgr.cc,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $";
//----------------------------------------------------------------------
// NAME : ObdThrottleMgr.cc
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
#include "ObdThrottleMgr.h"

//----------------------------------------------------------------------
// METHOD      : GetVersion
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
const char* ObdThrottleMgr::GetVersion()
{
   return id;
}

//----------------------------------------------------------------------
// METHOD      : ObdThrottleMgr
// DESCRIPTION : Constructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdThrottleMgr::ObdThrottleMgr()
{
}

//----------------------------------------------------------------------
// METHOD      : ~ObdThrottleMgr
// DESCRIPTION : Destructor
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
ObdThrottleMgr::~ObdThrottleMgr()
{
}

//----------------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION : Initializer
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::Init()
{
   TEXT           lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   ObdDbManager   lObdDbManager;

   if(false == mObdConfigApi.Init(lObdDbManager, CONFIG_ALL))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Config API Init failed...");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);
      return false;
   }

   if(false == CreateIPC())
   {
      return false;
   }

   //mChannel = 0;
   return true;
}

//----------------------------------------------------------------------
// METHOD      : SemInit
// DESCRIPTION : Initializes the Semaphore for Dlg and Client Access
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::SemInit()
{
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";
   // Create the Semapore
   mSemId = semget(mObdConfigApi.mClientThrottleShmKey,1, IPC_PERM|IPC_CREAT);

   if(mSemId < 0)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Client Throttle Semaphore Creation (Key:%d) - Failed (Error: %d).\n",
            mObdConfigApi.mClientThrottleShmKey, errno);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS06, lLogText);
      return false;
   }
   T(gTrace, printf("%s : Client Throttle Semaphore Creation (Key:%d SemID:%d) - Success.\n",
            gProcessName, (int)mObdConfigApi.mClientThrottleShmKey, mSemId););

   return true;
}

//----------------------------------------------------------------------
// METHOD      : Lock
// DESCRIPTION : Lock the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::Lock()
{
   struct sembuf   lsemLocker[2];
   int             lReturnVal;
   int             lnsops;
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";

   lsemLocker[0].sem_num = 0 ;
   lsemLocker[0].sem_op  = 0 ;
   lsemLocker[0].sem_flg = SEM_UNDO ;

   lsemLocker[1].sem_num = 0 ;
   lsemLocker[1].sem_op  = 1 ;
   lsemLocker[1].sem_flg = SEM_UNDO | IPC_NOWAIT ;

   lnsops = 2;

   if (0 == mSemId)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Lock Throttle: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }
   lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
   if (-1 == lReturnVal)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Throttle: SemLock failed (SemId:%d) RetVal=%d, Error=%d", mSemId, lReturnVal, errno);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   T(gTrace, printf("%s : Throttle Lock (SemId:%d) - Success.\n", gProcessName, mSemId););
   return true;
}

//----------------------------------------------------------------------
// METHOD      : UnLock
// DESCRIPTION : UnLock the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::UnLock()
{
   struct sembuf   lsemLocker[2];
   int             lReturnVal;
   int             lnsops;
   TEXT            lLogText[MAX_LOG_TEXT_LEN +1] = "";

   lsemLocker[0].sem_num = 0 ;
   lsemLocker[0].sem_op  = -1;
   lsemLocker[0].sem_flg = SEM_UNDO | IPC_NOWAIT ;

   lnsops = 1;

   if (0 == mSemId)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "UnLock Throttle: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
   if (-1 == lReturnVal)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "Throttle: SemUnLock failed (SemId:%d)", mSemId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }
   T(gTrace, printf("%s : Throttle UnLock (SemId:%d) - Success.\n", gProcessName, mSemId););
   return true;
}


//----------------------------------------------------------------------
// METHOD      : CreateIPC 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::CreateIPC()
{
   TEXT      lLogText[MAX_LOG_TEXT_LEN + 1] ="";
   BOOLEAN   lShmCreatedForFirstTime = false;
   UINT32    lMaxShmSize = 0;
   INT32     lShmId;
   //1.
   // 1- RCP
   // 2- SCP => 2 slice

   if(false == this->SemInit())
      return false;

   //-HT- lMaxShmSize = sizeof(ObdClientTptInfo) * (MAX_OBD_CLIENTS + 2);
   mObdClientTptInfoHash.SetBucketCount(MAX_OBD_CLIENTS + 2);
   lMaxShmSize = mObdClientTptInfoHash.GetHashTableSize ();

   //----------------------------------------------------------------
   //                   Creating the shared memory
   //----------------------------------------------------------------
   lShmId = shmget(mObdConfigApi.mClientThrottleShmKey, lMaxShmSize, IPC_PERM);

   if (lShmId < 0)
   {
      //Shared memory should be created for the first time
      lShmId = shmget(mObdConfigApi.mClientThrottleShmKey, lMaxShmSize, IPC_CREAT|IPC_PERM);
      if (lShmId < 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Failed to create shared memory. SHM_CLIENT_TPT_INFO_KEY ShmId:%d ShmKey:%d Size:%d",
               lShmId, mObdConfigApi.mClientThrottleShmKey , lMaxShmSize);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS06, lLogText);
         return false;
      }
      else
      {
         lShmCreatedForFirstTime = true;
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Shared memory created. SHM_CLIENT_TPT_INFO_KEY ShmId=%d ShmKey=%d", 
               lShmId, mObdConfigApi.mClientThrottleShmKey);
         T(gTrace, printf("%s:%s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS18, lLogText);
      }

   }

   mpObdClientTptHashInfo = (ObdClientTptInfo*) shmat(lShmId,(void*)0,0);

   if (mpObdClientTptHashInfo == NULL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Failed to attach SHM_CLIENT_TPT_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mClientThrottleShmKey);
      TERR(gTrace, printf("%s:%s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS06, lLogText);
      return false;
   }
   else
   {
      T(gTrace, printf("%s: ThrottleShm Attach - success\n", gProcessName););
   }

   if (lShmCreatedForFirstTime == true)
   {
      T(gTrace, printf("%s: ThrottleShm MemSet\n", gProcessName););
      memset(mpObdClientTptHashInfo, 0, lMaxShmSize);
   }

   if (mObdClientTptInfoHash.SetHashMemoryPtr ((void *)mpObdClientTptHashInfo, lShmCreatedForFirstTime) != SHT_SUCCESS)
   {
      sprintf (lLogText, "Failed to set ObdClientTptInfoHash table memory pointer");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   if (SHT_SUCCESS != mObdClientTptInfoHash.SetSemaphoreId(mObdConfigApi.mClientThrottleHTSemKey))
   {
      sprintf (lLogText, "Failed to set ObdClientTptInfoHash Semaphore key");
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      return false;
   }

   //----------------------------------------------------------------
   //                   Creating the System TPT shared memory
   //----------------------------------------------------------------
   lMaxShmSize = (sizeof(ObdClientTptInfo) * 2);

   lShmId = shmget(mObdConfigApi.mSystemThrottleShmKey, lMaxShmSize, IPC_PERM);

   if (lShmId < 0)
   {
      //Shared memory should be created for the first time
      lShmId = shmget(mObdConfigApi.mSystemThrottleShmKey, lMaxShmSize, IPC_CREAT|IPC_PERM);
      if (lShmId < 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Failed to create shared memory. SHM_SYSTEM_TPT_INFO_KEY  ShmId:%d ShmKey:%d Size:%d",
               lShmId, mObdConfigApi.mSystemThrottleShmKey , lMaxShmSize);
         TERR(gTrace, printf("%s:%s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS06, lLogText);
         return false;
      }
      else
      {
         lShmCreatedForFirstTime = true;
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               " Shared memory created. SHM_SYSTEM_TPT_INFO_KEY ShmId=%d ShmKey=%d", 
               lShmId, mObdConfigApi.mSystemThrottleShmKey);
         T(gTrace, printf("%s:%s\n", gProcessName, lLogText););
         gLog.GenerateLog(GSYS18, lLogText);
      }

   }

   mObdSystemTptInfo = (ObdClientTptInfo*) shmat(lShmId,(void*)0,0);

   if (mObdSystemTptInfo == NULL)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            " Failed to attach SHM_SYSTEM_TPT_INFO_KEY ShmId=%d ShmKey=%d",
            lShmId, mObdConfigApi.mSystemThrottleShmKey);
      TERR(gTrace, printf("%s:%s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS06, lLogText);
      return false;
   }

   if (lShmCreatedForFirstTime == true)
   {
      memset(mObdSystemTptInfo, 0, lMaxShmSize);      
   }
   // Insert the details of Reserved & Shared Pool
  RESERVED_TPT.totalChannels = (INT16)floor(mObdConfigApi.mObdNumOfChannels * mObdConfigApi.mObdReservedPoolPercentage/100.0);
   POOLED_TPT.totalChannels = mObdConfigApi.mObdNumOfChannels - RESERVED_TPT.totalChannels;

   DisplayHashTable();
   return true;
}

//----------------------------------------------------------------------
// METHOD      : InsertClientThrottleInfo 
// DESCRIPTION : Initializer
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::InsertClientThrottleInfo(UINT32 ClientId, ObdClientTptInfo& rObdTptInfo, BOOLEAN lReload)
{
   ObdClientTptInfo   lObdClientTptInfo;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT               lHashKey[OBD_TPT_MAX_KEY_SIZE+1]="";
   HashTableError     lHashErr=SHT_FAILURE;

   memset(&lObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

   snprintf(lHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", ClientId);

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
            rObdTptInfo.clientId, rObdTptInfo.campId,
            rObdTptInfo.totalChannels, rObdTptInfo.totalchannelsAllocated,
            ObdUtil::ConvertPoolCategoryToStr(rObdTptInfo.poolCategory), 
            rObdTptInfo.priority, rObdTptInfo.availableQuota);
   gLog.GenerateLog(OBD_TPT02,3, lLogText);

   if(lReload)
   {
      T(gTrace, printf("%s: %s Client Tpt Info to Reload\n", gProcessName, lLogText););
      //T(gTrace, printf("%s: Reload TPT Details - %d\n", gProcessName, lReload););
      if(GetThrottleInfo(ClientId, lObdClientTptInfo))
      {
         // rObdTptInfo.totalChannels will be taken from parameter
         // rObdTptInfo.availableQuota will be taken from parameter
         rObdTptInfo.totalchannelsAllocated = lObdClientTptInfo.totalchannelsAllocated;
         rObdTptInfo.totalQuotaUsed         = lObdClientTptInfo.totalQuotaUsed;
         rObdTptInfo.requestPending         = lObdClientTptInfo.requestPending;
         rObdTptInfo.lastAllocationTime     = lObdClientTptInfo.lastAllocationTime;
         rObdTptInfo.clientQuotaUpdateFlag  = lObdClientTptInfo.clientQuotaUpdateFlag;
         lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lHashKey, rObdTptInfo);
         if(SHT_SUCCESS != lHashErr)
         {
            return false;
         }

         //Komal - Updating Total Quota Used with Client's new Call Limits
         if(lObdClientTptInfo.clientQuotaUpdateFlag && (lObdClientTptInfo.totalChannels != rObdTptInfo.totalChannels))
         {           
            RESERVED_TPT.totalQuotaUsed = 
               (RESERVED_TPT.totalQuotaUsed - lObdClientTptInfo.totalChannels + rObdTptInfo.totalChannels);
         }
         snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
               rObdTptInfo.clientId, rObdTptInfo.campId,
               rObdTptInfo.totalChannels, rObdTptInfo.totalchannelsAllocated,
               ObdUtil::ConvertPoolCategoryToStr(rObdTptInfo.poolCategory), 
               rObdTptInfo.priority, rObdTptInfo.availableQuota);
         gLog.GenerateLog(OBD_TPT02,3, lLogText);
         T(gTrace, printf("%s: %s Client Tpt Info Reloaded\n", gProcessName, lLogText););
         return true;
      }
      TERR(gTrace, printf("%s: %s Client Tpt Info Retrieve Failed! Trying to Load Details\n", gProcessName, lLogText););
   }
   //For Fresh TPT Info Insertion rObdTptInfo.totalchannelsAllocated would be set to 0
   /*else
     rObdTptInfo.totalchannelsAllocated = 0;*/

   T(gTrace, printf("%s: %s Client Tpt Info to Load\n", gProcessName, lLogText););

   lHashErr = (HashTableError)mObdClientTptInfoHash.Insert(lHashKey, rObdTptInfo);
   if(SHT_KEY_ALREADY_EXIST == lHashErr)
   {
      TERR(gTrace, printf("%s: %s Client Tpt Info already Exists, replacing with new details\n", gProcessName, lLogText););
      if(GetThrottleInfo(ClientId, lObdClientTptInfo))
      {
         //Komal - Updating Total Quota Used with Client's new Call Limits
         if(lObdClientTptInfo.clientQuotaUpdateFlag && (lObdClientTptInfo.totalChannels != rObdTptInfo.totalChannels))
         {           
            RESERVED_TPT.totalQuotaUsed = 
               (RESERVED_TPT.totalQuotaUsed - lObdClientTptInfo.totalChannels + rObdTptInfo.totalChannels);
         }
      }
      lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lHashKey, rObdTptInfo);
   }
   if(SHT_SUCCESS != lHashErr)
   {
      TERR(gTrace, printf("%s: %s Client Tpt Info Load - Failed!\n", gProcessName, lLogText););
      return false;
   }
   T(gTrace, printf("%s: %s Client Tpt Info Load - Success\n", gProcessName, lLogText););
   //RefreshTpt();
   return true;
}

//----------------------------------------------------------------------
// METHOD      : AllocateChannel 
// DESCRIPTION : Does Throttle check and allocates channel
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT32 ObdThrottleMgr::AllocateChannel(UINT32 ClientId, UINT32 CampId)
{
   ObdClientTptInfo   lObdTptInfo;
   //memset(&lObdTptInfo, 0, sizeof(ObdClientTptInfo));

   return this->AllocateChannel(ClientId, CampId, lObdTptInfo);
}

//----------------------------------------------------------------------
// METHOD      : AllocateChannel 
// DESCRIPTION : Does Throttle check and allocates channel
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT32 ObdThrottleMgr::AllocateChannel(UINT32 ClientId, UINT32 CampId, ObdClientTptInfo& lObdTptInfo)
{
   INT32 lReturnResult=-1;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT               lHashKey[OBD_TPT_MAX_KEY_SIZE+1]="";
   HashTableError     lHashErr=SHT_FAILURE;
   struct tm          tm_ptr;
   long               lCurrentTime;

   snprintf(lHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", ClientId);

   //Acquire Lock
   this->Lock();
   lReturnResult = this->_AllocateChannel(ClientId, CampId, lObdTptInfo);
T(gTrace, printf("AllocateChannel() returned: %d\n", lReturnResult););

   if(lObdTptInfo.clientId == ClientId && RSN_OBD_TPT_INVALID_CLIENT != lReturnResult)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
            lObdTptInfo.clientId, lObdTptInfo.campId,
            lObdTptInfo.totalChannels, lObdTptInfo.totalchannelsAllocated,
            ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory), 
            lObdTptInfo.priority, lObdTptInfo.availableQuota);

      gLog.GenerateLog(OBD_TPT02,3, lLogText);

      time(&lCurrentTime);
      localtime_r (&lCurrentTime, &tm_ptr);
      lObdTptInfo.lastAllocationTime = tm_ptr;

      lObdTptInfo.lastAllocationTime.tm_mon = lObdTptInfo.lastAllocationTime.tm_mon + 1;

      lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lHashKey, lObdTptInfo);
      if(SHT_SUCCESS != lHashErr)
      {
         TERR(gTrace, printf("%s: %s Client Tpt Info update - failed!\n", gProcessName, lLogText););
      }
      else
      {
         T(gTrace, printf("%s: %s Client Tpt Info update - success.\n", gProcessName, lLogText););
      }
   }
   //Release Lock   
   this->UnLock();
   return lReturnResult;
}

//----------------------------------------------------------------------
// METHOD      : _AllocateChannel (Private Method)
// DESCRIPTION : Free the channel
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT32 ObdThrottleMgr::_AllocateChannel(UINT32 ClientId, UINT32 CampId, ObdClientTptInfo& lObdTptInfo)
{
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   struct tm         lCurrentTime;

   memset(&lObdTptInfo, 0, sizeof(ObdClientTptInfo));

   if(false == GetThrottleInfo(ClientId, lObdTptInfo))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CID:%d CMPID:%d", ClientId, CampId);
      T(gTrace, printf("%s: %s Failed to get Client Tpt Info\n",
               gProcessName, lLogText););

      if(lObdTptInfo.clientId != ClientId)
         return RSN_OBD_TPT_INVALID_CLIENT;
   }

   lObdTptInfo.campId = CampId;

   snprintf(lLogText, MAX_LOG_TEXT_LEN, 
         "CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
         lObdTptInfo.clientId, lObdTptInfo.campId,
         lObdTptInfo.totalChannels, lObdTptInfo.totalchannelsAllocated,
         ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory), 
         lObdTptInfo.priority, lObdTptInfo.availableQuota);
   gLog.GenerateLog(OBD_TPT01, lLogText);

   switch(lObdTptInfo.poolCategory)
   {
      case OBD_QUOTA_RESERVED:
           {
              T(gTrace, printf("%s: RESERVED POOL Details TCh:%d TChA:%d ReqPend:%d OvrLd:%d\n", gProcessName, 
                          RESERVED_TPT.totalChannels,
                          RESERVED_TPT.totalchannelsAllocated,
                          RESERVED_TPT.requestPending,
                          mObdConfigApi.mOverloadReservedChannelPool););
              snprintf(lLogText, MAX_LOG_TEXT_LEN,
                       "RESERVED POOL Details TCh:%d TChA:%d ReqPend:%d OvrLd:%d",
                       RESERVED_TPT.totalChannels, RESERVED_TPT.totalchannelsAllocated,
                       RESERVED_TPT.requestPending, mObdConfigApi.mOverloadReservedChannelPool);
              gLog.GenerateLog(OBD_TPT01, lLogText);

              if( RESERVED_TPT.totalchannelsAllocated >= RESERVED_TPT.totalChannels )
              {
T(gTrace, printf("RESERVED POOL Check: Total=%d Allocated=%d\n",
       RESERVED_TPT.totalChannels, RESERVED_TPT.totalchannelsAllocated););

                 if(lObdTptInfo.totalchannelsAllocated < lObdTptInfo.totalChannels)
                 {
                    RESERVED_TPT.requestPending += 1;
                    lObdTptInfo.requestPending  += 1;

                    if(mObdConfigApi.mOverloadReservedChannelPool)
                    {
                       return RSN_OBD_TPT_RESERVE_POOL_OVERLOADED;
                    }
                    else
                    {
                       return RSN_OBD_TPT_NO_CHANNEL;
                    }
                 }
                 else
                 {
                    return RSN_OBD_TPT_NO_CHANNEL;
                 }
              }

              T(gTrace, printf("%s: RESERVED Client CID:%d TCh:%d TChA:%d AvQu:%d ReqPend:%d\n", gProcessName, 
                          ClientId, lObdTptInfo.totalChannels,
                          lObdTptInfo.totalchannelsAllocated,
                          lObdTptInfo.availableQuota,
                          lObdTptInfo.requestPending););


              /*if( lObdTptInfo.availableQuota < 0 
                  || lObdTptInfo.availableQuota == 0)
              {
                 return RSN_OBD_TPT_NO_QUOTA;
              }*/

              if(lObdTptInfo.totalchannelsAllocated < lObdTptInfo.totalChannels)
              {
                 //Update
                 //for first allocation for client, total Reserved quota would be updated with 
                 // clients total allocated quota, assuming that client started broadcasting
                 //  and more requests will comes, and to ansure his reserved channels we have
                 //  to reduce total Reserved quota, so channels should not get allocated to others.
                 if(!lObdTptInfo.clientQuotaUpdateFlag)
                    RESERVED_TPT.totalQuotaUsed = RESERVED_TPT.totalQuotaUsed + lObdTptInfo.totalChannels;

                 RESERVED_TPT.totalchannelsAllocated++;

                 lObdTptInfo.totalchannelsAllocated++ ;
                 lObdTptInfo.clientQuotaUpdateFlag = 1;

T(gTrace, printf("ALLOCATION: CID:%d CampID:%d Allocated:%d\n",
       ClientId, CampId, lObdTptInfo.totalchannelsAllocated););

if( lObdTptInfo.requestPending > 0 )
                    lObdTptInfo.requestPending = lObdTptInfo.requestPending - 1;

                 ObdUtil::getCurrentTime(&lCurrentTime);
                 lObdTptInfo.lastAllocationTime = lCurrentTime;

                 //Update Channel Info
                 /*if(false == UpdateChannelInfo(mChannel, ClientId))
                 {
                   return RSN_OBD_DB_ERR;
                 }*/

                 T(gTrace, 
                     printf("%s: Success To Allocate Tpt CID:%d CMPID:%d TCh:%d TChA:%d AvQu:%d PCa:%s \n",
                              gProcessName, ClientId, CampId,
                              lObdTptInfo.totalChannels,
                              lObdTptInfo.totalchannelsAllocated, 
                              lObdTptInfo.availableQuota,
                              ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory)););

                 snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                  "Success To Allocate Tpt CID:%d CMPID:%d TCh:%d TChA:%d AvQu:%d PCa:%s",
                  ClientId, CampId,
                  lObdTptInfo.totalChannels, lObdTptInfo.totalchannelsAllocated,
                  lObdTptInfo.availableQuota, ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory));
                 gLog.GenerateLog(OBD_TPT02, lLogText);
T(gTrace, printf("ALLOCATION: CID:%d CampID:%d Allocated:%d\n",
       ClientId, CampId, lObdTptInfo.totalchannelsAllocated););

                 //this->GetThrottleInfo(ClientId, lObdTptInfo);

                 return RSN_OBD_TPT_SUCCESS;
              }
              return RSN_OBD_TPT_NO_CHANNEL;
           }
           break;

      case OBD_QUOTA_SHARED:
           {
              snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                       "SHARED POOL Details TChA:%d TCh:%d OvrLd:%d AvQ:%d",
                       POOLED_TPT.totalchannelsAllocated,
                       POOLED_TPT.totalChannels,
                       mObdConfigApi.mOverloadReservedChannelPool,
                       lObdTptInfo.availableQuota);
              T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
              gLog.GenerateLog(OBD_TPT05, lLogText);

              T(gTrace, printf("%s: Client Details - %s availableQuota:%d \n", gProcessName, lLogText, lObdTptInfo.availableQuota););
              
              //    || lObdTptInfo.availableQuota == 0)
              if( lObdTptInfo.availableQuota <= 0 )
              {
                 return RSN_OBD_TPT_NO_QUOTA;
              }

              if( POOLED_TPT.totalchannelsAllocated == POOLED_TPT.totalChannels )
              {
                 if(mObdConfigApi.mOverloadReservedChannelPool)
                 {
                    snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                             "RESERVED POOL Details TChA:%d TCh:%d ReqPend:%d TQU:%d",
                             RESERVED_TPT.totalchannelsAllocated,
                             RESERVED_TPT.totalChannels,
                             RESERVED_TPT.requestPending,
                             RESERVED_TPT.totalQuotaUsed);
                    T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                    gLog.GenerateLog(OBD_TPT06, lLogText);


                    //TBD - Komal - Right now checking only for Entire RESERVER Pool, need to check for individual clients
                    //if( RESERVED_TPT.totalChannels == RESERVED_TPT.totalchannelsAllocated
                    if( RESERVED_TPT.totalChannels == RESERVED_TPT.totalQuotaUsed
                        || RESERVED_TPT.requestPending > 0)
                    {
                       POOLED_TPT.requestPending += 1;
                       return RSN_OBD_TPT_NO_CHANNEL;
                    }

                    if(lObdTptInfo.totalchannelsAllocated < lObdTptInfo.totalChannels)
                    {
                       //Update
                       RESERVED_TPT.totalchannelsAllocated++;
                       RESERVED_TPT.reqServedForSP++;
                       RESERVED_TPT.totalQuotaUsed = RESERVED_TPT.totalQuotaUsed + 1;

                       lObdTptInfo.totalchannelsAllocated++ ;

                       ObdUtil::getCurrentTime(&lCurrentTime);
                       lObdTptInfo.lastAllocationTime = lCurrentTime;

                       //Update Channel Info
                       /*if(false == UpdateChannelInfo(mChannel, ClientId))
                          return RSN_OBD_DB_ERR;*/

                       lObdTptInfo.clientQuotaUpdateFlag = 1;

                       snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                                "Success To Alloc Tpt from RESERVED POOL CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s",
                                ClientId, CampId, lObdTptInfo.totalChannels,
                                lObdTptInfo.totalchannelsAllocated,
                                ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory));
                       T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                       gLog.GenerateLog(OBD_TPT02, lLogText);
                       //this->GetThrottleInfo(ClientId, lObdTptInfo);
                       return RSN_OBD_TPT_SUCCESS;
                    }
                    else
                    {
                       return RSN_OBD_TPT_EXCEEDED;
                    }

                 }
                 else
                 {
                    POOLED_TPT.requestPending += 1;
                    return RSN_OBD_TPT_NO_CHANNEL;
                 }
              }
              else if(lObdTptInfo.totalchannelsAllocated < lObdTptInfo.totalChannels)
              {
                 //Update
                 POOLED_TPT.totalchannelsAllocated++;
                 POOLED_TPT.totalQuotaUsed = POOLED_TPT.totalQuotaUsed + 1;

                 lObdTptInfo.totalchannelsAllocated++ ;

                 ObdUtil::getCurrentTime(&lCurrentTime);
                 lObdTptInfo.lastAllocationTime = lCurrentTime;

                 snprintf(lLogText, MAX_LOG_TEXT_LEN, 
                          "Success To Allocate Tpt CID:%d CMPID:%d TCh:%d TChA:%d AvQu:%d PCa:%s",
                          ClientId, CampId,
                          lObdTptInfo.totalChannels, lObdTptInfo.totalchannelsAllocated,
                          lObdTptInfo.availableQuota, ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory));
                 T(gTrace, printf("%s: %s", gProcessName, lLogText););
                 gLog.GenerateLog(OBD_TPT02, lLogText);

                 //this->GetThrottleInfo(ClientId, lObdTptInfo);
                 return RSN_OBD_TPT_SUCCESS;
              }
              else
              {
                 return RSN_OBD_TPT_EXCEEDED;
              }
           }
           break;
      default:
           {
              TERR(gTrace, printf("%s: Invalid Category:%d CID:%d CMPID:%d\n",
                      gProcessName, lObdTptInfo.poolCategory, ClientId, CampId););
              return RSN_OBD_TPT_INVALID_CATEGORY;
           }
           break;;
   }
   return RSN_OBD_TPT_SUCCESS;
}

//----------------------------------------------------------------------
// METHOD      : DisllocateChannel
// DESCRIPTION : Free the channel
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT32 ObdThrottleMgr::DisllocateChannel(UINT32 ClientId, UINT32 Channel, UINT32 CallDur)
{
   ObdClientTptInfo    lObdTptInfo;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   TEXT               lHashKey[OBD_TPT_MAX_KEY_SIZE+1]="";
   HashTableError     lHashErr=SHT_FAILURE;
   INT32 lReturnResult=-1;

   snprintf(lHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", ClientId);
   //Acquire Lock
   this->Lock();
   lReturnResult = this->_DisllocateChannel(ClientId, Channel, CallDur, lObdTptInfo);

   if(lObdTptInfo.clientId == ClientId && RSN_OBD_TPT_INVALID_CLIENT != lReturnResult)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
            lObdTptInfo.clientId, lObdTptInfo.campId,
            lObdTptInfo.totalChannels, lObdTptInfo.totalchannelsAllocated,
            ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo.poolCategory), 
            lObdTptInfo.priority, lObdTptInfo.availableQuota);
gLog.GenerateLog(OBD_TPT02,3, lLogText);

      lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lHashKey, lObdTptInfo);
      if(SHT_SUCCESS != lHashErr)
      {
         TERR(gTrace, printf("%s: %s Client Tpt Info update - failed!\n", gProcessName, lLogText););
      }
      else
      {
         T(gTrace, printf("%s: %s Client Tpt Info update - success.\n", gProcessName, lLogText););
      }
   }
   //Release Lock
   this->UnLock();
   return lReturnResult;
}

//----------------------------------------------------------------------
// METHOD      : _DisllocateChannel (Private Method)
// DESCRIPTION : Free the channel
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT32 ObdThrottleMgr::_DisllocateChannel(UINT32 ClientId, UINT32 Channel, UINT32 CallDur, ObdClientTptInfo& lObdTptInfo)
{
   TEXT                lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   memset(&lObdTptInfo, 0, sizeof(ObdClientTptInfo));

   if(false == GetThrottleInfo(ClientId, lObdTptInfo))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d ", ClientId);
      T(gTrace, printf("%s: %s Failed to get Client Tpt Info\n",
               gProcessName, lLogText););
      gLog.GenerateLog(OBD_TPT03, lLogText);

      return RSN_OBD_TPT_INVALID_CLIENT;
   }

   /*if(false == UpdateChannelInfo(mChannel, lCid))
      return RSN_OBD_DB_ERR;*/
  
   switch(lObdTptInfo.poolCategory)
   {
       case OBD_QUOTA_RESERVED:
         {
            if(lObdTptInfo.totalchannelsAllocated > 0)
            {
               //Update
               if(lObdTptInfo.clientQuotaUpdateFlag)
               {
                  RESERVED_TPT.totalchannelsAllocated-- ;                  

                  lObdTptInfo.totalchannelsAllocated-- ;
                  lObdTptInfo.availableQuota -= CallDur ;
               }
            }

            if(RESERVED_TPT.requestPending > 1)
            {
               RESERVED_TPT.requestPending--;
               //CallBack
            }

            if(lObdTptInfo.requestPending > 1)
               lObdTptInfo.requestPending--;

            break;
         }
       case OBD_QUOTA_SHARED:
         {
            if(lObdTptInfo.totalchannelsAllocated > 0)
            {
               //Update
               //if(lObdTptInfo.clientQuotaUpdateFlag)
               if(RESERVED_TPT.reqServedForSP > 0)
               {
                  RESERVED_TPT.totalchannelsAllocated-- ;
                  RESERVED_TPT.totalQuotaUsed-- ;
                  RESERVED_TPT.reqServedForSP--;
                  if(RESERVED_TPT.requestPending > 1)
                  {
                     //CallBack
                  }
               }
               else
               {
                  POOLED_TPT.totalchannelsAllocated-- ;
               }

               lObdTptInfo.totalchannelsAllocated-- ;
               lObdTptInfo.availableQuota -= CallDur ;
            }

            if(POOLED_TPT.requestPending > 1)
            {
               POOLED_TPT.requestPending--;
               //CallBack
            }

            if(lObdTptInfo.requestPending > 1)
               lObdTptInfo.requestPending--;

            break;
         }
       default:
         {
            TERR(gTrace, printf("%s: Invalid Category:%d CID:%d\n",
                     gProcessName, lObdTptInfo.poolCategory, ClientId););
            return RSN_OBD_TPT_INVALID_CATEGORY;
            break;
         }
   }
   //this->GetThrottleInfo(ClientId, lObdTptInfo);

   snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d CallDu:%d Tpt Disllocation success", ClientId, CallDur);

   gLog.GenerateLog(OBD_TPT04, lLogText);
   return RSN_OBD_TPT_SUCCESS;
}

//----------------------------------------------------------------------
// METHOD      : GetThrottleInfo 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::GetThrottleInfo(UINT32 ClientId, ObdClientTptInfo& ObdTptInfo)
{
   TEXT           lHashKey[OBD_TPT_MAX_KEY_SIZE+1]="";
   HashTableError lHashErr=SHT_FAILURE;

   snprintf(lHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", ClientId);

   T(gTrace, printf("%s: GetThrottleInfo HashKey: %s\n", gProcessName, lHashKey););
   memset(&ObdTptInfo, 0, sizeof(ObdClientTptInfo));
   lHashErr = (HashTableError)mObdClientTptInfoHash.Get(lHashKey, ObdTptInfo);

   T(gTrace, printf("%s: GetThrottleInfo ClientId: %d (%d) HashErr:%d\n", 
            gProcessName, ObdTptInfo.clientId, ClientId, lHashErr););
   if(SHT_SUCCESS != lHashErr)
      return false;

   T(gTrace, printf("%s: GetThrottleInfo ClientId: %d (%d)\n", gProcessName, ObdTptInfo.clientId, ClientId););
   if(ObdTptInfo.clientId != ClientId)
      return false;
   
   return true;
}

//----------------------------------------------------------------------
// METHOD      : GetReqPending 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
INT16 ObdThrottleMgr::GetReqPending(UINT32 ClientId)
{
   ObdClientTptInfo lObdTptInfo;
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   if(false == GetThrottleInfo(ClientId, lObdTptInfo))
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "CID:%d ", ClientId);
      T(gTrace, printf("%s: %s Failed to get Client Tpt Info\n",
               gProcessName, lLogText););

      return -1;
   }

   return lObdTptInfo.requestPending;
}

//----------------------------------------------------------------------
// METHOD      : RefreshTpt 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::RefreshTpt()
{
   struct tm         lCurrTime;
   time_t            lCurrTimeVal;
   time_t            lAllocTimeVal;
   TEXT              lHashKey[MAX_OBD_CLIENTS][OBD_TPT_MAX_KEY_SIZE];
   ObdClientTptInfo  lObdTptInfo[MAX_OBD_CLIENTS];
   UINT32            lClientCnt=0;
   HashTableError    lHashErr;
   TEXT              lLogText[MAX_LOG_TEXT_LEN + 1]    = "";
   TEXT              lCHashKey[OBD_TPT_MAX_KEY_SIZE+1] = "";

   memset (lHashKey, 0, sizeof(lHashKey));
   memset (lObdTptInfo, 0, sizeof(lObdTptInfo));

   ObdUtil::getCurrentTime(&lCurrTime);

   lCurrTimeVal = mktime(&lCurrTime);
   
   // Acquire Lock
   this->Lock();

   if(SHT_SUCCESS != (lHashErr=(HashTableError) mObdClientTptInfoHash.GetAll(lHashKey, lObdTptInfo, lClientCnt)))
   {
      return false;
   }
   for(UINT32 i= 0; i < lClientCnt; i++)
   {
      if(lObdTptInfo[i].clientId == 0)
         continue;

      lAllocTimeVal = mktime(&lObdTptInfo[i].lastAllocationTime); 

      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
               "CID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQ:%d AlTime:%02d-%02d-%02d %02d:%02d:%02d AllocIntv:%lu lCurrIntv:%lu RfshIntv:%f",
               lObdTptInfo[i].clientId, lObdTptInfo[i].totalChannels, lObdTptInfo[i].totalchannelsAllocated,
               ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo[i].poolCategory), 
               lObdTptInfo[i].priority, lObdTptInfo[i].availableQuota,
               lObdTptInfo[i].lastAllocationTime.tm_mday,lObdTptInfo[i].lastAllocationTime.tm_mon,
               (lObdTptInfo[i].lastAllocationTime.tm_year%100), 
               lObdTptInfo[i].lastAllocationTime.tm_hour, lObdTptInfo[i].lastAllocationTime.tm_min,
               lObdTptInfo[i].lastAllocationTime.tm_sec, lAllocTimeVal, lCurrTimeVal,
               mObdConfigApi.mChannelRefereshInterval);
      T(gTrace, printf("%s: %s Refresh Tpt Client Details\n", gProcessName, lLogText););
       gLog.GenerateLog(OBD_TPT02,3, lLogText);
 
      if(difftime (lAllocTimeVal, lCurrTimeVal) > mObdConfigApi.mChannelRefereshInterval)
      {
         T(gTrace, printf("%s: %s Refreshing the Tpt\n", gProcessName, lLogText););
         if(lObdTptInfo[i].totalchannelsAllocated > 0)
         {
            switch(lObdTptInfo[i].poolCategory)
            {
               case OBD_QUOTA_RESERVED:
                  {
                     if(RESERVED_TPT.totalchannelsAllocated > 0)
                        RESERVED_TPT.totalchannelsAllocated -= 1;

                     if(RESERVED_TPT.totalchannelsAllocated < 0)
                        RESERVED_TPT.totalchannelsAllocated = 0;

                     snprintf(lCHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", lObdTptInfo[i].clientId);
                      
                     if(lObdTptInfo[i].totalchannelsAllocated > 0)
                     {
                        lObdTptInfo[i].totalchannelsAllocated -= 1;
                        lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lCHashKey, lObdTptInfo[i]);
                        if(SHT_SUCCESS != lHashErr)
                        {
                           return false;
                        }
                        sleep(2);
                     }

                  }
                  break;
               case OBD_QUOTA_SHARED:
                  {
                     if(POOLED_TPT.totalchannelsAllocated> 0)
                        POOLED_TPT.totalchannelsAllocated -= 1;

                     if(POOLED_TPT.totalchannelsAllocated < 0)
                        POOLED_TPT.totalchannelsAllocated = 0;

                     if(lObdTptInfo[i].totalchannelsAllocated > 0)
                     {
                        lObdTptInfo[i].totalchannelsAllocated -= 1;

                        snprintf(lCHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", lObdTptInfo[i].clientId);

                        lHashErr = (HashTableError)mObdClientTptInfoHash.Replace(lCHashKey, lObdTptInfo[i]);
                        if(SHT_SUCCESS != lHashErr)
                        {
                           return false;
                        }
                     }
                  }
                  break;
               default: 
               break;
            }
         }
      }

   }

   //Release Lock
   this->UnLock();
   return true;
}


//----------------------------------------------------------------------
// METHOD      : DisplayHashTable 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::DisplayHashTable()
{
   struct tm         lCurrTime;
   time_t            lCurrTimeVal;
   TEXT              lHashKey[MAX_OBD_CLIENTS][OBD_TPT_MAX_KEY_SIZE];
   ObdClientTptInfo  lObdTptInfo[MAX_OBD_CLIENTS];
   UINT32            lClientCnt=0;
   HashTableError    lHashErr;
   TEXT              lLogText[MAX_LOG_TEXT_LEN+1];

   memset (lHashKey, 0, sizeof(lHashKey));
   memset (lObdTptInfo, 0, sizeof(lObdTptInfo));

   ObdUtil::getCurrentTime(&lCurrTime);

   lCurrTimeVal = mktime(&lCurrTime);
   
   T(gTrace, printf("%s: #######################################################################\n", gProcessName););
   T(gTrace, printf("%s: RESERVED POOL Details TCh:%d TChA:%d ReqPend:%d\n", gProcessName, 
            RESERVED_TPT.totalChannels,
            RESERVED_TPT.totalchannelsAllocated,
            RESERVED_TPT.requestPending););

   T(gTrace, printf("%s: SHARED POOL Details TChA:%d TCh:%d ReqPend:%d\n", gProcessName,
            POOLED_TPT.totalchannelsAllocated,
            POOLED_TPT.totalChannels,
            POOLED_TPT.requestPending););
   T(gTrace, printf("%s: #######################################################################\n", gProcessName););

   if(SHT_SUCCESS != (lHashErr=(HashTableError) mObdClientTptInfoHash.GetAll(lHashKey, lObdTptInfo, lClientCnt)))
   {
      return false;
   }
   for(UINT32 i = 0; i < lClientCnt; i++)
   {
      if(lObdTptInfo[i].clientId == 0)
         continue;

      snprintf(lLogText, MAX_LOG_TEXT_LEN, 
            "HASH:%s CID:%d CMPID:%d TCh:%d TChA:%d PCa:%s Pr:%d AvQu:%d",
            lHashKey[i],
            lObdTptInfo[i].clientId, lObdTptInfo[i].campId,
            lObdTptInfo[i].totalChannels, lObdTptInfo[i].totalchannelsAllocated,
            ObdUtil::ConvertPoolCategoryToStr(lObdTptInfo[i].poolCategory), 
            lObdTptInfo[i].priority, lObdTptInfo[i].availableQuota);

      T(gTrace, printf("%s: %s\n", gProcessName, lLogText);); 
   }

   T(gTrace, printf("%s: #######################################################################\n", gProcessName););
   return true;
}

//----------------------------------------------------------------------
// METHOD      : DisplayHashTable 
// DESCRIPTION : 
// PARAMETER   : NONE
// RETURN      : NONE
//----------------------------------------------------------------------
BOOLEAN ObdThrottleMgr::DeleteTptInfo(UINT32& ClientId)
{
   TEXT               lHashKey[OBD_TPT_MAX_KEY_SIZE+1]="";
   HashTableError     lHashErr=SHT_FAILURE;
   ObdClientTptInfo   lObdTptInfo;

   memset(&lObdTptInfo, '\0', sizeof(ObdClientTptInfo));

   snprintf(lHashKey, OBD_TPT_MAX_KEY_SIZE, "%010X", ClientId);

   lHashErr = (HashTableError)mObdClientTptInfoHash.Delete(lHashKey, lObdTptInfo);
   if(SHT_SUCCESS != lHashErr)
      return false;

    return true;
}
