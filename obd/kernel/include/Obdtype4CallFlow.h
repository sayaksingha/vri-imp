//---------------------------------------------------------------
// NAME      Obdtype4CallFlow.h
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
#ifndef INCL_OBD_TYPE4_CALLFLOW_H
#define INCL_OBD_TYPE4_CALLFLOW_H

#include "ObdStructs.h"
#include "ObdDbManager.h"
#include <stdlib.h>

extern ObdDbManager   gObdDbManager;
class Obdtype4CallFlow
{
   public:
      //Constructor
      Obdtype4CallFlow();
      
      //Destructor
      ~Obdtype4CallFlow();

      //Initialises IvrScheduler Module 

      TEXT    mAudioFileDir[IVR_MAX_XML_FILE_LEN];
      TEXT    mAppPrifix[IVR_MAX_XML_FILE_LEN];
      TEXT    mLibFileDir[IVR_MAX_XML_FILE_LEN];
      TEXT    mGlobalIvrPath[IVR_MAX_XML_FILE_LEN]; 
      TEXT    mCcxmlFileDir[IVR_MAX_XML_FILE_LEN]; 
      TEXT    mMessage[IVR_MAX_XML_FILE_LEN];
      BOOLEAN Init() ;
      BOOLEAN Init(ObdDbManager&) ;
		BOOLEAN ReadRequest();
		BOOLEAN ProcessRequest();
      BOOLEAN writetovxmlFile();
      BOOLEAN ConvertTTS ( ObdCallFlow  &lObdCallFlow, NObdTTSText & lNObdTTSText);
      BOOLEAN ReadSystemCfg();
      BOOLEAN FormatTTSMessage(TEXT *ttsmsg, TEXT *ttsFormatedMsg, INT16 maxLen);
   private:


      BOOLEAN        ReadConfig() ;
      
      UINT32         mTotalCount;
      UINT8          mRepromptRequired;
      UINT8          mDtmfTimeout;
      
      ObdCallFlow    mObdCallFlow;   
      ObdCallFlow    mObdCallFlowParams[OBD_NO_OF_FLOW_RECORDS];   
      ObdCallFlow    mTempCallFlow;
};

#endif
