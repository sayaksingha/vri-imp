static const char *id = "@(#) $Id: ObdShmReservedPool.cc,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $";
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

#include <stdio.h>
#include <stdlib.h>                  
#include "ObdShmReservedPool.h"       

extern TEXT gProcessName[];

//----------------------------------------------------------------------
// METHOD NAME : CreateShm
// DESCRIPTION : Create the Shared Memory and Attach the datamember to it.
// PARAMETERS  : size
// RETURN      : queueADT
//----------------------------------------------------------------------
queueADT ObdShmReservedPool::CreateShm(int size)
{
   queueADT queue;

   TEXT        lLogText[MAX_LOG_TEXT_LEN];

   mShmId = shmget((key_t) mShmKey, size,
         IPC_EXCL|IPC_CREAT | IPC_PERM);

   if (mShmId < 0)
   {
      T(gTrace, printf("%s: Shared Memory Already Exists\n", gProcessName););

      //Get Shared memory Id
      mShmId = shmget((key_t) mShmKey, size, IPC_PERM);
      if (mShmId < 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Failed To Create Shared Memory With Key:%d",
               mShmKey);
         TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         return NULL;
      }

      mFlagExistingShm = true;
   }

   T(gTrace, printf("%s: ShmId:%d Key:%d Shared Memory Created Successfully\n",
            gProcessName,  mShmId, mShmKey););

   queue = (queueADT) shmat(mShmId, (queueADT) 0, 0);

   if (queue == NULL)
   {
      TERR(gTrace, printf("%s: ShmId:%d Key:%d Failed To Attach Shared Memory\n",
               gProcessName, mShmId, mShmKey););
      return NULL;
   }

   T(gTrace, printf("%s: Shared Memory Attach Success\n", gProcessName););

   if(mFlagExistingShm == false)
   {
      // Reseting the Shared Memory.
      memset(queue, 0, size);
   }
   return queue;
}

//----------------------------------------------------------------------
// METHOD NAME : QueueCreate
// DESCRIPTION : Create the Element Pool Queue in Shared Memorych.
// PARAMETERS  : size
// RETURN      : queueADT
//----------------------------------------------------------------------
queueADT ObdShmReservedPool::QueueCreate(int size)
{
   queueADT queue;
  
   queue = this->CreateShm(size);

   if (queue == NULL) {
      TERR(gTrace, printf("%s: Insufficient Memory for Reserved Pool.\n", gProcessName););
      return NULL; 
   }

   if(!mFlagExistingShm)
   {
      queue->front = 0;
      queue->count = 0;
   }
   return queue;
}

//----------------------------------------------------------------------
// METHOD NAME : QueueDestroy
// DESCRIPTION : Free the Element Pool.
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
void ObdShmReservedPool::QueueDestroy(queueADT queue)
{
   Lock();
   free(queue);
   UnLock();
}

//----------------------------------------------------------------------
// METHOD NAME : EnQueue
// DESCRIPTION : Fundamental queue operation that enter elements in pool
// PARAMETERS  : queue, element
// RETURN      : EnumQueueError
//----------------------------------------------------------------------
EnumQueueError ObdShmReservedPool::EnQueue(queueADT queue, queueElementT element)
{
   int newElementIndex;

   if (this->QueueIsFull(queue)) {
      TERR(gTrace, printf("%s: QueueEnter on Full Queue.\n", gProcessName););
      return ERROR_FULL_QUEUE; 
   }

   Lock();
   // Calculate index at which to put next element.
   newElementIndex = (queue->front + queue->count)
      % queue->poolSize;

   queue->contents[newElementIndex].clientId               = element.clientId;
   queue->contents[newElementIndex].priority               = element.priority;
   queue->contents[newElementIndex].allocatedTime          = element.allocatedTime;
   queue->contents[newElementIndex].poolCategory           = element.poolCategory;
   queue->contents[newElementIndex].totalchannelsAllocated = element.totalchannelsAllocated;
   queue->contents[newElementIndex].campId                 = element.campId;
   queue->contents[newElementIndex].channelId              = element.channelId;
   queue->contents[newElementIndex].errorCode              = element.errorCode;

   queue->count++;
   UnLock();
   //T(gTrace, printf("%s: element added to pool : %d\n", gProcessName, element););
   return NO_ERROR_QUEUE;
}

