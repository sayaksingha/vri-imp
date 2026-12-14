#include <iostream>
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "ObdStructs.h"
#include "IvrStructs.h"
#include "ObdUtil.h"

Log              gLog;
CTrace           gTrace ("TRACE_OBD_SEND_RSP");
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];


int main(int argc, char **argv)
{
   key_t           ReqQKey;
   key_t           RspQKey;
   MsgQueue        ReqQ;
   MsgQueue        RspQ;

   UINT32          ErrCode;
   UINT32          refNum;
   INT16           DelayTime;
   msgQueueError   lQueErr;

   ScheduleReq     lScheduleReq;
   ScheduleRsp     lScheduleRsp;

   INT16           lMsgLen;
   INT16           lRspMsgLen;
   INT16           lMsgType;

   if(argc != 6)
   {
      printf("Usage: <exe> <RcvQKey> <RspQKey> <ErrCode> <Delay> <refNumStar>\n");
      return 0;
   }

   ReqQKey   = atoi(argv[1]);
   RspQKey   = atoi(argv[2]);
   ErrCode   = atoi(argv[3]);
   DelayTime = atoi(argv[4]);
   refNum    = atoi(argv[5]);

   if((ErrCode >= 0x11 && ErrCode <= 0x15) || ErrCode == 0x1B || ErrCode == 0x00 || ErrCode == 0x22)
      printf("\n");
   else
   {
      printf("ErrorCode NotSupported\n");
      return 0;
   }

   lQueErr = ReqQ.Create (ReqQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      printf("Request Que Creation Err:%d\n", lQueErr);
      return 0;
   }

   lQueErr = RspQ.Create (RspQKey, IPC_CREAT | IPC_PERM);
   if (Q_SUCCESS != lQueErr)
   {
      printf("Response Que Creation Err:%d\n", lQueErr);
      return 0;
   }

   int   lCount = 0;
   TEXT  lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   KernelMsg   lKernelMsg;
   
   while(true)
   {
      memset(&lScheduleReq, '\0', sizeof(ScheduleReq));
      memset(&lScheduleRsp, '\0', sizeof(ScheduleRsp));
      memset(&lKernelMsg, '\0', sizeof(KernelMsg));

      lMsgLen = sizeof(KernelMsg);
      lQueErr = ReqQ.ReadMsg ( &lKernelMsg, lMsgLen, 0, BLOCKING);
      if (Q_SUCCESS != lQueErr)
      {
          printf("Failed to Read Req Err:%d\n", lQueErr);
          return 0;
      }
      if(lKernelMsg.kernelMsgType != SCHEDULE_REQ)
      {
        printf("Rcvd Req... But Not a Scheduled Req RcvType:%d\n",lKernelMsg.kernelMsgType);
        continue;
      }

      lScheduleReq = lKernelMsg.scheduleReq;

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "SID:%ld OA:%s DA:%s", lScheduleReq.scheduleId,
               lScheduleReq.origAddr, lScheduleReq.destAddr);

      printf("Rcvd Req %s\n", lLogText);

      refNum++;
      if(lCount > 200 )
         refNum = refNum - 200;

      lScheduleRsp.scheduleId     = lScheduleReq.scheduleId;
      lScheduleRsp.callTime       = 0;
      if(DelayTime > 0)
      {
         lScheduleRsp.connectTime    = 5;
         lScheduleRsp.answerTime     = DelayTime + 5;
         lScheduleRsp.disconnectTime = DelayTime + 20;
      }
      lScheduleRsp.errorCode      = ErrCode;

      /*if(ErrCode != 0)
      {
         lScheduleRsp.answerTime     = 0;
         lScheduleRsp.disconnectTime = 0;
      }*/

      sprintf(lScheduleRsp.callRefNum, "%ld", refNum);
      strcpy(lScheduleRsp.shortCode, lScheduleReq.shortCode);
      strcpy(lScheduleRsp.origAddr , lScheduleReq.origAddr);
      strcpy(lScheduleRsp.destAddr , lScheduleReq.destAddr);
      strcpy(lScheduleRsp.fileName, "SampleAudio.wav");

      switch(ErrCode)
      {
         case 0x12:
         case 0x13:
            {
               //No Answer
               lScheduleRsp.status         = IVR_FAILED; 
               strcpy(lScheduleRsp.errMsg, "CALL_NOT_ANSWERED");
            }
            break;
         case 0x14:
            {
               //Not reachable
               lScheduleRsp.status         = IVR_FAILED; 
               strcpy(lScheduleRsp.errMsg, "NOT_REACHABLE");
            }
            break;
         case 0x11:
            {
               //Busy
               lScheduleRsp.status         = IVR_FAILED; 
               strcpy(lScheduleRsp.errMsg, "CALLER_BUSY");
            }
            break;
         case 0x15:
         case 0x1B:
            {
               lScheduleRsp.status         = IVR_FAILED; 
               strcpy(lScheduleRsp.errMsg, "SWITCHED_OFF");
            }
            break;
         case 0x22:
            {
             lScheduleRsp.status = IVR_FAILED;
             strcpy(lScheduleRsp.errMsg,"CHANNEL_NOT_AVAILABLE");
             }
            break;
         default:
            {
               lScheduleRsp.status         = IVR_DELIVERED; 
               strcpy(lScheduleRsp.errMsg, "CALL_SUCCESS");
               break;
            }
      }

      sleep(DelayTime);
      snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "SID:%ld OA:%s DA:%s EC:%d", lScheduleReq.scheduleId,
               lScheduleReq.origAddr, lScheduleReq.destAddr, ErrCode);

      lRspMsgLen = sizeof(ScheduleRsp);

      INT16 lMsgType = (INT16) lScheduleRsp.scheduleId;

      lQueErr = RspQ.WriteMsg ((void*)&lScheduleRsp, lRspMsgLen, lMsgType, BLOCKING);
      if(lQueErr != Q_SUCCESS)
      {
         lRspMsgLen = sizeof(ScheduleRsp);
         if (false == ObdUtil::HandleQueueWriteError (lQueErr, RspQ, 
                  &lScheduleRsp, lMsgLen, 1, BLOCKING))
         {
            printf("Failed to Send Response %s\n", lLogText);
            return false;
         }
      }
      else
         printf("Success to Send Response %s\n", lLogText);

   }

   return 0;
}
