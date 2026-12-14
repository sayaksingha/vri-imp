//---------------------------------------------------------------
// NAME      IvrVxmlCallFlow.h
//
// COPYRIGHT
// BITL -- Copyright (C) 2001 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
//
// DESCRIPTION
//
// Originated : Vijay M                         Date: 17-MAY-2013
//---------------------------------------------------------------
#ifndef INCL_IVR_VXML_CALLFLOW_H
#define INCL_IVR_VXML_CALLFLOW_H

#include "IvrQueApi.h"
#include "IvrUtil.h"
#include "IvrStructs.h"
#include "IvrConfigApi.h"
#include "IvrDbManager.h"

class IvrVxmlCallFlow 
{
   public:
      //Constructor
      IvrVxmlCallFlow();
      
      //Destructor
      ~IvrVxmlCallFlow();

      //Initialises IvrScheduler Module 
      BOOLEAN Init() ;
      TEXT    mAudioFileDir[IVR_MAX_XML_FILE_LEN];
      TEXT    mAppPrifix[IVR_MAX_XML_FILE_LEN];

		BOOLEAN ReadRequest();
		
		BOOLEAN ProcessRequest();
		
		BOOLEAN ReadResponse();

		BOOLEAN ProcessResponse();
		

   private:

      BOOLEAN        ReadConfig() ;

      IvrConfigApi   mIvrConfigApi;
      IvrDbManager   mIvrDbManager;

      UINT32         mTotalCount;
};

#endif
