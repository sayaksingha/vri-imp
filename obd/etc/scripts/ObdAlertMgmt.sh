#  @(#) $Id: $
#!/usr/bin

DATE=`date +%d%b%Y`
LOG_FILE=/opt/ivr/var/log/${DATE}_GUI.log
NAME=ObdAlertMgmt
source /etc/profile
source /opt/ivr/etc/scripts/ivr.env
source /opt/ivr/etc/scripts/functions

if [ ! -d /opt/ivr/var/log/ ]; then
mkdir -p /opt/ivr/var/log
fi

#echo "`date +%H:%M:%S` : $NAME : Rcvd Req Arg1:$1 Arg2:$2" >> $LOG_FILE
echo "`date +%H:%M:%S` : $NAME : Rcvd Reload Req for System Parameters" >> $LOG_FILE


sendsignal /opt/ivr/bin/OBD_AlertMsgHdlr  -10
RETVAL=$?
if [ $RETVAL -ne 0 ];then
echo "`date +%H:%M:%S` : $NAME : Could not Send Singal to OBD_AlertMsgHdlr process." >> $LOG_FILE
else
echo "`date +%H:%M:%S` : $NAME : Sent Singal to OBD_AlertMsgHdlr process." >> $LOG_FILE



