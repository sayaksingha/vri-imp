// @(#) $Id: ObdClientPrMgr.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdClientPrMgr.h
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : Divya K                                   24-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CL_PR_DEF_H
#define INCL_OBD_CL_PR_DEF_H

#include "ObdConstDef.h"
#include "ObdLimits.h"
#include "ObdStructs.h"
#include "IvrStructs.h"
#include "ObdConfigApi.h"
#include "ObdQueApi.h"
#include "ObdShmReservedPool.h"
#include "ObdShmSharedPool.h"
#include "ObdChannelPool.h"

#include <sys/timeb.h>
#include <queue>
#include <vector>


class ObdClientPrMgr
{
   public:
      
      ObdClientPrMgr();

      ~ObdClientPrMgr();

      BOOLEAN   Init();

      BOOLEAN   ReadandProcessReq();

      BOOLEAN   ProcessReq(ObdClientPrInfo&);

      BOOLEAN   GetReq(ObdClientPrInfo&);

      BOOLEAN   PutReq();

   private:

      ObdConfigApi         mObdConfigApi;

      ObdQueApi            mObdQueApi;

      ObdClientPrInfo      mObdClientPrInfo;

      ObdShmReservedPool   mResPool;

      ObdShmSharedPool     mSharePool;

      ObdChannelPool       mObdChannelPool;
      /*ObdResPq            mRsvQ;
      ObdPq               mShrQ;*/

};

#endif
