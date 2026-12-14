//----------------------------------------------------------------------
// NAME
// ObdStructs.h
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
// Originated : Roopa A M                                    23-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_STRUCTS_DEF_H
#define INCL_OBD_STRUCTS_DEF_H

#include "ObdConstDef.h"
#include "IvrStructs.h"

enum EnumObdModuleId
{
   OBD_SCHEDULER   = 21,
   OBD_DISPATCHER  = 22,
   OBD_ALERT_MGR   = 23
};

enum EnumObdCampStatus
{
   OBD_CAMP_STATUS_CREATED     = 0,
   OBD_CAMP_STATUS_SCHEDULED   = 1,
   OBD_CAMP_STATUS_ACTIVE      = 2,
   OBD_CAMP_STATUS_INACTIVE    = 3,
   OBD_CAMP_STATUS_PAUSED      = 4,
   OBD_CAMP_STATUS_COMPLETED   = 5,
   OBD_CAMP_STATUS_EXPIRED     = 6,
   OBD_CAMP_STATUS_ARCHIEVED   = 7,
   OBD_CAMP_STATUS_DELETED     = 8,
   OBD_CAMP_STATUS_RESCHEDULED = 9,
   OBD_CAMP_STATUS_STOPPED     = 10,
   OBD_CAMP_STATUS_RETRY_RESCHEDULED = 11
};

enum EnumObdCampType
{
   OBD_CAMP_TYPE_UNKNOWN = 0,
   OBD_CAMP_TYPE_VXML    = 1,
   OBD_CAMP_TYPE_QL1     = 2, // Nomal/SingleFile OBD
   OBD_CAMP_TYPE_QL2     = 3, // Canned OBD
   OBD_CAMP_TYPE_QL3     = 4,  // VAS Campaign
   OBD_CAMP_TYPE_TTS     = 5,
};

enum EnumObdDlStatus
{
   OBD_DL_STATUS_ACTIVE    = 0,
   OBD_DL_STATUS_INACTIVE  = 1,
   OBD_DL_STATUS_IN_USE    = 2,
   OBD_DL_STATUS_DELETED   = 3
};

enum EnumObdQuotaType
{
   OBD_QUOTA_RESERVED = 1,
   OBD_QUOTA_SHARED   = 2
};

enum EnumObdClientStatus
{
   OBD_CLIENT_ACTIVE    = 0,
   OBD_CLIENT_INACTIVE  = 1,
   OBD_CLIENT_DELETED   = 2,
   OBD_CLIENT_SUSPENDED = 3,
   OBD_CLIENT_CREATED   = 4
};

enum EnumClientPriority
{
   OBD_PRI_NORMAL    = 0,
   OBD_PRI_IMPORTANT = 1,
   OBD_PRI_URGENT    = 2,
   OBD_PRI_EMERGENCY = 3
};

enum EnumObdScheduleStat
{
   OBD_SCHD_NEW         = 0,
   OBD_SCHD_IN_PROGRESS = 1,
   OBD_SCHD_COMPLETE    = 2,
   OBD_SCHD_FAILED      = 3,
   OBD_SCHD_PAUSED      = 4
};

enum EnumObdAlertMode
{
   OBD_ALERT_NONE = 0,
   OBD_ALERT_SMS  = 1,
   OBD_ALERT_MAIL = 2,
   OBD_ALERT_IVR  = 4
};

enum EnumObdQuotaInterval
{
   OBD_QUOTA_DAILY = 1,
   OBD_QUOTA_WEEKLY = 2,
   OBD_QUOTA_MONTHLY = 3,
   OBD_QUOTA_DAILY_WEEKLY = 4,
   OBD_QUOTA_DAILY_MONTHLY = 5
};

