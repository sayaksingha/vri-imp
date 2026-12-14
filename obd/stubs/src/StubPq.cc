#include <iostream.h>
#include <stdio.h>
#include "ObdPq.h"
#include <sys/ipc.h>
#include <sys/shm.h>
#include "ObdPri.h"
//#include "ObdResPq.h"

Log              gLog;
CTrace           gTrace (TRACE_OBD_CLI_PR_ENV);
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];

//ObdResPq   ObdRPq;
ObdPri *ObdPq0;
/*ObdPq      ObdPq0;
ObdPq      ObdPq1;
ObdPq      ObdPq2;
ObdPq      ObdPq3;*/

int main(int argc, char **argv)
{
   int                opt = 0;
   int                lpr = 0;
   ObdClientPrInfo    lClientPrInfo;
   key_t              lKey = 9800;
   size_t             lsz  = 50;
   int                shmId;

   if(argc != 2)
   {
      printf("Usage: <exe> <Attach to SHM - 0/1>\n");
      return false;
   }
   int lShmCreate = atoi(argv[1]);

   //========================================================
   if(lShmCreate)
   {
      shmId = shmget(lKey, lsz,IPC_CREAT|0666); 

      if(shmId == -1)
      {
         printf("Failed to Create SHM Key:%d\n", lKey);
         return false;
      }
      printf("SHM Created ShmId:%d Key:%d\n", shmId, lKey);
   }
   else
   {
      shmId = shmget(lKey, lsz, 0666); 

      if(shmId == -1)
      {
         printf("Failed to Create SHM Key:%d\n", lKey);
         return false;
      }
   }
   void* shmAddr = shmat(shmId, NULL, 0);
   if(shmAddr == (void*)-1)
   {
      printf("SHM attach Failed\n");
      return false;
   }
   void*   pool;
   pool = shmAddr;
   if(!lShmCreate)
   {
      ObdPq0 = (ObdPri*)pool;
   //void* shmAddr = shmat(shmId, NULL, 0);
   }
   else
   {
      //ObdPq0 = new(pool) ObdPq;
      ObdPq0 = new(pool) ObdPri;
   }

   //========================================================
   while(true)
   {
      cout<<"Push   : 1\nPop    : 2\nExit   : 3\n"<<endl;
      cin>>opt;

      memset(&lClientPrInfo, '\0', sizeof(ObdClientPrInfo));


      switch(opt)
      {
         case 1:
            {
               cout<<"PRIORITY    :";
               cin>>lpr;
               cout<<endl;
               cout<<"CLIENT ID   :";
               cin>>lClientPrInfo.clientId;
               cout<<endl;
               lClientPrInfo.priority = (EnumClientPriority)lpr;

               time_t            lNewTime;
               struct tm*        lpTmStruct;
               lNewTime = time(NULLPTR);

               lpTmStruct = localtime(&lNewTime);

               lpTmStruct->tm_mon  = lpTmStruct->tm_mon +1;
               lpTmStruct->tm_year = lpTmStruct->tm_year+1900;
               memcpy( &lClientPrInfo.allocatedTime, lpTmStruct, sizeof(struct tm) );

               lClientPrInfo.totalchannelsAllocated++;
               //lClientPrInfo.timeStamp = mktime(&lClientPrInfo.allocatedTime);

               //ObdPq0->SendReq(lClientPrInfo);
               ObdPq0->push_entry(lClientPrInfo);

               /*switch(lClientPrInfo.priority)
               {
                  case 0:
                     {
                        ObdPq0.SendReq(lClientPrInfo);
                     }
                     break;
                  case 1:
                     {
                        ObdPq1.SendReq(lClientPrInfo);
                     }
                     break;
                  case 2:
                     {
                        ObdPq2.SendReq(lClientPrInfo);
                     }
                     break;
                  case 3:
                     {
                        ObdPq3.SendReq(lClientPrInfo);
                     }
                     break;
               }*/
            }
            break;
         case 2:
            {
               //ObdPq0->DisplayFront(lClientPrInfo);
               ObdPq0->top_entry(lClientPrInfo);
               /*cout<<"PRIORITY    :";
               cin>>lpr;
               cout<<endl;
               switch(lpr)
               {
                  case 0:
                     {
                        ObdPq0.DisplayFront(lClientPrInfo);
                     }
                     break;
                  case 1:
                     {
                        ObdPq1.DisplayFront(lClientPrInfo);
                     }
                     break;
                  case 2:
                     {
                        ObdPq2.DisplayFront(lClientPrInfo);
                     }
                     break;
                  case 3:
                     {
                        ObdPq3.DisplayFront(lClientPrInfo);
                     }
                     break;
                  case 4:
                     {
                        INT16   lTotal = 0;

                        if((lTotal = ObdPq3.GetTotalPendingReq()) != 0)
                           ObdPq3.DisplayFront(lClientPrInfo);

                        //ObdRPq.SendReq(lClientPrInfo);

                        if((lTotal = ObdPq2.GetTotalPendingReq()) != 0)
                           ObdPq2.DisplayFront(lClientPrInfo);

                        ////ObdRPq.SendReq(lClientPrInfo);

                        if((lTotal = ObdPq1.GetTotalPendingReq()) != 0)
                           ObdPq1.DisplayFront(lClientPrInfo);

                        //ObdRPq.SendReq(lClientPrInfo);

                        if((lTotal = ObdPq0.GetTotalPendingReq()) != 0)
                           ObdPq0.DisplayFront(lClientPrInfo);

                        //ObdRPq.SendReq(lClientPrInfo);
                        
                        //ObdRPq.DisplayFront(lClientPrInfo);
                     }
                     break;
               }*/
               printf("POP: Cid:%ld Pr:%d\n", lClientPrInfo.clientId,
                lClientPrInfo.priority);

               /*printf("POP: Cid:%ld TimeStap:%lu Pr:%d\n", lClientPrInfo.clientId,
               lClientPrInfo.timeStamp, lClientPrInfo.priority);*/
            }
            break;
         default:
         case 3:
            {
               exit(0);
            }
            break;
      }
   }
}
