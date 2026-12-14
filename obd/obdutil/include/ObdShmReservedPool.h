// @(#) $Id: ObdShmReservedPool.h,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// RplnApi.h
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
// Originated :                                          04-JUNE-2013
//----------------------------------------------------------------------
#ifndef _OBD_RESERVE_POOL_H
#define _OBD_RESERVE_POOL_H

#include "Types.h"
#include "ObdStructs.h"
#include "ObdLimits.h"
//----------------------------------------------------------------------
// Constants 
// ---------
// ERROR_*   These signal error conditions in queue functions
//           and are used as exit codes for the program.
//----------------------------------------------------------------------
enum EnumQueueError
{
   NO_ERROR_QUEUE = 0,
   ERROR_EMPTY_QUEUE = 1,
   ERROR_FULL_QUEUE = 2,
   ERROR_QUEUE = 3,
   ERROR_MEMORY = 4
};

//----------------------------------------------------------------------
// Type: queueElementT
// -------------------
// This is the type of objects held in the queue.
//----------------------------------------------------------------------
typedef struct ObdClientPrInfo queueElementT;

//----------------------------------------------------------------------
// Constants
// ---------
// MAX_QUEUE_SIZE = Largest number of items queue can hold.
//----------------------------------------------------------------------
#define MAX_QUEUE_SIZE  5000

//----------------------------------------------------------------------
// struct queueCDT gives the implementation of a queue.
// It holds the information that we need for each queue.
//----------------------------------------------------------------------
struct queueCDT
{
   queueElementT contents[MAX_QUEUE_SIZE];
   int front;
   int count;
   int poolSize;
   int minDlgId;
   int maxDlgId;
};

//----------------------------------------------------------------------
// Type: queueADT
// --------------
// The actual implementation of a queue is completely
// hidden.  Client will work with queueADT which is a
// pointer to underlying queueCDT.
//----------------------------------------------------------------------
typedef struct queueCDT *queueADT;

//----------------------------------------------------------------------
// Class: ObdShmReservedPool 
// --------------------
// Class implements the Dialog Pool in Shared Memory
//  Uses Queue for dialog allocation
//----------------------------------------------------------------------
class ObdShmReservedPool 
{
   private:
      queueADT mResPool;
      int mShmKey;
      int mShmId;
      int mSemId;

      BOOLEAN mFlagExistingShm;

      EnumQueueError EnQueue (queueADT queue, queueElementT element);
      EnumQueueError DeQueue (queueADT queue, queueElementT & element);

      BOOLEAN QueueIsEmpty (queueADT queue);
      BOOLEAN QueueIsFull (queueADT queue);

      BOOLEAN SemInit();
      BOOLEAN Lock();
      BOOLEAN UnLock();

      queueADT QueueCreate (int size);

      void QueueDestroy (queueADT queue);

      queueADT CreateShm (int size);

   public:
      // Interfac to the user of Reserved Pool
      //BOOLEAN Init (int ShmKey, int minDlgId = 1, int maxDlgId = 1);
      BOOLEAN Init ();

      BOOLEAN GetFromPool (queueElementT &);

      BOOLEAN AddToPool (queueElementT);

      void ShowPoolContent();
};

#endif