//----------------------------------------------------------------------
// METHOD NAME : DeQueue
// DESCRIPTION : Fundamental queue operation that deletes element from 
//               the element pool
// PARAMETERS  : queue
// RETURN      : EnumQueueError, element
//----------------------------------------------------------------------
EnumQueueError ObdShmReservedPool::DeQueue(queueADT queue, queueElementT &oldElement)
{
   if (this->QueueIsEmpty(queue)) {
      //TERR(gTrace, printf("%s: QueueDelete on Empty Queue.\n", gProcessName););
      return ERROR_EMPTY_QUEUE;
   }

   Lock();
   // Save the element so we can return it. 
   oldElement = queue->contents[queue->front];

   // Advance the index of the front, making sure it wraps around the array properly.
   queue->front++;
   queue->front %= queue->poolSize;

   queue->count--;
   UnLock();
   return NO_ERROR_QUEUE;
}

//----------------------------------------------------------------------
// METHOD NAME : QueueIsEmpty
// DESCRIPTION : These return a true, if queue is empty else false value 
// PARAMETERS  : queue
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::QueueIsEmpty(queueADT queue)
{
   return (queue->count <= 0);
}

//----------------------------------------------------------------------
// METHOD NAME : QueueIsFull
// DESCRIPTION : These return a true, if queue is full else false value 
// PARAMETERS  : queue
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::QueueIsFull(queueADT queue)
{
   return (queue->count >= queue->poolSize);
}

//----------------------------------------------------------------------
// METHOD NAME : Init
// DESCRIPTION : Create Reserved Pool and attaches it to shared memory 
// PARAMETERS  : ShmKey
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::Init()
{
   CfgRead    lCfgRead (gProcessName);
   TEXT       lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   if (lCfgRead.CfgInit (OBD_IPC_CFG) != true)
   {
      TERR (gTrace, printf ("%s: Could not open file %s\n",
               gProcessName, OBD_IPC_CFG););
      gLog.GenerateLog (GSYS09, OBD_IPC_CFG);
      return false;
   }

   if (CFG_OK != lCfgRead.GetConfigNum ("SHM_RESERVED_POOL_KEY", mShmKey,
                                         MIN_SHM_KEY, MAX_SHM_KEY))
   {
      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Config read failed for %s. File:%s.",
            "SHM_RESERVED_POOL_KEY", OBD_IPC_CFG);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      lCfgRead.CfgDeInit ();
      return false;
   }
   else
   {
      T (gTrace, printf ("%s: SHM_RESERVED_POOL_KEY = %d\n",
               gProcessName, mShmKey););
   }
   lCfgRead.CfgDeInit ();

   // Initialize member variables
   //mShmKey          = shmKey;
   mFlagExistingShm = false;

   if(false == this->SemInit())
      return false;

   Lock();
   mResPool = this->QueueCreate(sizeof(queueCDT));

   UnLock();
   if (mResPool == NULL)
   {
      return false;
   }

   if(mFlagExistingShm)
   {
      T(gTrace, printf("%s: Reserved Pool is shared with another process.\n",
               gProcessName););
   }
   else
   {
      //mResPool->poolSize = sizeof(queueElementT) * MAX_QUEUE_SIZE;
      mResPool->poolSize = MAX_QUEUE_SIZE;
      T(gTrace, printf("%s: Reserved Pool Size : %d\n", gProcessName, 
               mResPool->poolSize););
   }
   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : GetFromPool