enum EnumObdAlertEvt
{
   OBD_ALERT_EVT_NONE = 0,
   OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE = 75,
   OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE = 76,
   OBD_ALERT_THRESHOLD_REACHED = 77,
   OBD_ALERT_QUOTA_ADDED = 78,
   OBD_ALERT_ACCOUNT_EXPIRY = 79,
   OBD_ALERT_ACCOUNT_RENEWAL = 80,
   OBD_ALERT_ACCOUNT_CREATION = 81,
   OBD_ALERT_ACCOUNT_DELETION = 82,
   OBD_ALERT_CAMP_STARTED = 83,
   OBD_ALERT_CAMP_ON_25_PERCENT = 84,
   OBD_ALERT_CAMP_ON_50_PERCENT = 85,
   OBD_ALERT_CAMP_ON_75_PERCENT = 86,
   OBD_ALERT_CAMP_COMPLETED = 87,
   OBD_ALERT_CAMP_STOPPED_FORCE = 88,
   OBD_ALERT_CAMP_PAUSED_FORCE = 89,
   OBD_ALERT_CAMP_STOPPED_TIMEZONE = 90,
   OBD_ALERT_CAMP_RESTARTED = 91,
   OBD_ALERT_CAMP_STOPPED_ON_EXPIRY = 92
};

enum EnumObdClientAlertFlgPos
{
   OBD_CLIENT_FLG_PROCESS = 0,
   OBD_CLIENT_FLG_QUOTA = 1,
   OBD_CLIENT_FLG_THRESHOLD = 2,
   OBD_CLIENT_FLG_QUOTA_ADD = 3,
   OBD_CLIENT_FLG_ACCNT_EXPIRY = 4,
   OBD_CLIENT_FLG_ACCNT_RENEWAL = 5,
   OBD_CLIENT_FLG_ACCNT_CREATION = 6,
   OBD_CLIENT_FLG_ACCNT_DELETION = 7,
   OBD_CLIENT_FLG_QUOTA_DAILY_RESET = 8,
   OBD_CLIENT_FLG_QUOTA_WEEK_RESET = 9,
   OBD_CLIENT_FLG_QUOTA_MONTH_RESET = 10
};

enum EnumObdCampAlertFlgPos
{
   OBD_CAMP_FLG_PROCESS = 0,
   OBD_CAMP_FLG_QUOTA = 1,
   OBD_CAMP_FLG_STARTED = 2,
   OBD_CAMP_FLG_25_PERCENT = 3,
   OBD_CAMP_FLG_50_PERCENT = 4,
   OBD_CAMP_FLG_75_PERCENT = 5,
   OBD_CAMP_FLG_COMPLETED = 6,
   OBD_CAMP_FLG_STOPPED_FORCE = 7,
   OBD_CAMP_FLG_PAUSED_FORCE = 8,
   OBD_CAMP_FLG_RESTARTED = 9
};

struct ObdCampaign
{
   UINT32   clientId;

   UINT32   campId;
   BINARY   campName;

   UINT16   campQuota;
   UINT16   usedQuota;
   UINT32   campAppId;

   EnumObdCampType   campType;
   EnumObdCampStatus campStatus;

   UINT16   callLimit;
   TEXT     callerId[MAX_MSISDN_LEN + 1];

   UINT16   listId;
   UINT16   listRecCnt;
   UINT16   listblCnt;

   BOOLEAN  gmtTzFlg;
   BOOLEAN  timeZoneFlg;
   BOOLEAN  holidayFlg;

   struct tm startTime;
   struct tm endTime;
   struct tm launchTime;
};

struct ObdClientTptInfo
{
   UINT32                clientId;
   UINT32                campId;
   INT16                 totalChannels;
   INT16                 totalchannelsAllocated;
   INT16                 totalQuotaUsed;
   UINT8                 requestPending;
   EnumObdQuotaType      poolCategory;
   EnumClientPriority    priority;
   INT32                 availableQuota; //seconds
   union {
      UINT32                CampAvgDuration;
      UINT32                reqServedFromRP;
      UINT32                reqServedForSP;
   };
   struct tm             lastAllocationTime;
   BOOLEAN               clientQuotaUpdateFlag;
   time_t                timeStamp;
};

