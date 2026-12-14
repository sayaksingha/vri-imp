#include "ObdStructs.h"
TEXT gProcessName[MAX_PROCESS_NAME + 1] = "";
int main(int argc, char* argv[])
{
   int                   lQueueKey = 0;
   ObdAlertMsg           lMsg;
   MsgQueue              lQueue;
   int                   lResult;
   INT32                 lQueuePerm = IPC_CREAT | 0666;
   msgQueueError         lQueErr;

   strcpy(gProcessName, basename(argv[0]));
   if(argc != 3)
   {
      cout << "Usage:" <<endl;
      cout << "<exe> <qkey> <Entry/Exit Indication (0 or 1)>" << endl;
      return 1;
   }

   lQueueKey = atoi(argv[1]); //Queue key

   // create the Queue
   lResult = lQueue.Create(lQueueKey, lQueuePerm, 1);
   printf("Result of stub Queue creation = %d\n",lResult);
   if(lResult != Q_SUCCESS)
      return 1;
   printf("****************** Successfully created the Alert Queue ***************\n");
   
   while(1)
   {
   INT16 lMsgLen =   sizeof (ObdAlertMsg);
   lQueErr = lQueue.ReadMsg (&lMsg, lMsgLen, 0, BLOCKING);
   if (lQueErr != Q_SUCCESS)
   {
      printf ("%s: AlertMsg: ErrNo:%d  ErrText:%s\n", gProcessName, errno, strerror(errno));
     // IvrUtil::HandleQueueReadError (lQueErr, gIsupDecReqQue);
      return false;
   }
   TEXT lType[10] = "";
   if(lMsg.noti_type == OBD_ALERT_NONE)
      strcpy(lType, "NONE");
   if(lMsg.noti_type == OBD_ALERT_SMS)
      strcpy(lType, "SMS");
   else if(lMsg.noti_type == OBD_ALERT_MAIL)
      strcpy(lType, "EMAIL");
   else if(lMsg.noti_type == OBD_ALERT_IVR)
      strcpy(lType,"IVR");

   printf("%s: Read AlertMsg Successfull\n", gProcessName);
   printf("%s: ClientId : %d AlertEvent : %d NotificationType : %d[%s] MaxIndex : %d ClientName : %s\n", gProcessName, lMsg.clientId, lMsg.alert_evt, lMsg.noti_type, lType, lMsg.maxIndex, lMsg.param);

   for(int i=0;i<lMsg.maxIndex;i++)
   {
   printf("Param%d : %s\n", i+1, lMsg.param[i]);
   }

   }
}


