// @(#) $Id: ObdThrottleMgr.h,v 1.1.4.3 2016/04/12 21:59:56 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdThrottleMgr.h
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
#ifndef INCL_OBD_THROTTLE_MGR_DEF_H
#define INCL_OBD_THROTTLE_MGR_DEF_H

#include "ObdConstDef.h"
#include "ObdLimits.h"
#include "ObdStructs.h"
#include "IvrStructs.h"
#include "ObdConfigApi.h"
#include "ObdPriorityInt.h"

#define  OBD_TPT_MAX_KEY_SIZE    20
#define  OBD_TPT_RESERVED        0
#define  OBD_TPT_POOLED          1

#define  RESERVED_TPT            mObdSystemTptInfo[OBD_TPT_RESERVED]
#define  POOLED_TPT              mObdSystemTptInfo[OBD_TPT_POOLED]

typedef HashTable<TEXT, OBD_TPT_MAX_KEY_SIZE, ObdClientTptInfo> ObdClientTptInfoHash;
//typedef HashTable<TEXT, OBD_TPT_MAX_KEY_SIZE, UINT32> ObdChannelInfoHash;

class ObdThrottleMgr
{
   public:

      ObdThrottleMgr();

      ~ObdThrottleMgr();

      const char*    GetVersion();

      BOOLEAN        Init();

      BOOLEAN        InsertClientThrottleInfo(UINT32, ObdClientTptInfo&, BOOLEAN lReload = false);

      BOOLEAN        InitClientChannelInfo();

      INT32          AllocateChannel(UINT32 ClientId, UINT32 CampId);
      
      INT32          AllocateChannel(UINT32 ClientId, UINT32 CampId, ObdClientTptInfo& lObdTptInfo);

      INT32          DisllocateChannel(UINT32 ClientId, UINT32, UINT32);

      BOOLEAN        GetThrottleInfo(UINT32 ClientId, ObdClientTptInfo& ObdTptInfo);

      BOOLEAN        RefreshTpt();

      BOOLEAN        DisplayHashTable();

      BOOLEAN        DeleteTptInfo(UINT32&);

   private:

     BOOLEAN         CreateIPC();

     BOOLEAN         SemInit();

     BOOLEAN         Lock();

     BOOLEAN         UnLock();

     BOOLEAN         UpdateChannelInfo(UINT32  Channel, UINT32 );

     BOOLEAN         UploadThrottleInfo(UINT32 ClientId, ObdClientTptInfo&);

     BOOLEAN         UpdateRcpInfo();

     BOOLEAN         UpdateScpInfo();

     INT16           GetReqPending(UINT32 ClientId);

     INT32           _AllocateChannel(UINT32 ClientId, UINT32 CampId, ObdClientTptInfo& lObdTptInfo);

     INT32           _DisllocateChannel(UINT32 ClientId, UINT32, UINT32, ObdClientTptInfo& lObdTptInfo);

     INT32           mChannel;

     ObdConfigApi    mObdConfigApi;

     ObdPriorityInt  mObdChannelApi;

     UINT32          mMaxShmSize;

     int             mSemId;

     //ObdThrottleInfo         *mObdClientThrottleInfo;
     ObdClientTptInfo        *mObdSystemTptInfo;
     ObdClientTptInfo        *mpObdClientTptHashInfo;

     ObdClientTptInfoHash    mObdClientTptInfoHash;

     //ObdChannelInfoHash      mObdChannelInfoHash;

     TEXT*                   mpHashClientTptMem;
     TEXT*                   mpHashClientChannelMem;

};

#endif
