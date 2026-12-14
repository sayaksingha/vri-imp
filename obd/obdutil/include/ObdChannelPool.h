// @(#) $Id: ObdChannelPool.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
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
// Originated : Komal Kothari                               Sep 25, 2008
//----------------------------------------------------------------------
#ifndef _OBD_CHANNEL_H
#define _OBD_CHANNEL_H

#include "ObdConstDef.h"
#include "ObdLimits.h"
#include "ObdStructs.h"
#include "IvrStructs.h"
//----------------------------------------------------------------------
// Class: ObdChannelPool
// --------------------
// Class implements the Channel Pool using counting Semaphore
//----------------------------------------------------------------------
class ObdChannelPool
{
   private:
      int mSemId;
      key_t mSemKey;
      int mNumOfChannels;

      BOOLEAN SemInit();
      BOOLEAN ReadConfig();

   public:
      // Interfac to the user of Channel Pool
      BOOLEAN Init (int numOfChannels = 1);

      BOOLEAN GetChannel();
      BOOLEAN FreeChannel();

      void ShowPoolContent();
};

#endif
