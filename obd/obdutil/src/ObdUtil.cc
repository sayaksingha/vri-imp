static const char* id="@(#) $Id: ObdUtil.cc,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $";
//----------------------------------------------------------------------
// NAME
// ObdUtil.cc
//
// COPYRIGHT
// Tayana Software Solutions Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Ltd
//
// DESCRIPTION
//
// Originated : Roopa A M                                    24-APR-2013
//----------------------------------------------------------------------
#include "ObdUtil.h"

INT32     ObdUtil::msSignal;
BOOLEAN   ObdUtil::msKeepRunning = true;
BOOLEAN   ObdUtil::msSigCfg = false;
BOOLEAN   ObdUtil::msSigTrc = false;

extern    Log      gLog;
extern    CTrace   gTrace;
extern    TEXT     gLogText[MAX_LOG_TEXT_LEN];

//----------------------------------------------------------------------
// METHOD      : LoadSignals
// DESCRIPTION : Load required signal for the processes
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::LoadSignals ()
{
   signal (SIGHUP, SIG_IGN);
   signal (SIGCHLD, SIG_IGN);
   signal (SIGINT, ObdUtil::HandleSignal);
   signal (SIGTERM, ObdUtil::HandleSignal);
   signal (SIGQUIT, ObdUtil::HandleSignal);
   signal (SIGTSTP, ObdUtil::HandleSignal);
   signal (SIGPIPE, ObdUtil::HandleSignal);
   signal (SIGTRACE, ObdUtil::HandleSignal);
   signal (SIGCFG, ObdUtil::HandleSignal);
}

//----------------------------------------------------------------------
// METHOD      : GetSignalNo
// DESCRIPTION : 
// PARAMETER   : no arguments
// RETURN      : INT32
//----------------------------------------------------------------------
INT32 ObdUtil::GetSignalNo ()
{
   return msSignal;
}

//----------------------------------------------------------------------
// METHOD      : HandleSignal
// DESCRIPTION : Handle required signal for the process
// PARAMETER   : 
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::HandleSignal (int sig)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   //INT16 lLogSeverity = MAJOR;

   if (false == msKeepRunning)
      _exit (sig);

   msSignal = sig;
   switch (sig)
   {
      case SIGTRACE:
         {
            //lLogSeverity = INFO;
            msSigTrc = true;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGTRC <%d> - Changing Trace", msSignal);
            break;
         }

      case SIGCFG:
         {
            //lLogSeverity = INFO;
            msSigCfg = true;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGCFG <%d> - Reloading Configuration",
                  msSignal);
            break;
         }

      case SIGTERM:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGTERM <%d> - Exiting...", msSignal);
            break;
         }

      case SIGINT:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGINT <%d> - Exiting...", msSignal);
            break;
         }

      case SIGQUIT:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGQUIT <%d> - Exiting...", msSignal);
            break;
         }

      case SIGPIPE:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGPIPE <%d> - Exiting...", msSignal);
            break;
         }

      case SIGSEGV:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGSEGV <%d> - Exiting...", msSignal);
            break;
         }

      case SIGTSTP:
         {
            msKeepRunning = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIGTSTP <%d> - Exiting...", msSignal);
            break;
         }

      default:
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Received signal SIG_UNKNOWN <%d> - Signal Ignored...",
                  msSignal);
         }
   }

   //gLog.GenerateLog (GSYS13, lLogText, lLogSeverity);
   gLog.GenerateLog (GSYS13, lLogText);
	signal (sig, HandleSignal);

   return;
}

//----------------------------------------------------------------------
// METHOD      : KeepRunning
// DESCRIPTION : Returns status whether process should continue or not
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::KeepRunning ()
{
   if (ObdUtil::CheckTrace ())
   {
      gTrace.SetTrace ();
      ObdUtil::ResetTraceFlag ();
   }

   return msKeepRunning;
}

//----------------------------------------------------------------------
// METHOD      : ResetKeepRunning
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::ResetKeepRunning ()
{
   msKeepRunning = false;
   return;
}

//----------------------------------------------------------------------
// METHOD      : ProcessToExit
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::ProcessToExit ()
{
   msKeepRunning = false;
   return;
}

//----------------------------------------------------------------------
// METHOD      : ReloadConfig
// DESCRIPTION : Returns status whether process should  reload config
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::ReloadConfig ()
{
   return msSigCfg;
}

//----------------------------------------------------------------------
// METHOD      : ResetConfigFlag
// DESCRIPTION : Reset config reload status
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::ResetConfigFlag ()
{
   msSigCfg = false;
   return;
}

