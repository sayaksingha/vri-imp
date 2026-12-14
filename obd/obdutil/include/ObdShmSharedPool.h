// @(#) $Id: ObdShmSharedPool.h,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdShmSharedPool.h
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
#ifndef _OBD_SHARED_POOL_H
#define _OBD_SHARED_POOL_H

#include "Types.h"
#include "ObdStructs.h"
#include "ObdLimits.h"
#include "ObdSharedPoolMgr.h"
#include "ObdConfigApi.h"

class ObdShmSharedPool
{
   public:

      ObdShmSharedPool();

      ~ObdShmSharedPool();

      BOOLEAN   Init();

      BOOLEAN   ReadConfig();

      BOOLEAN   AddToPool(ObdClientPrInfo& lObdClientPrInfo);

      BOOLEAN   GetFromPool(ObdClientPrInfo& lObdClientPrInfo);

      BOOLEAN   ShowPoolContent();
      
   private:

      key_t               mPoolShmKey;
      key_t               mShQShmKey;

      INT32               mPoolShmSize;

      ObdClientPrInfo     mClientPrInfo;
      ObdConfigApi        mObdConfigApi;

      ObdSharedPoolMgr<struct ObdClientPrInfo> mShPoolMgr;
};

#endif
