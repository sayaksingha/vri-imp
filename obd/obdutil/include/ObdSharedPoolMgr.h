// @(#) $Id: ObdSharedPoolMgr.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdSharedPoolMgr.h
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
// Originated : Divya K                                  07-JUNE-2013
//----------------------------------------------------------------------
#ifndef _OBD_SHARED_POOL_MGR_H
#define _OBD_SHARED_POOL_MGR_H

#include "Types.h"
#include "ObdStructs.h"
#include "ObdLimits.h"

enum  ShPoolReturnCode
{
   SHP_NO_ERROR        = 0,
   SHP_INIT_ERR        = 1,
   SHP_POOL_NO_DATA    = 2,
   SHP_POOL_OVER_FLOW  = 3
};

struct NodeQueueH
{
   INT32  nextIndx;
   INT32  lastIndx;
   INT32  count;
};

struct NodeQueue
{
   NodeQueueH*   nodeQueueH;
   int*           Indx;
};

typedef ObdClientPrInfo NodeData;

template <class DATA>
class ObdSharedPoolMgr 
{
   public:

      ObdSharedPoolMgr();

      ~ObdSharedPoolMgr();

      //ShPoolReturnCode   Init(INT32 poolShmKey, INT32 poolShmSize, INT32 poolSemKey, INT32 spQShmKey);
      ShPoolReturnCode   Init(INT32 poolShmKey, INT32 poolShmSize, INT32 spQShmKey, float ageFactor);

      ShPoolReturnCode   PushReq(DATA& data );

      ShPoolReturnCode   PopReq(DATA& data );

      ShPoolReturnCode   DisplayShPoolDetails();

   protected:

      CTrace        mShPTrace;
      NodeData      *mDataNode;
      NodeQueueH    *mNodeQueueH;
      NodeQueue     *mNodeQueue;

      BOOLEAN       CreateIPC();

      BOOLEAN       AddAge();

      BOOLEAN       Arrange();

      //BOOLEAN       Lock();

      //BOOLEAN       UnLock();

      key_t         mpoolShmKey;
      key_t         mspQShmKey;
      key_t         mpoolSemKey;

      INT32         mpoolShmSize;
      INT32         mSemId;

      float         mageFactor;

      pthread_mutex_t         mShPLock;

};

#include "ObdSharedPoolMgr.tcc"

#endif