struct ObdScheduleReq
{
   UINT32         clientId;
   UINT32         campId;
   struct tm      startTime;
   struct tm      endTime;
   struct tm      dispTime;
   UINT32         applId;
   UINT8          applType;
   UINT8          callAttempts;
   ScheduleReq    scheduleReq;

};
/*
  struct RcpInfo
  {
  UINT32   totalchannels;
  UINT32   totalChannelsAllocated;
  UINT32   totalClientQuota;
  INT16    totalReqPending;
  };

  struct ScpInfo
  {
  UINT32   totalchannels;
  UINT32   totalChannelsAllocated;
  };

  struct ObdThrottleInfo
  {
  UINT32   clientId;

  union
  {
  RcpInfo              rpcInfo;
  ScpInfo              scpInfo;
  ObdClientTptInfo     clientTptInfo;
  };
  };
*/
struct ObdSchedule
{
   INT16   callDuration;
   INT16   callAttemp;
   INT16   scheduleStatus;
   INT16   errId;
   INT16   deviceStatus; 
   INT16   scheduleId;
   INT16   scheduleMode;

   UINT32     StartTime;
   UINT32     EndTime;

   TEXT    callerId[5];
   TEXT    dialNumber[20];
   TEXT    param1[20]; // to be done for 200
   TEXT    param2[20];
   TEXT    param3[20];
   TEXT    param4[20];
   TEXT    param5[20];
   // to be done -300 character for param6
   TEXT    tdmfRecvd[20];
   TEXT    username[20];
   TEXT    password[20];

   ObdCampaign obdCampaign;

   struct tm dispatchTime;
};

struct ObdCallFlow
{
   INT16  langId;
   INT16  promptype;
   INT16  dtmfEnabledFlag;

