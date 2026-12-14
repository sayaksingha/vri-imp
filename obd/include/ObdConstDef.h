//----------------------------------------------------------------------
// NAME
// ObdConstDef.h
//
// COPYRIGHT
// Tayana Software Solutions Pvt Ltd -- Copyright(C) 2013
// All rights reserved. No part of this computer program
// may be used or reproduced in any form by any
// means without prior written permission of
// Tayana Software Solutions Pvt Ltd
//
// DESCRIPTION
//
// Originated : Roopa A M                                 23-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CONST_DEF_H
#define INCL_OBD_CONST_DEF_H

#include <cstring>
#include <cstdio>
#include <string>
#include <cstdlib>
#include <iostream>
#include <sstream>
using namespace std;

#include <signal.h>
#include <unistd.h>
#include <libgen.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/poll.h>
#include <openssl/md5.h>

#include "Types.h"
//#include "Log.h"
#include "LogApi.h"
#include "ctrace.h"
#include "MsgQueue.h"
#include "ProcessLock.h"
#include "CfgRead.h"
//#include "OamLogCodes.h"
//#include "DbConstDef.h"
#include "HashTable.h"
#include "TCPSocket.h"
#include "GenericAseStruct.h"
#include "StrTokenizer.h"
#include "ObdLogCodes.h"

#include "InHandler.h"
//----------------------------------------------------------------------
#define OBD_NAME                        "OBD"
#define OBD_HOME                        "/opt/obd/"

//----------------------------------------------------------------------
#define OBD_IPC_CFG                     "ipc.cfg"
#define OBD_KERNEL_CFG                  "kernel.cfg"
#define OBD_SYS_CFG                     "system.cfg"

//----------------------------------------------------------------------
#define TRACE_OBD_SCHEDULER_ENV        "TRACE_OBD_SCHEDULER"
#define TRACE_OBD_DISPATCHER_ENV       "TRACE_OBD_DISPATCHER"
#define TRACE_OBD_CLIENT_INFO_LDR_ENV  "TRACE_OBD_CLIENT_INFO_LDR"
#define TRACE_OBD_RESET_TPT_ENV        "TRACE_OBD_RESET_TPT"
#define TRACE_OBD_DISP_ENV             "TRACE_OBD_DISP"
#define TRACE_OBD_CLI_PR_ENV           "TRACE_OBD_CLI_PR"
#define TRACE_OBD_SCHDL_RESP_ENV       "TRACE_OBD_SCHDL_RESP"
#define TRACE_SHP                      "TRACE_SHP"
#define TRACE_OBD_CLIENT_ALERT_MGR     "TRACE_OBD_CLIENT_ALERT_MGR"
#define TRACE_OBD_CAMP_ALERT_MGR       "TRACE_OBD_CAMP_ALERT_MGR" 
#define TRACE_OBD_STUB                 "TRACE_OBD_STUB"
#define TRACE_OBD_ALERT_MSG_HDLR_ENV   "TRACE_OBD_ALERT_MSG_HDLR"
//----------------------------------------------------------------------
#define OBD_MAX_SQL_STR_LEN             1000
#define OBD_MAX_CC_LEN                  6

#define OBD_MAX_INTERFACES              10
#define OBD_MAX_PROCESS_NAME            50   
#define OBD_MAX_APP_NAME_LEN            50 
#define OBD_MAX_AUDIO_FILE_LEN          200

//#define IVR_MAX_DB_NAME_LEN             10
#define OBD_MAX_DB_USER_LEN             10
#define OBD_MAX_DB_PASS_LEN             10
#define OBD_MAX_EXPIRY_TIME             300

#define MAX_MAIL_LEN                    50
#define MAX_OBD_CLIENTS                 100
#define OBD_NO_OF_SCHEDULE_RECORDS      100
#define OBD_NO_OF_FLOW_RECORDS          100

#define MAX_SHARED_POOL_SIZE            500

#define MAX_ALERT_PARAM_LEN             20
#define OBD_MAX_ALERT_EVTS              132
#define OBD_MAX_ALERT_FLG_EVTS          52
#define OBD_MAX_CAMPAIGNS               100

//#define HTTP_USER_NAME_INV              201
//#define HTTP_PASSWD_INV                 202
#define HTTP_INV_CAMP_ID                203
#define HTTP_INV_USER_NAME              204
#define HTTP_INV_PASSWORD               205
#define HTTP_DB_READ_FAILED             206
#define HTTP_INV_MSISDN                 207

//----------------------------------------------------------------------
#define OBD_PRINT_SPACE \
   printf ("                ");

//------------------------TPT ERROR CODES-------------------------------
/*#define OBD_TPT_NO_ERROR                       0
#define OBD_TPT_GENERIC_FAILURE                -1 
#define OBD_TPT_INVALID_CLIENT                 -2
#define OBD_TPT_RESERVED_POOL_OVERLOADED       -3
#define OBD_TPT_NO_FREE_CHANNEL                -4
#define OBD_TPT_NO_BALANCE_MINUTES             -5
#define OBD_TPT_CHANNEL_INFO_UPDATE_FAILURE    -6
#define OBD_TPT_INVALID_CATEGORY               -7
#define OBD_TPT_EXCEEDED                       -8
#define OBD_CHANNEL_ALLOCATION_ERROR           -9*/

#define MAX_SMS_OA_LEN                    21
#define MAX_SMS_MSG_LEN                   700




#endif