//----------------------------------------------------------------------
// METHOD      : GetConfigError 
// DESCRIPTION : 
// PARAMETER   : ConfigReturn  Enum
// RETURN      : Config Error String
//----------------------------------------------------------------------
TEXT * ObdUtil::GetConfigError (const ConfigReturn lCfgRet)
{
   switch (lCfgRet)
   {
      case CFG_FILE_OPEN_ERR:
         return "CFG_FILE_OPEN_ERR";

      case CFG_KEYWORD_NOT_FOUND:
         return "CFG_KEYWORD_NOT_FOUND";

      case CFG_VALUE_NOT_CONFIGURED:
         return "CFG_VALUE_NOT_CONFIGURED";

      case CFG_BUFFER_OVERFLOW:
         return "CFG_BUFFER_OVERFLOW";

      case CFG_RANGE_EXCEEDED:
         return "CFG_RANGE_EXCEEDED";

      case CFG_UNKNOWN_ERR:
      default:
         return "CFG_UNKNOWN_ERR";
   }
}

//----------------------------------------------------------------------
// METHOD      : CheckTrace
// DESCRIPTION : Returns status whether process should check trace
// PARAMETER   : None
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::CheckTrace ()
{
   return msSigTrc;
}

//----------------------------------------------------------------------
// METHOD      : ResetTraceFlag
// DESCRIPTION : Reset config trace variable
// PARAMETER   : None
// RETURN      : None
//----------------------------------------------------------------------
void ObdUtil::ResetTraceFlag ()
{
   msSigTrc = false;
   return;
}

//----------------------------------------------------------------------
// METHOD      : ReCreateMsgQueue 
// DESCRIPTION : Recreate  the Msg Queues on error 
// PARAMETER   : MsgQueue& msgQueue
//             : key_t     key   
// RETURN      : success/failure 
//----------------------------------------------------------------------
BOOLEAN ObdUtil::ReCreateMsgQueue (MsgQueue & queue, const key_t key)
{
   if (Q_SUCCESS != queue.Create (key, 0666 | IPC_CREAT))
   {
      TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

      snprintf (lLogText, MAX_LOG_TEXT_LEN,
            "Could not recreate queue Key:%d. ", key);
      TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
      gLog.GenerateLog (GSYS06, lLogText);
      return false;
   }

   return true;
}

//----------------------------------------------------------------------
// METHOD      : HandleQueueCreateError
// DESCRIPTION : Handle Queue Create Error
// PARAMETER   : 
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::HandleQueueCreateError (msgQueueError err, MsgQueue & queue)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   key_t key;

   key = queue.GetQueueKey ();

   switch (err)
   {
      case Q_CREATE_PERMISSION_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_CREATE_PERMISSION_ERR occured while creating queue %d",
               key);
         break;

      case Q_FLAG_ERROR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_FLAG_ERROR occured while creating queue %d", key);
         break;

      case Q_REMOVAL_MARKED:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_REMOVAL_MARKED occured while creating queue %d", key);
         break;

      case Q_NO_CREAT_FLAG:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_NO_CREAT_FLAG occured while creating queue %d", key);
         break;

      case Q_NOT_ENOUGH_MEM:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_NOT_ENOUGH_MEM occured while creating queue %d", key);
         break;

      case Q_LIMIT_EXCEED:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_LIMIT_EXCEED occured while creating queue %d", key);
         break;

      case Q_MSG_TYPE_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_MSG_TYPE_ERR occured while creating queue %d", key);
         break;

      default:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Error:%d occured while creating queue %d", err, key);
   }

   TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog (GSYS07, lLogText);
   return false;
}

//----------------------------------------------------------------------
// METHOD      : HandleQueueReadError
// DESCRIPTION : Handle Queue Read Error
// PARAMETER   : 
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::HandleQueueReadError (msgQueueError err, MsgQueue & queue)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   key_t key;

   key = queue.GetQueueKey ();

   switch (err)
   {
      case Q_MSG_LEN_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_MSG_LEN_ERR occured while reading from queue:%d", key);
         break;

      case Q_READ_PERM_ERR:
         msKeepRunning = false;
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_READ_PERM_ERR occured while reading from queue:%d", key);
         break;

      case Q_READ_SIGNAL_ERR:
         return false;

      case Q_READ_BUF_ADDR_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_READ_BUF_ADDR_ERR occured while reading from queue:%d",
               key);
         break;

      case Q_REMOVED_ERR:
      case Q_READ_INVALID_ID:
         {
            if (false == ReCreateMsgQueue (queue, key))
               msKeepRunning = false;

            return false;
         }

      case Q_NO_MSG_WITH_TYPE:
         return false;

      case Q_READ_UNKNOWN_ERR:
      default:
         {
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Error:%d (%s) occured while reading from queue:%d",
                  err, ConvertQueErrToStr (err), key);
            break;
         }
   }

   TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog (GSYS07, lLogText);

   return false;
}

