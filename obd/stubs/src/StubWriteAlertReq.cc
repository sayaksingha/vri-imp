static const char* id="@(#) $Id: StubWriteAlertReq.cc,v 1.1.4.2 2016/04/12 21:59:58 shijuc Exp $";
//----------------------------------------------------------------
// NAME: StubWriteAlertReq.cc
//
// COPYRIGHT
// BITL -- Copyright (C) 2006 BPL Innovision Technologies Ltd.,
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// BPL Innovision Technologies Ltd.
//
// DESCRIPTION
//
// Originated: Prajwal S
//----------------------------------------------------------------

#include "ObdConstDef.h"
#include "ObdStructs.h"
int main(int argc, char* argv[])
{
int                   lQueueKey = 0;
MsgQueue              lQueue;
INT32                 lQueuePerm = IPC_CREAT | 0666;
int                   lResult;
ObdAlertMsg           lObdAlertMsg;
int                   i=0;

if(argc != 2)
{
   cout << "Usage:" <<endl;
   cout << "<exe> <qkey>" << endl;
   return 1;
}

lQueueKey = atoi(argv[1]);

lResult = lQueue.Create(lQueueKey, lQueuePerm, 1);
printf("Result of stub Queue creation = %d\n",lResult);
if(lResult != Q_SUCCESS)
   return 1;
   printf("****************** Successfully created the Queue %d ************\n", lQueueKey);

   printf("Enter CID AlrtEvent NotiType maxindex \n");
   scanf("%d%d%d%d", &lObdAlertMsg.clientId, &lObdAlertMsg.alert_evt, &lObdAlertMsg.noti_type, &lObdAlertMsg.maxIndex);
  
   printf("enter parmas 1 to 4");   
   scanf("%s%s%s%s", &lObdAlertMsg.param[0], &lObdAlertMsg.param[1],&lObdAlertMsg.param[2],&lObdAlertMsg.param[3]);

   lResult = lQueue.WriteMsg(&lObdAlertMsg, sizeof(lObdAlertMsg), BLOCKING);
   printf("Result of stub Queue write operation = %d\n",lResult);
if(lResult != Q_SUCCESS)
{
   cout << " Queue Write Error " << endl;
   return 1;
}
return 0;
}




