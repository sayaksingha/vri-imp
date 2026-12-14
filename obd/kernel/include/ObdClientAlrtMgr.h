// @(#) $Id: ObdClientAlrtMgr.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//---------------------------------------------------------------
// NAME      ObdClientAlrtMgr.h
//
// COPYRIGHT
// BITL -- Copyright (C) 2001 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
// CLASS TYPE
//  concrete
//
// DESCRIPTION
// Originated : Roopa A M                          Date:01/7/2013
//----------------------------------------------------------------
#ifndef __OBDCLIENTALRTMGR_H
#define __OBDCLIENTALRTMGR_H

#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdConstDef.h"
#include "ObdDbManager.h"
#include "ObdThrottleMgr.h"

class  ObdClientAlrtMgr
{
   public:
	   
      ObdClientAlrtMgr();

      ~ObdClientAlrtMgr();

      BOOLEAN Init();

		void    DeInit();
		
      BOOLEAN FetchInfo(ObdClientInfo & lClientInfo);

      BOOLEAN ProcessAlert(ObdClientInfo & lClientInfo);

   private:
      //---------------------------------------------------
      BOOLEAN CreateQueues();

      BOOLEAN ReadConfig();

      BOOLEAN ReloadConfig();

      //------------ Client Alert ------------------------
      BOOLEAN HandleThresholdAlrt(ObdClientInfo &);

      BOOLEAN HandleQuotaAddAlrt(ObdClientInfo &);

      BOOLEAN HandleAccountCreateAlrt(ObdClientInfo &);

      BOOLEAN HandleAccountRenewAlrt(ObdClientInfo &);

      BOOLEAN HandleAccountExpiryAlrt(ObdClientInfo &);

      BOOLEAN HandleAccountDeleteAlrt(ObdClientInfo &);

      BOOLEAN HandleQuotaResetInterval(ObdClientInfo &);

      //------------ Send   Alert ------------------------
      BOOLEAN SendAlert(ObdClientInfo &, ObdAlertMsg &);

      //---------------------------------------------------
      ObdQueApi      mObdQueApi;
      ObdDbManager   mObdDbMgr;
      ObdThrottleMgr mThrottleMgr;
      ObdConfigApi   mObdCfgApi;
};

#endif
