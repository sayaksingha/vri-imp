// @(#) $Id: ObdPriorityInt.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdPriorityInt.h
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
// Originated : Roopa A M                                 28-MAY-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CHANNL_API_DEF_H
#define INCL_OBD_CHANNL_API_DEF_H

#include "ObdConstDef.h"
#include "ObdLimits.h"
#include "ObdStructs.h"
#include "IvrStructs.h"
#include "ObdConfigApi.h"
#include "ObdQueApi.h"

#define  MAX_KEY_SIZE    20

class ObdPriorityInt
{
   public:

      ObdPriorityInt();

      ~ObdPriorityInt();

      BOOLEAN Init();

      UINT8   ProcessChannMgmtReq(ObdClientTptInfo &, UINT32&);

   private:
      BOOLEAN  ReadConfig ();

      BOOLEAN  CreateMsgQ ();

      BOOLEAN  TxRequest(ObdClientPrInfo &, long int &);

      BOOLEAN  RxResponse(UINT16 lMsgType, ObdClientPrInfo &, modeOption &);

      //---------------------------------
      key_t  reqMsgQKey;
      key_t  rspMsgQKey;

      MsgQueue reqQ;
      MsgQueue rspQ;
};

#endif
