#  @(#) $Id: ObdClientMgmt.sh $
#!/usr/bin

#Argument 1: Client Id
#Argument 2: Add    - 1
#            Modify - 2
#            Delete - 3

DATE=`date +%d%b%Y`
LOG_FILE=/opt/ivr/var/log/${DATE}_GUI.log
NAME=ObdClientMgmt
source /etc/profile
source /opt/ivr/etc/scripts/ivr.env
source /opt/ivr/etc/scripts/functions

if [ ! -d /opt/ivr/var/log/ ]; then
mkdir -p /opt/ivr/var/log
fi

#echo "`date +%H:%M:%S` : $NAME : Rcvd Req Arg1:$1 " >> $LOG_FILE
echo "`date +%H:%M:%S` : $NAME : Rcvd Req Arg1:$1 Arg2:$2" >> $LOG_FILE

if [ $1 -ne 0 ]; then

   echo "`date +%H:%M:%S` : $NAME : Executing OBD_ClientTptInfoLoader for CID:$1 Opt:$2" >> $LOG_FILE

   # * * * * *  Starting Kernel related Modules
   /opt/ivr/bin/OBD_ClientTptInfoLoader $1 $2
   RETVAL=$?

   if [ $RETVAL -ne 0 ];then
      echo "`date +%H:%M:%S` : $NAME : OBD_ClientTptInfoLoader Execution Failed." >> $LOG_FILE
   else
      echo "`date +%H:%M:%S` : $NAME : OBD_ClientTptInfoLoader Execution Success." >> $LOG_FILE
   fi
fi



