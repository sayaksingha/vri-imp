#include <iostream>
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "ObdChannelPool.h"

Log              gLog;
CTrace           gTrace (TRACE_OBD_STUB);
TEXT             gProcessName[MAX_PROCESS_NAME + 1] = "";
TEXT             gLogText[MAX_LOG_TEXT_LEN];

int main(int argc, char **argv)
{
   ObdChannelPool     lObdChannelPool;
   int                lNumOfChannels = 10;
   int                lOp=1;
   if(argc != 2)
   {
      printf("Usage: <exe> <1:Get, 2:Free, 3:Display>\n");
      return false;
   }
   lOp = atoi(argv[1]);
   
   if(false == lObdChannelPool.Init(lNumOfChannels))
   {
      printf("Error Initializing ObdChannelPool, Exiting...\n");
      exit(-1);
   }

   lObdChannelPool.ShowPoolContent();
   if(3 == lOp)
      return (1);
   for(int i=0; i<100; i++)
   {
      if(1 == lOp)
      {
         if(false == lObdChannelPool.GetChannel())
            printf("Channel Not allocated.\n");
         else
            printf("Channel allocated.\n");
      }
      else if(2 == lOp)
      {
         if(false == lObdChannelPool.FreeChannel())
            printf("Channel Not freed.\n");
         else
            printf("Channel freed.\n");
      }
      lObdChannelPool.ShowPoolContent();
      sleep(rand()%1); 
   }
   lObdChannelPool.ShowPoolContent();
}
