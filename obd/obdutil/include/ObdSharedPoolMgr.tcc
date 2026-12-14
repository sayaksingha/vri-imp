// @(#) $Id: ObdSharedPoolMgr.tcc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdSharedPoolMgr.tcc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2006
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION: Element Pool in Shared Memory
//              (Queue-Array Implementation)
//
// Originated : Divya K                                  10-JUNE-2013
//----------------------------------------------------------------------
#include "ObdSharedPoolMgr.h"

//-------------------------------------------------------------------------------
// METHOD      : ObdSharedPoolMgr 
// DESCRIPTION : Constructor
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
ObdSharedPoolMgr<DATA>::ObdSharedPoolMgr():mShPTrace(TRACE_SHP)
{
}

//-------------------------------------------------------------------------------
// METHOD      : ObdSharedPoolMgr 
// DESCRIPTION : Destructor
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
ObdSharedPoolMgr<DATA>::~ObdSharedPoolMgr()
{
}

//-------------------------------------------------------------------------------
// METHOD      : Init 
// DESCRIPTION : Initializer
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
//ShPoolReturnCode ObdSharedPoolMgr::Init(INT32 poolShmKey, INT32 poolShmSize, INT32 poolSemKey, INT32 mspQShmKey, INT32 mspQShmSize, float ageFactor)
ShPoolReturnCode ObdSharedPoolMgr<DATA>::Init(INT32 poolShmKey, INT32 poolShmSize, INT32 spQShmKey, float ageFactor)
{
   mpoolShmKey  = poolShmKey;
   mpoolShmSize = poolShmSize;
   //mpoolSemKey  = poolSemKey;
   mspQShmKey  = spQShmKey;
   mageFactor   = ageFactor;

   if(false == CreateIPC())
      return SHP_INIT_ERR;

   return SHP_NO_ERROR;
}

//-------------------------------------------------------------------------------
// METHOD      : CreateIPC
// DESCRIPTION : 
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
BOOLEAN ObdSharedPoolMgr<DATA>::CreateIPC()
{
   BOOLEAN    lShmCreated = false;

   INT32 shmId = shmget(mpoolShmKey, (mpoolShmSize * sizeof(DATA)), IPC_EXCL|IPC_CREAT|0666);
   if(shmId < 0)
   {
      shmId = shmget(mpoolShmKey, (mpoolShmSize * sizeof(DATA)), 0666);
      if(shmId < 0)
      {
         TERR(mShPTrace, printf("Failed to create shm for key:%d\n", mpoolShmKey););
         return false;
      }
      T(mShPTrace, 
               printf("shared memory created successfully shmid:%d key:%d\n",
               shmId, mpoolShmKey););
   }
   else
   {
      T(mShPTrace, 
               printf("shared memory created successfully shmid:%d key:%d\n",
               shmId, mpoolShmKey););
   }

   mDataNode = (NodeData*) shmat(shmId, 0,0);
   if(mDataNode < 0)
   {
      TERR(mShPTrace, 
               printf("Failed to attach to shared memory shmid:%d key:%d\n",
               shmId, mpoolShmKey););
      return false;
   }
   T(mShPTrace, 
         printf("Successfuly attached to shared memory shmid:%d key:%d\n", 
         shmId, mpoolShmKey););

   cout<<"DATANODE  = "<<mDataNode<<endl;


   //#2
   shmId = shmget(mspQShmKey, (mpoolShmSize * sizeof(NodeQueue)) , IPC_EXCL|IPC_CREAT|0666);
   if(shmId < 0)
   {
      shmId = shmget(mspQShmKey, (mpoolShmSize * sizeof(NodeQueue)), 0666);
      if(shmId < 0)
      {
         TERR(mShPTrace, 
                  printf("Failed to create shm for key:%d\n", mspQShmKey););
         return false;
      }
      lShmCreated = false;
      T(mShPTrace, printf("shared memory created successfully shmid:%d key:%d\n",
               shmId, mspQShmKey););
   }
   else
   {
      lShmCreated = true;
      T(mShPTrace, 
            printf("shared memory created successfully shmid:%d key:%d\n",
            shmId, mspQShmKey););
   }

   mNodeQueueH = (NodeQueueH*) shmat(shmId, 0,0);
   if(mNodeQueueH < 0)
   {
      TERR(mShPTrace, 
               printf("Failed to attach to shared memory shmid:%d key:%d\n",
               shmId, mspQShmKey););
      return false;
   }
   T(mShPTrace, 
         printf("Successfuly attached to shared memory shmid:%d key:%d \n",
         shmId, mspQShmKey););

   mNodeQueue = new NodeQueue;

   mNodeQueue->nodeQueueH = mNodeQueueH;
   mNodeQueue->Indx       = (int*) (mNodeQueueH + 1);

   if(lShmCreated)
   {
      (mNodeQueue->nodeQueueH)->nextIndx = 1;
      (mNodeQueue->nodeQueueH)->lastIndx = 1;
      (mNodeQueue->nodeQueueH)->count    = 0;
   }

   for(int i = 0; i < mpoolShmSize; i++)
   {
      mNodeQueue->Indx[i] = i;
   }
   //#Sem
   pthread_mutex_init(&mShPLock, NULL);

   return true;
}

