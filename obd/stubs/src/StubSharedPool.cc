#include <iostream>
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "ObdShmSharedPool.h"

Log              gLog;
CTrace           gTrace ("TRACE_OBD_SHARED_POOL_DISP");
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];


int main(int argc, char **argv)
{
   int opt                 = 0;
   int                lpr = 0;
   //key_t              lKey = 9800;
   ObdClientPrInfo     lClientPrInfo;
   ObdShmSharedPool    lSharePoolObj;

   if(argc != 1)
   {
      printf("Usage: <exe> \n");
      printf("TRACE: export TRACE_OBD_SHARED_POOL_DISP=1\n");
      return false;
   }
   printf("TRACE: export TRACE_OBD_SHARED_POOL_DISP=1\n");

   if(false == lSharePoolObj.Init())
   {
      printf("Shared Pool Init Failed. Exiting\n");
      return 0;
   }

   while(true)
   {
      cout<<"Push   : 1\nDisplay: 2\nGet    : 3\nExit   : 4\n"<<endl;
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
               lClientPrInfo.age      = (float)lClientPrInfo.priority;

               time_t            lNewTime;
               struct tm*        lpTmStruct;
               lNewTime = time(NULLPTR);

               lpTmStruct = localtime(&lNewTime);

               lpTmStruct->tm_mon  = lpTmStruct->tm_mon +1;
               lpTmStruct->tm_year = lpTmStruct->tm_year+1900;
               memcpy( &lClientPrInfo.allocatedTime, lpTmStruct, sizeof(struct tm) );

               lClientPrInfo.totalchannelsAllocated++;

               if(false == lSharePoolObj.AddToPool(lClientPrInfo))
                  printf("AddToPool FAILED\n");
               else
                  printf("AddToPool SUCCESS\n");
            }
            break;
         case 2:
            {
               lSharePoolObj.ShowPoolContent();
            }
            break;
         case 3:
            {
               lSharePoolObj.GetFromPool(lClientPrInfo);
               printf("################# GET #################\n");
               printf("ClientId             = %ld\n", lClientPrInfo.clientId);
               printf("Priority             = %d\n", lClientPrInfo.priority);
               printf("Pool Category        = %d\n", lClientPrInfo.poolCategory);
               printf("Allocated Time       = %02d-%02d-%02d %02d:%02d:%02d\n",
                           lClientPrInfo.allocatedTime.tm_mday,
                           lClientPrInfo.allocatedTime.tm_mon+1,
                           lClientPrInfo.allocatedTime.tm_year,
                           lClientPrInfo.allocatedTime.tm_hour,
                           lClientPrInfo.allocatedTime.tm_min,
                           lClientPrInfo.allocatedTime.tm_sec);
               printf("################# *** #################\n");
            }
            break;
         default:
         case 4:
            {
               exit(0);
            }
            break;
      }
   }
}
