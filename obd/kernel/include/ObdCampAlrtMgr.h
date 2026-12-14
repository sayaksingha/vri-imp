// @(#) $Id: ObdCampAlrtMgr.h,v 1.1.4.3 2016/04/12 21:59:52 shijuc Exp $
//---------------------------------------------------------------
// NAME      ObdCampAlrtMgr.h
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
#ifndef __OBDCAMPALRTMGR_H
#define __OBDCAMPALRTMGR_H

#include "ObdUtil.h"
#include "ObdQueApi.h"
#include "ObdConstDef.h"
#include "ObdDbManager.h"

class  ObdCampAlrtMgr
{
   public:
	   
      ObdCampAlrtMgr();

      ~ObdCampAlrtMgr();

      BOOLEAN Init();

		void    DeInit();
		
      BOOLEAN FetchInfo(ObdCampInfo & lCampInfo);

      BOOLEAN ProcessAlert(ObdCampInfo & lCampInfo);

   private:
      //---------------------------------------------------
      BOOLEAN CreateQueues();

      BOOLEAN ReadConfig();

      BOOLEAN ReloadConfig();

      //------------ Camp Alert ---------------------------
      BOOLEAN HandleCampPercentAlrt (ObdCampInfo &);

      BOOLEAN HandleCampCompleted (ObdCampInfo &);

      BOOLEAN HandleCampStopped (ObdCampInfo &);

      BOOLEAN HandleCampPaused (ObdCampInfo &);

      //------------ Send   Alert ------------------------
      BOOLEAN SendAlert(ObdCampInfo &, ObdAlertMsg &);

      //---------------------------------------------------
      ObdQueApi      mObdQueApi;
      ObdDbManager   mObdDbMgr;
      ObdConfigApi   mObdCfgApi;
};

#endif