//-------------------------------------------------------------------------------
// METHOD      : PushReq 
// DESCRIPTION :  
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
ShPoolReturnCode ObdSharedPoolMgr<DATA>::PushReq(DATA& data)
{
   NodeData   *lNData;

   pthread_mutex_lock(&mShPLock);

   if(mNodeQueue->Indx[(mNodeQueue->nodeQueueH)->nextIndx] == 0)
   {
      TERR(mShPTrace, printf("Shared Pool is FULL\n"););
      pthread_mutex_unlock(&mShPLock);
      return SHP_POOL_OVER_FLOW;
   }

   AddAge();

   UINT32 Indx = mNodeQueue->Indx[(mNodeQueue->nodeQueueH)->nextIndx];

   (mNodeQueue->nodeQueueH)->nextIndx++;
   (mNodeQueue->nodeQueueH)->count++;

   
   lNData = &mDataNode[Indx];
   memcpy(lNData, &data, sizeof(NodeData));

   Arrange();

   pthread_mutex_unlock(&mShPLock);

   DisplayShPoolDetails();
   return SHP_NO_ERROR;
}

//-------------------------------------------------------------------------------
// METHOD      : PopReq
// DESCRIPTION : 
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
ShPoolReturnCode ObdSharedPoolMgr<DATA>::PopReq(DATA& data)
{
   INT32    lIndx;

   pthread_mutex_lock(&mShPLock);
   if((mNodeQueue->nodeQueueH)->count == 0)
   {
      TERR(mShPTrace, printf("Shared Pool is EMPTY\n"););
      pthread_mutex_unlock(&mShPLock);
      return SHP_POOL_NO_DATA;
   }

   memcpy(&data, &mDataNode[1], sizeof(NodeData));
   mDataNode[1].age = -1 * mDataNode[1].age;

   Arrange();

   lIndx = (mNodeQueue->nodeQueueH)->nextIndx;
   memset(&mDataNode[lIndx], '\0', sizeof(NodeData));
   (mNodeQueue->nodeQueueH)->count--;
   (mNodeQueue->nodeQueueH)->nextIndx--;

   pthread_mutex_unlock(&mShPLock);
   DisplayShPoolDetails();
   return SHP_NO_ERROR;
}

//-------------------------------------------------------------------------------
// METHOD      : AddAge
// DESCRIPTION : 
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
BOOLEAN ObdSharedPoolMgr<DATA>::AddAge()
{
   for(int it = 1; it <= (mNodeQueue->nodeQueueH)->count; it++)
   {
       mDataNode[it].age = mDataNode[it].age + mageFactor;
   }
   return true;
}

//-------------------------------------------------------------------------------
// METHOD      : Arrange
// DESCRIPTION : 
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
BOOLEAN ObdSharedPoolMgr<DATA>::Arrange()
{
   NodeData   lNodeData;
   INT32      lCount = 0;

   if((mNodeQueue->nodeQueueH)->count == 0)
   {
      TERR(mShPTrace, printf("Shared Pool is EMPTY\n"););
      pthread_mutex_unlock(&mShPLock);
      return SHP_POOL_NO_DATA;
   }

   lCount = (mNodeQueue->nodeQueueH)->count;

   for(int itf = 1; itf <= lCount; itf++)
   {
      for(int its = 1; its <= lCount; its++)
      {
          if(mDataNode[itf].age > mDataNode[its].age)
          {
             memset(&lNodeData, '\0', sizeof(NodeData));
             lNodeData   = mDataNode[itf];
             mDataNode[itf] = mDataNode[its];
             mDataNode[its] = lNodeData;
          }
      }
   }
   return true;
}

//-------------------------------------------------------------------------------
// METHOD      : DisplayShPoolDetails 
// DESCRIPTION : 
// PARAMETER   : none
// RETURN      : none
//-------------------------------------------------------------------------------
template <class DATA>
ShPoolReturnCode ObdSharedPoolMgr<DATA>::DisplayShPoolDetails()
{
   INT32    lCount = 0;

   if((mNodeQueue->nodeQueueH)->count == 0)
   {
      TERR(mShPTrace, printf("Shared Pool is EMPTY\n"););
      pthread_mutex_unlock(&mShPLock);
      return SHP_POOL_NO_DATA;
   }

   lCount = (mNodeQueue->nodeQueueH)->count;

   //for(int lIndx = 1; lIndx <= lCount; lIndx++)
   //{
       printf("################# Shared Pool #################\n");
       printf(" Count  = %d\n", (mNodeQueue->nodeQueueH)->count);
       printf(" NxtIdx = %d\n", (mNodeQueue->nodeQueueH)->nextIndx);
       printf(" LastIdx= %d\n", (mNodeQueue->nodeQueueH)->lastIndx);
       printf(" Size   = %d\n", mpoolShmSize);
       printf("################# Shared Pool #################\n");

       for (int i = 1, j = 0; i < mpoolShmSize && j < lCount; i++, j++)
       {
           printf(" # Element[%d]\n", i);
           printf(" ClientId.................. = %d\n", mDataNode[i].clientId);
           printf(" CampId.................... = %d\n", mDataNode[i].campId);
           printf(" ScheduleId................ = %d\n", mDataNode[i].scheduleId);
           printf(" Priority.................. = %d\n", mDataNode[i].priority);
           printf(" Allocated Time............ = %02d-%02d-%02d %02d:%02d:%02d\n",
                    mDataNode[i].allocatedTime.tm_mday,
                    mDataNode[i].allocatedTime.tm_mon+1,
                    (mDataNode[i].allocatedTime.tm_year+1900)%100,
                    mDataNode[i].allocatedTime.tm_hour,
                    mDataNode[i].allocatedTime.tm_min,
                    mDataNode[i].allocatedTime.tm_sec);
           printf(" Pool Category............. = %d\n", mDataNode[i].poolCategory);
           printf(" Total Channels Allocated.. = %d\n", mDataNode[i].totalchannelsAllocated);
           printf(" ChannelId................. = %d\n", mDataNode[i].channelId);
           printf(" Error Code ............... = %d\n\n", mDataNode[i].errorCode);
           printf(" Age....................... = %f\n\n", mDataNode[i].age);
       }
   //}

   return SHP_NO_ERROR;

}

