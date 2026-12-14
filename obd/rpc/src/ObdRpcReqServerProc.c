// @(#) $Id: ObdRpcReqServerProc.c,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $
//-----------------------------------------------------------------------------
// NAME           : RwasRpcReqServerProc.c
//
// COPYRIGHT      : TSS -- Copyright (C) 2009 Tayana Software Solutions Pvt Ltd.,
//                  All rights reserved. No part of this computer program
//                  may be used or reproduced in any form by any
//                  means without prior written permission of
//                  Tayana Software Solutions Pvt Ltd.
//
// Originated  : Roopa A M                                     Date:25-JUN-2013
//-----------------------------------------------------------------------------
#include "ObdRpcReq.h"

extern Log              gLog;
extern CTrace           gTrace;

ObdAlertMsg             gBmpAlert;
extern MsgQueue         gAlertSerQue;
extern MsgQueue         gBmpAlertQue;
extern INT16            gMessageLength;

extern TEXT             gProcessName[MAX_PROCESS_NAME];

int * req_q_operation_1_svc(ObdRpcAlertMsg *alertExchanger, struct svc_req *req)
{
	static int       lResult = 1;
	msgQueueError    lQueErr;
	//INT16            lMsgLen;

	memset(&gBmpAlert, 0, sizeof(gBmpAlert));

	T(gTrace, printf("%s: GOT REQUEST FROM CLIENT\n", gProcessName););

	gBmpAlert.clientId = alertExchanger->clientId;
	gBmpAlert.maxIndex = alertExchanger->maxIndex;
	gBmpAlert.alert_evt = alertExchanger->alert_evt;
   gBmpAlert.noti_type = alertExchanger->noti_type;
   memcpy( &gBmpAlert.param, alertExchanger->param, sizeof(gBmpAlert.param));

   T(gTrace, printf(" sizeof(gBmpAlert.param) : %ld\n", sizeof(gBmpAlert.param)););
   T(gTrace, printf(" alertExchanger->param 1 : %s\n", alertExchanger->param[0].str);); 
   T(gTrace, printf(" alertExchanger->param 2 : %s\n", alertExchanger->param[1].str);); 
   T(gTrace, printf(" alertExchanger->param 3 : %s\n", alertExchanger->param[2].str);); 
   T(gTrace, printf(" alertExchanger->param 4 : %s\n", alertExchanger->param[3].str);); 

	gMessageLength = sizeof(gBmpAlert);

   T(gTrace, printf("%s: SERVER - Sending to BMP ALERT Generator - Msg Contents:\n", 
            gProcessName););
   T(gTrace, printf("==============================================\n"););
   T(gTrace,printf("ClientId:%d MaxIndx:%d Evt:%d NotiType:%d\n", 
            gBmpAlert.clientId, gBmpAlert.maxIndex, gBmpAlert.alert_evt, 
            gBmpAlert.noti_type););
   for(int i = 0; i < gBmpAlert.maxIndex; i++)
      printf("%s\n", gBmpAlert.param[i]);
   T(gTrace, printf("==============================================\n"););

   lQueErr = gBmpAlertQue.WriteMsg (&gBmpAlert, gMessageLength, 1, NON_BLOCKING);

   if (lQueErr != Q_SUCCESS)
   {
      gMessageLength = sizeof(gBmpAlert);
      if (false == ObdUtil::HandleQueueWriteError(lQueErr, gBmpAlertQue, &gBmpAlert, 
               gMessageLength,NON_BLOCKING))
      {
         T (gTrace, printf("%s: \33[31mFailed to Write to Queue\33[0m\n", gProcessName););	   
         lResult = 0;
         return &lResult;
      }
   }

   T(gTrace, printf("%s: \33[32mSuccess to Wrote msg BMP Alert Mgr Que\33[0m\n", 
            gProcessName););

   return &lResult;
}
