#include "IvrStructs.h"

int main(int argc, char* argv[])
{
   int                   lQueueKey = 0;
 /*  UINT32                scheduleId;
   EnumScheduleStatus    status;
   time_t                connectTime;
   time_t                answerTime;
   time_t                disconnectTime;
   UINT8                 errorCode;*/
   ScheduleRsp           qMsg;
   MsgQueue              lQueue;
   int                   lResult;
   INT32                 lQueuePerm = IPC_CREAT | 0666;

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
   printf("****************** Successfully created the stub Queue ************\n");

   printf("Enter scheduleId and status\n");
   scanf ("%ld %d", &qMsg.scheduleId, &qMsg.status);
   printf("Please enter connectTime, answerTime, disconnectTime, errorCode\n");
   scanf("%d %d %d %d",(long int)&qMsg.connectTime, &qMsg.answerTime, (long int)&qMsg.disconnectTime, &qMsg.errorCode);

   //Write to Queue
   lResult = lQueue.WriteMsg(&qMsg,sizeof(qMsg),BLOCKING);
   printf("Result of stub Queue write operation = %d\n",lResult);
   if(lResult != Q_SUCCESS)
   {
      cout << " Queue Write Error " << endl;
      return 1;
   }



}

