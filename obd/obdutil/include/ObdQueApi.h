// @(#) $Id: ObdQueApi.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
//-----------------------------------------------------------------------
// NAME
// ObdQueApi.h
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
// Originated: Roopa A M                						DATE:24-APR-2013 
//-----------------------------------------------------------------------
#ifndef INCL_OBD_QUE_API_DEF_H
#define INCL_OBD_QUE_API_DEF_H

#include "ObdUtil.h"
#include "ObdConfigApi.h"

class ObdQueApi
{
   public:
      ObdQueApi ();

      ~ObdQueApi ();

      BOOLEAN    Init ();

      BOOLEAN    ReloadConfig ();

      BOOLEAN    ReadPrReq(ObdClientPrInfo&);

      BOOLEAN    SendPrRsp(ObdClientPrInfo& rClientPrRsp, INT16);

      BOOLEAN    WriteToIvr(KernelMsg&);

      BOOLEAN    ReadSchdRsp (ScheduleRsp&, INT16 msgType = 0);

      BOOLEAN    WriteToAlertQueue(ObdAlertMsg &);

	   BOOLEAN    ReadFromAlertQueue (ObdAlertMsg & lAlertMsg);

      BOOLEAN    WriteToGgi (GgiGenMsg & lGgiGenMsg);
   private:
      BOOLEAN    ReadConfig ();

      BOOLEAN    CreateQueues ();

      ObdConfigApi   mObdConfigApi;

      key_t          mScheduleRspQKey;
      key_t          mIvrCallQKey;
      key_t          mClPrQKey;
      key_t          mClPrRspQKey;
      key_t          mAlertQKey;
      key_t          mGgiFrmtrQkey;

      MsgQueue       mSchduleRspQue;
      MsgQueue       mIvrCallQue;
      MsgQueue       mClPrQue;
      MsgQueue       mClPrRspQue;
      MsgQueue       mAlertQue;
      MsgQueue       mGgiFrmtrQue;
};

#endif
