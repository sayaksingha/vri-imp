#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <fcntl.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/poll.h>
#include <pthread.h>
#include <stdlib.h>

#include "Types.h"
#include "ObdConstDef.h"
#include "ctrace.h"
#include "TCPSocket.h"
#include "ObdStructs.h"



int main(int argc, char* argv[])
{

   key_t              lKey;
   msgQueueError      lErr;
   MsgQueue           q;
   /*ObdClientTptInfo   tp;
   INT16              lMsgLen = sizeof(ObdClientTptInfo);*/
   ObdClientPrInfo    tp;
   INT16              lMsgLen = sizeof(ObdClientPrInfo);

   if(argc != 6)
   {
      printf("Usage <Exe> <Q key> <clientId> <Category> <priority> <campId>\n");
      exit (0);
   }

   //memset(&tp, 0 , sizeof(ObdClientTptInfo));
   memset(&tp, 0 , sizeof(ObdClientPrInfo));

   lKey            = atoi(argv[1]);
   tp.clientId     = atoi(argv[2]);
   tp.poolCategory = (EnumObdQuotaType)atoi(argv[3]);
   tp.priority     = (EnumClientPriority)atoi(argv[4]);
   tp.campId       = atoi(argv[5]);

   lErr = q.Create(lKey, IPC_CREAT | IPC_PERM );

   if (lErr != Q_SUCCESS)
   {
      printf("Queue Creation Failed\n");
   }

   lErr = q.WriteMsg(&tp, lMsgLen, 1 , BLOCKING);

   if (lErr != Q_SUCCESS)
   {
      printf("Write Error\n");
      return false;
   }

   printf("Write to Queue Success\n");

   return 0;
}

