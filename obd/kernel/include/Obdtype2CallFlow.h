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
#ifndef INCL_OBD_TYPE2_CALLFLOW_H
#define INCL_OBD_TYPE2_CALLFLOW_H

#include "ObdStructs.h"
#include "ObdDbManager.h"
#include <stdlib.h>

extern ObdDbManager   gObdDbManager;
class Obdtype2CallFlow 
{
   public:
      //Constructor
      Obdtype2CallFlow();
      
      //Destructor
      ~Obdtype2CallFlow();

      //Initialises IvrScheduler Module 

      TEXT    mAudioFileDir[IVR_MAX_XML_FILE_LEN];
      TEXT    mAppPrifix[IVR_MAX_XML_FILE_LEN];
      TEXT    mLibFileDir[IVR_MAX_XML_FILE_LEN];
      TEXT    mCcxmlFileDir[IVR_MAX_XML_FILE_LEN];

      BOOLEAN ReadRequest();
      BOOLEAN ProcessRequest();
      BOOLEAN writetovxmlFile();
      BOOLEAN Init() ;
      BOOLEAN Init(ObdDbManager &) ;


   private:

      BOOLEAN        ReadConfig() ;

      UINT32         mTotalCount;

      ObdCallFlow    mObdCallFlow;   
      ObdCallFlow    mObdCallFlowParams[OBD_NO_OF_FLOW_RECORDS];   
      ObdCallFlow    mTempCallFlow;
};

#endif