// DESCRIPTION : Get the front request from Reserved pool 
// PARAMETERS  : NONE
// RETURN      : BOOLEAN and element, if true
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::GetFromPool(queueElementT &element)
{
   if ( NO_ERROR_QUEUE != this->DeQueue(mResPool, element))
      return false;

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : AddToPool
// DESCRIPTION : Add to Reserved Pool  
// PARAMETERS  : element
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::AddToPool(queueElementT element)
{
   if(NO_ERROR_QUEUE != this->EnQueue(mResPool, element))
      return false;

   return true;
}

//----------------------------------------------------------------------
// METHOD NAME : ShowPoolContent
// DESCRIPTION : Display the Reserved pool Data 
// PARAMETERS  : element
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
void ObdShmReservedPool::ShowPoolContent()
{
   printf("################# Reserved Pool #################\n");
   printf(" Front = %d\n", mResPool->front);
   printf(" Count = %d\n", mResPool->count);
   printf(" Size  = %d\n", mResPool->poolSize);
   printf("################# Reserved Pool #################\n");

   //for (int i = mResPool->front ; i < (mResPool->count + mResPool->front); i++)
   for (int i = mResPool->front, j = 0; i < mResPool->poolSize && j <= mResPool->count; i++, j++)
   {
      printf(" # Element[%d]\n", (i - mResPool->front));
      printf(" ClientId.................. = %d\n", mResPool->contents[i].clientId);
      printf(" Priority.................. = %d\n", mResPool->contents[i].priority);
      printf(" Allocated Time............ = %02d-%02d-%02d %02d:%02d:%02d\n", 
               mResPool->contents[i].allocatedTime.tm_mday, 
               mResPool->contents[i].allocatedTime.tm_mon+1,
               (mResPool->contents[i].allocatedTime.tm_year+1900)%100, 
               mResPool->contents[i].allocatedTime.tm_hour,
               mResPool->contents[i].allocatedTime.tm_min,
               mResPool->contents[i].allocatedTime.tm_sec);
      printf(" Pool Category............. = %d\n", mResPool->contents[i].poolCategory);
      printf(" Total Channels Allocated.. = %d\n", mResPool->contents[i].totalchannelsAllocated);
      printf(" CampId.................... = %d\n", mResPool->contents[i].campId);
      printf(" ChannelId................. = %d\n", mResPool->contents[i].channelId);
      printf(" Error Code ............... = %d\n\n", mResPool->contents[i].errorCode);
   }

   printf("################# Reserved Pool #################\n");
   printf(" Front = %d\n", mResPool->front);
   printf(" Count = %d\n", mResPool->count);
   printf(" Size  = %d\n", mResPool->poolSize);
   printf("################# Reserved Pool #################\n");
}

//----------------------------------------------------------------------
// METHOD      : SemInit
// DESCRIPTION : Initializes the Semaphore for Reserved Pool 
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::SemInit()
{
   // Create the Semapore
   mSemId = semget(mShmKey, 1, IPC_PERM|IPC_CREAT);
   if (-1 == mSemId)
   {
      TERR(gTrace, printf("%s : Semaphore Creation (Key:%d) - Failed.\n",
               gProcessName, mShmKey););
      return false;
   }
   T(gTrace, printf("%s : Semaphore Creation (Key:%d SemID:%d) - Success.\n",
            gProcessName, mShmKey, mSemId););

   return true;
}

//----------------------------------------------------------------------
// METHOD      : Lock
// DESCRIPTION : Lock the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::Lock()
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
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "LockComm: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }
   lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
   if (-1 == lReturnVal)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "LockComm: SemLock failed (SemId:%d) RetVal=%d, Error=%d", mSemId, lReturnVal, errno);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   T(gTrace, printf("%s : Lock Comm (SemId:%d) - Success.\n", gProcessName, mSemId););
   return true;
}

//----------------------------------------------------------------------
// METHOD      : UnLock
// DESCRIPTION : UnLock the Semaphore for Sequence Operation
// PARAMETERS  : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdShmReservedPool::UnLock()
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
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "UnLockComm: SemId=0 ERROR");
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }

   lReturnVal = semop(mSemId, &lsemLocker[0], lnsops);
   if (-1 == lReturnVal)
   {
      snprintf(lLogText, MAX_LOG_TEXT_LEN, "UnLockComm: SemUnLock failed (SemId:%d)", mSemId);
      TERR(gTrace, printf("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog(GSYS04, lLogText);

      SemInit();

      return false;
   }
   T(gTrace, printf("%s : UnLock Layer (SemId:%d) - Success.\n", gProcessName, mSemId););
   return true;
}