   INT32  clientId;
   INT32  appId;
   INT32  promptCount;
   INT32  promptNum;
   INT32  repromptNum;
   INT32  seqnum;
   INT16  campId;
   TEXT   appName[OBD_MAX_APP_NAME_LEN];
   TEXT   paramFormate[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   audioFilePath[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   welcomeprompt[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   invprompt[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   noninputprompt[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   dtmfprompt[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   dtmf[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   shortcode[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   keyword[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   confermstring[OBD_MAX_AUDIO_FILE_LEN];
   TEXT   message[500]; // added By Rithesh for NTTS
};

struct ObdClientPrInfo
{
   UINT32             clientId;
   UINT32             scheduleId;
   UINT8              priority;
   struct tm          allocatedTime;
   EnumObdQuotaType   poolCategory;
   INT16              totalchannelsAllocated;
   UINT32             campId;
   UINT32             channelId;
   UINT8              errorCode;
   float              age;
};

struct TextString 
{
   TEXT  str[MAX_ALERT_PARAM_LEN + 1];
};

typedef enum EnumObdAlertEvt alertEvent;
typedef enum EnumObdAlertMode notiType;
struct ObdRpcAlertMsg 
{
   int               clientId;
   alertEvent   alert_evt;
   notiType  noti_type;
   int               maxIndex;
   TextString        param[10];
};

struct ObdAlertMsg 
{
   int               clientId;
   EnumObdAlertEvt   alert_evt;
   EnumObdAlertMode  noti_type;
   int               maxIndex;
   TEXT              param[10][MAX_ALERT_PARAM_LEN + 1];
};

struct ObdTTSText
{
   INT16           clientId;
   INT16           dlType;
   TEXT            param[500];
   INT16           campId;
   INT16           dlId;
   TEXT            dialNumber[20];
   INT32           scheduleId;
   INT16           ttsEnabled;
   INT32           count;
   TEXT            voiceId[100];
   TEXT            modelId[100];
   TEXT            ttsCampDir[200];
   INT16           dbClient; 
   TEXT            audioType[100];
   INT16           ttsRetryAttempt;
   struct tm startTime;
   struct tm endTime;
};

struct NObdTTSText
{
   INT16           clientId;
   TEXT            message[500];
   TEXT            dtmf[OBD_MAX_AUDIO_FILE_LEN];
   INT32           appId;
   INT16           campId;
   TEXT            voiceId[100];
   TEXT            modelId[100];
   TEXT            ttsCampDir[200];
   TEXT            audioType[100];
   INT16           ttsRetryAttempt;
   INT32           quota;
};

/*
   struct BmpAlertMsg
   {
   UINT32            clientId;
   EnumAlertEvent    alertEvent;
   EnumNotification  notiType;
   int               maxIndex;
   TEXT              param[10][MAX_ALERT_PARAM_LEN + 1];
// TEXT              expiryDate[MAX_PARAM_LEN ];
};
*/

struct ObdClientInfo
{
   UINT32  clientId;
   TEXT    clientName[100];

   int     callLmt;

   UINT32  allocatedQuota;
   INT32  availableQuota;
   UINT32  addToCurQuota;

   BOOLEAN  renewFlg;
   BOOLEAN  tzFlg;
   BOOLEAN  gmtTzFlg;
   BOOLEAN  holidayFlg;

   EnumObdQuotaType     quotaType;
   EnumClientPriority   clientPri;
   EnumObdClientStatus  clientStatus;
   EnumObdQuotaInterval quotaResetIntr;

   TEXT                 alertFlg[OBD_MAX_ALERT_FLG_EVTS + 1];
   TEXT                 alertEvt[OBD_MAX_ALERT_EVTS + 1];
   EnumObdAlertMode     alertMode;

   INT16 lmtCtrl;
   INT16 thresholdPercent;

   TEXT  email[MAX_MAIL_LEN + 1];
   TEXT  msisdn[MAX_MSISDN_LEN + 1];

   struct tm createdDate;
   struct tm activationDate;
   struct tm expiryDate;
};

struct ObdCampInfo
{
   UINT32 clientId;
   UINT32 campId;

   EnumObdAlertMode  alertMode;
   EnumObdCampStatus campStatus;

   TEXT   alertFlg[OBD_MAX_ALERT_FLG_EVTS + 1];
   TEXT   alertEvt[OBD_MAX_ALERT_EVTS + 1];
   TEXT   clientName[100];
   TEXT   campName[100];

   TEXT   email[MAX_MAIL_LEN + 1];
   TEXT   msisdn[MAX_MSISDN_LEN + 1];

   UINT16 listRecCnt;
   UINT16 dialCnt;
   UINT16 successCnt;
   UINT16 failureCnt;

   UINT16 campQuota;
   UINT16 usedQuota;

   struct tm startTime;
   struct tm endTime;
   struct tm launchTime;
   struct tm pauseTime;
};

struct CampDet
{
   UINT32             campId;
   UINT32             clientId;
   UINT32             inPrgCount;
   UINT32             campCallLimit;
   UINT32             clientCallLimit;
   UINT32             successCount;
   UINT32             failCount;
   UINT32             ListRecCount;
   UINT32             dialledCount;
   INT32              cliAllocQuota;
   INT32              cliAvQuota;
   INT32              campQuota;
   INT32              campUsedQuota;
   UINT32             applId;
   UINT8              applType;
   struct tm          expiryDate;
   struct tm          campEndTime;
   TEXT               campName[OBD_MAX_APP_NAME_LEN + 1];
   TEXT               clientName[OBD_MAX_APP_NAME_LEN + 1];
   EnumObdAlertMode   alertMode;
   EnumObdCampStatus  campStatus;
   TEXT               campAlertEvt[OBD_MAX_ALERT_EVTS + 1];
   TEXT               clientAlertEvt[OBD_MAX_ALERT_EVTS + 1];
   TEXT               clientAlertFlg[OBD_MAX_ALERT_FLG_EVTS + 1];
   TEXT               campAlertFlg[OBD_MAX_ALERT_FLG_EVTS + 1];
};


struct ObdSmsAlertInfo
{
   EnumObdAlertEvt    eventNum;
   INT32              smsDcs;
   addressType        smsOT;
   numberingPlan      smsNP;
   BOOLEAN            alertSuper;
   BOOLEAN            alertAdmin;
   TEXT               origAddr[MAX_MSISDN_LEN + 1];
   TEXT               smsMsg[MAX_SMS_MSG_LEN + 1];
};

struct ObdClientAlertInfo
{
   UINT32             clientId;
   EnumObdAlertMode   alertMode;
   TEXT               email[MAX_MAIL_LEN + 1];
   TEXT               alertNum[MAX_MSISDN_LEN + 1];
   TEXT               alertEvents[OBD_MAX_ALERT_EVTS + 1];
};


#endif