//----------------------------------------------------------------------
// METHOD      : HandleQueueWriteError
// DESCRIPTION : Handle Queue Write Error
// PARAMETER   : 
// RETURN      : BOOLEAN
//----------------------------------------------------------------------
BOOLEAN ObdUtil::HandleQueueWriteError (msgQueueError err,
      MsgQueue & queue, void *ptr,
      INT16 & size, int mtype, modeOption mode)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   key_t key = queue.GetQueueKey ();

   switch (err)
   {
      case Q_WRITE_INVALID_ID:
      case Q_WRITE_PERM_ERR:
      case Q_NOT_EXIST:
         {
            if (ReCreateMsgQueue (queue, key))
            {
               //while (msKeepRunning)
               {
                  err = queue.WriteMsg (ptr, size, mtype, mode);
                  if (Q_SUCCESS == err)
                     return true;
                  else
                     HandleQueueWriteError (err, queue, ptr, size, mode);
               }
            }

            msKeepRunning = false;
            return false;
         }

      case Q_WRITE_BUF_ADDR_ERR:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_WRITE_BUF_ADDR_ERR occured while writing to queue:%d",
               key);
         break;

      case Q_WRITE_SIGNAL_ERR:
         {
            //while (msKeepRunning)
            {
               err = queue.WriteMsg (ptr, size, mtype, mode);
               if (Q_SUCCESS == err)
                  return true;
               else
                  HandleQueueWriteError (err, queue, ptr, size, mode);
            }

            return false;
         }

      case Q_WRITE_NO_MEM:
         snprintf (lLogText, MAX_LOG_TEXT_LEN,
               "Q_WRITE_NO_MEM occured while writing to queue:%d", key);
         break;

      case Q_BYTES_LIMIT_ERR:
         err = queue.WriteMsg (ptr, size, mtype, mode);
         if (Q_SUCCESS == err)
            return true;
         else
            return false;

      case Q_WRITE_UNKNOWN_ERR:
      default:
         if (BLOCKING == mode)
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
                  "Error:%d (Mtype:%d) (%s) occured while writing to queue:%d",
                  err, mtype, ConvertQueErrToStr (err), key);
         break;
   }

   TERR (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog (GSYS08, lLogText);
   return false;
}

//----------------------------------------------------------------------
// METHOD      : ConvertQueErrToStr
// DESCRIPTION : Converts Queue Error to str
// PARAMETER   : 
// RETURN      : TEXT*
//----------------------------------------------------------------------
TEXT * ObdUtil::ConvertQueErrToStr (const msgQueueError queErr)
{
   switch (queErr)
   {
      case Q_SUCCESS:
         return "Q_SUCCESS";

      case Q_INVALID_COMMAND:
         return "Q_INVALID_COMMAND";

      case Q_MSG_TYPE_ERR:
         return "Q_MSG_TYPE_ERR";

      case Q_NOT_EXIST:
         return "Q_NOT_EXIST";

      case Q_CREATE_PERMISSION_ERR:
         return "Q_CREATE_PERMISSION_ERR";

      case Q_FLAG_ERROR:
         return "Q_FLAG_ERROR";

      case Q_REMOVAL_MARKED:
         return "Q_REMOVAL_MARKED";

      case Q_NO_CREAT_FLAG:
         return "Q_NO_CREAT_FLAG";

      case Q_NOT_ENOUGH_MEM:
         return "Q_NOT_ENOUGH_MEM";

      case Q_LIMIT_EXCEED:
         return "Q_LIMIT_EXCEED";

      case Q_DELETE_PERMISSION_ERR:
         return "Q_DELETE_PERMISSION_ERR";

      case Q_DELETE_INVALID_SECOND_ARG:
         return "Q_DELETE_INVALID_SECOND_ARG";

      case Q_MSG_LEN_ERR:
         return "Q_MSG_LEN_ERR";

      case Q_READ_PERM_ERR:
         return "Q_READ_PERM_ERR";

      case Q_READ_BUF_ADDR_ERR:
         return "Q_READ_BUF_ADDR_ERR";

      case Q_REMOVED_ERR:
         return "Q_REMOVED_ERR";

      case Q_READ_SIGNAL_ERR:
         return "Q_READ_SIGNAL_ERR";

      case Q_READ_INVALID_ID:
         return "Q_READ_INVALID_ID";

      case Q_READ_UNKNOWN_ERR:
         return "Q_READ_UNKNOWN_ERR";

      case Q_NO_MSG_WITH_TYPE:
         return "Q_NO_MSG_WITH_TYPE";

      case Q_BYTES_LIMIT_ERR:
         return "Q_BYTES_LIMIT_ERR";

      case Q_WRITE_PERM_ERR:
         return "Q_WRITE_PERM_ERR";

      case Q_WRITE_BUF_ADDR_ERR:
         return "Q_WRITE_BUF_ADDR_ERR";

      case Q_WRITE_SIGNAL_ERR:
         return "Q_WRITE_SIGNAL_ERR";

      case Q_WRITE_INVALID_ID:
         return "Q_WRITE_INVALID_ID";

      case Q_WRITE_NO_MEM:
         return "Q_WRITE_NO_MEM";

      case Q_WRITE_UNKNOWN_ERR:
         return "Q_WRITE_UNKNOWN_ERR";

      case Q_STATUS_PERMISSION_ERR:
         return "Q_STATUS_PERMISSION_ERR";

      case Q_STATUS_INVALID_ADDRESS_ERR:
         return "Q_STATUS_INVALID_ADDRESS_ERR";

      case Q_UNKNOWN_ERR:
      default:
         return "\33[33mQ_UNKNOWN_ERR\33[0m";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertCampTypeToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertCampTypeToStr (const int campType)
{
   switch(campType)
   {
      case OBD_CAMP_TYPE_UNKNOWN:
         return "UNKNOWN";

      case OBD_CAMP_TYPE_VXML:
         return "VXML";

      case OBD_CAMP_TYPE_QL1:
         return "QL1";

      case OBD_CAMP_TYPE_QL2:
         return "QL2";

      case OBD_CAMP_TYPE_QL3:
         return "QL3";

      default:
         return "\33[33mUNKNOWN\33[0m";
   }
}


//-------------------------------------------------------------------------------
// METHOD      : getCurrentTime 
// DESCRIPTION : 
// PARAMETER   : None
// RETURN      : None
//-------------------------------------------------------------------------------
void ObdUtil::getCurrentTime( struct tm* lcurrentTime )
{
   //time_t            lNewTime;
   //lNewTime = time(NULLPTR);
   //lpTmStruct = localtime(&lNewTime);

   struct tm*        lpTmStruct;
   timeval           tmval;

   gettimeofday(&tmval, NULL);
   lpTmStruct = localtime(&(tmval.tv_sec));

   lpTmStruct->tm_year = lpTmStruct->tm_year+1900;
   lcurrentTime = lpTmStruct;

   //memcpy( &lcurrentTime, lpTmStruct, sizeof(struct tm) );
}

//----------------------------------------------------------------------
// METHOD      : ConvertCampStatusToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertCampStatusToStr (EnumObdCampStatus status)
{
   switch(status)
   {
      case OBD_CAMP_STATUS_CREATED:
         return "CAMP_CREATE";

      case OBD_CAMP_STATUS_SCHEDULED:
         return "CAMP_SCHEDULED";

      case OBD_CAMP_STATUS_ACTIVE:
         return "CAMP_ACTIVE";

      case OBD_CAMP_STATUS_INACTIVE:
         return "CAMP_INACTIVE";

      case OBD_CAMP_STATUS_PAUSED:
         return "CAMP_PAUSED";

      case OBD_CAMP_STATUS_COMPLETED:
         return "CAMP_COMPLETED";

      case OBD_CAMP_STATUS_EXPIRED:
         return "CAMP_EXPIRED";

      case OBD_CAMP_STATUS_ARCHIEVED:
         return "CAMP_ARCHIVED";

      case OBD_CAMP_STATUS_DELETED:
         return "CAMP_DELETED";

      case OBD_CAMP_STATUS_RESCHEDULED:
         return "CAMP_RESCHEDULED";

      case OBD_CAMP_STATUS_STOPPED:
         return "CAMP_STOPPED";

      case OBD_CAMP_STATUS_RETRY_RESCHEDULED:
         return "CAMP_RETRY_RESCHEDULED";

      default:
         return "UNKNOWN_STATUS";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertPoolCategoryToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertPoolCategoryToStr (EnumObdQuotaType category)
{
   switch(category)
   {
      case OBD_QUOTA_RESERVED:
         return "RESERVED";

      case OBD_QUOTA_SHARED:
         return "SHARED";

      default:
         return "UNKNOWN_CATEGORY";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertPoolCategoryToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertClientStatusToStr (EnumObdClientStatus status)
{
   switch(status)
   {
      case OBD_CLIENT_ACTIVE:
         return "CLIENT_ACTIVE";

      case OBD_CLIENT_INACTIVE:
         return "CLIENT_INACTIVE";

      case OBD_CLIENT_DELETED:
         return "CLIENT_DELETED";

      case OBD_CLIENT_SUSPENDED:
         return "CLIENT_SUSPENDED";

      case OBD_CLIENT_CREATED:
         return "CLIENT_CREATED";

      default:
         return "UNKNOWN_CLIENT";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertAlertEvtToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertAlertEvtToStr (EnumObdAlertEvt event)
{
   switch(event)
   {
      case OBD_ALERT_EVT_NONE:
         return "ALERT_EVT_NONE";

      case OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE:
         return "ALERT_CLNT_QUOTA_NOT_AVAILABLE";

      case OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE:
         return "ALERT_CAMP_QUOTA_NOT_AVAILABLE";

      case OBD_ALERT_THRESHOLD_REACHED:
         return "ALERT_THRESHOLD_REACHED";

      case OBD_ALERT_QUOTA_ADDED:
         return "ALERT_QUOTA_ADDED";

      case OBD_ALERT_ACCOUNT_EXPIRY:
         return "ALERT_ACCOUNT_EXPIRY";

      case OBD_ALERT_ACCOUNT_RENEWAL:
         return "ALERT_ACCOUNT_RENEWAL";

      case OBD_ALERT_ACCOUNT_CREATION:
         return "ALERT_ACCOUNT_CREATION";

      case OBD_ALERT_ACCOUNT_DELETION:
         return "ALERT_ACCOUNT_DELETION";

      case OBD_ALERT_CAMP_STARTED:
         return "ALERT_CAMP_STARTED";

      case OBD_ALERT_CAMP_ON_25_PERCENT:
         return "ALERT_CAMP_ON_25_PERCENT";

      case OBD_ALERT_CAMP_ON_50_PERCENT:
         return "ALERT_CAMP_ON_50_PERCENT";

      case OBD_ALERT_CAMP_ON_75_PERCENT:
         return "ALERT_CAMP_ON_75_PERCENT";

      case OBD_ALERT_CAMP_COMPLETED:
         return "ALERT_CAMP_COMPLETED";

      case OBD_ALERT_CAMP_STOPPED_FORCE:
         return "ALERT_CAMP_STOPPED_FORCE";

      case OBD_ALERT_CAMP_PAUSED_FORCE:
         return "ALERT_CAMP_PAUSED_FORCE";

      case OBD_ALERT_CAMP_STOPPED_TIMEZONE:
         return "ALERT_CAMP_STOPPED_TIMEZONE";

      case OBD_ALERT_CAMP_RESTARTED:
         return "ALERT_CAMP_RESTARTED";

      case OBD_ALERT_CAMP_STOPPED_ON_EXPIRY:
         return "ALERT_CAMP_STOPPED_ON_EXPIRY";

      default:
         return "UNKNOWN_EVT";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertAlertModeToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertAlertModeToStr (EnumObdAlertMode mode)
{
   switch(mode)
   {
      case OBD_ALERT_NONE:
         return "ALERT_NONE";

      case OBD_ALERT_SMS:
         return "ALERT_SMS";

      case OBD_ALERT_MAIL:
         return "ALERT_MAIL";

      case OBD_ALERT_IVR:
         return "ALERT_IVR";

      default:
         return "UNKNOWN_MODE";
   }
}

//----------------------------------------------------------------------
// METHOD      : ConvertAlertModeToStr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : TEXT
//----------------------------------------------------------------------
TEXT* ObdUtil::ConvertQuotaIntervalToStr (EnumObdQuotaInterval interval)
{
   switch(interval)
   {
      case OBD_QUOTA_DAILY:
         return "DAILY";

      case OBD_QUOTA_WEEKLY:
         return "WEEKLY";

      case OBD_QUOTA_MONTHLY:
         return "MONTHLY";

      case OBD_QUOTA_DAILY_WEEKLY:
         return "DAILY_WEEKLY";

      case OBD_QUOTA_DAILY_MONTHLY:
         return "DAILY_MONTHLY";

      default:
         return "UNKNOWN";
   }
}
