// @(#) $Id: ObdDbManager.h,v 1.1.4.3 2016/04/12 21:59:46 shijuc Exp $
//-----------------------------------------------------------------------------
// NAME           : ObdDbManager.h
//
// COPYRIGHT      : TSS -- Copyright (C) 2013 Tayana Software Solutions Pvt Ltd.,
//                  All rights reserved. No part of this computer program
//                  may be used or reproduced in any form by any
//                  means without prior written permission of
//                  Tayana Software Solutions Pvt Ltd.
//
// Originated     : Roopa A M                             Dated : 24-APR-2013
//-----------------------------------------------------------------------------

#ifndef OBD_DBMGR_H
#define OBD_DBMGR_H

#include <vector>

#include "SQLAPI.h"
#include "ObdStructs.h"
#include "ObdLimits.h"
#include "IvrUtil.h"
#include "ObdUtil.h"
#include <stdlib.h>
#include "GgiStructs.h"
#include "TssLimits.h"

#define MAX_DB_USER             TSS_MAX_DB_USER_LEN
#define MAX_DB_PASS             TSS_MAX_DB_PASS_LEN
#define MAX_SQL_STR_LEN         TSS_MAX_SQL_STR_LEN


#define OBD_DEFAULT_PREFETCH_ROWS 100
#define DB_NAME                   "ivr"
#define DB_USER                   "ivr"
#define DB_PASS                   "ivr"

#define OBD_PROV_VAL_REG_GET_DFT_OUT_PARAMS \
   provDetails.evrReason = lsCmd.Param ("o_result").asShort ();\
   provDetails.subsInfo.status = (EnumObdSubsStatus) lsCmd.Param ("o_subs_status").asShort ();\
   provDetails.pkgId = lsCmd.Param ("io_pkgid").asLong ();\
   provDetails.subsInfo.pkgInfo.pkgName.length = (UINT8)lsCmd.Param ("o_pkg_length").asShort ();\
      memcpy(&provDetails.subsInfo.pkgInfo.pkgName.data,\
      lsCmd.Param ("o_pkg_name").asBLob (), provDetails.subsInfo.pkgInfo.pkgName.length);\
   T(gTrace, printf ("=========================\n");\
         OBD_PRINT_SPACE;\
         printf ("%s: Result-------------:%d[\33[32m%s\33[0m]\n",\
            gProcessName, provDetails.evrReason,\
            IvrUtil::ConvertEvrReasonToStr(provDetails.evrReason));\
         OBD_PRINT_SPACE;\
         printf ("%s: SubsStatus---------:%d[%s]\n",\
            gProcessName, provDetails.subsInfo.status,\
            ObdUtil::ConvertSubsStatusToStr(provDetails.subsInfo.status));\
         OBD_PRINT_SPACE;\
         printf ("%s: SubsciptionType----:%d[%s]\n", gProcessName,\
            provDetails.subsInfo.subsType, ObdUtil::ConvertSubsTypeToStr(provDetails.subsInfo.subsType));\
         OBD_PRINT_SPACE;\
        printf ("%s: PkgName------------:%s[%d]", gProcessName,\
            provDetails.subsInfo.pkgInfo.pkgName.data,\
            provDetails.subsInfo.pkgInfo.pkgName.length);\
        printf ("\n");\
        OBD_PRINT_SPACE;\
        printf ("%s: ObdPkgId-----------:%ld\n",\
            gProcessName, provDetails.pkgId););

#define OBD_GET_DATE_PARAMS \
   provDetails.subsInfo.validityDate = (struct tm)lsCmd.Param ("o_validitydate").asDateTime ();\
   provDetails.subsInfo.expiryDate = (struct tm)lsCmd.Param ("o_expirydate").asDateTime ();\
   provDetails.subsInfo.dailyStartTime = (struct tm)lsCmd.Param ("o_daily_start_time").asDateTime ();\
   provDetails.subsInfo.dailyEndTime = (struct tm)lsCmd.Param ("o_daily_end_time").asDateTime ();\
   T(gTrace, printf ("%s: ValidityDate-------:%02d/%02d/%04d %02d:%02d:%02d\n",\
            gProcessName, provDetails.subsInfo.validityDate.tm_mday,\
            provDetails.subsInfo.validityDate.tm_mon + 1,\
            provDetails.subsInfo.validityDate.tm_year + 1900,\
            provDetails.subsInfo.validityDate.tm_hour,\
            provDetails.subsInfo.validityDate.tm_min,\
            provDetails.subsInfo.validityDate.tm_sec);\
         OBD_PRINT_SPACE;\
         printf ("%s: ExpiryDate---------:%02d/%02d/%04d %02d:%02d:%02d\n",\
            gProcessName, provDetails.subsInfo.expiryDate.tm_mday,\
            provDetails.subsInfo.expiryDate.tm_mon + 1,\
            provDetails.subsInfo.expiryDate.tm_year + 1900,\
            provDetails.subsInfo.expiryDate.tm_hour,\
            provDetails.subsInfo.expiryDate.tm_min,\
            provDetails.subsInfo.expiryDate.tm_sec);\
         OBD_PRINT_SPACE;\
         printf ("%s: DailyStrtTime------:%02d/%02d/%04d %02d:%02d:%02d\n",\
            gProcessName, provDetails.subsInfo.dailyStartTime.tm_mday,\
            provDetails.subsInfo.dailyStartTime.tm_mon + 1,\
            provDetails.subsInfo.dailyStartTime.tm_year + 1900,\
            provDetails.subsInfo.dailyStartTime.tm_hour,\
            provDetails.subsInfo.dailyStartTime.tm_min,\
            provDetails.subsInfo.dailyStartTime.tm_sec);\
         OBD_PRINT_SPACE;\
         printf ("%s: DailyEndTime-------:%02d/%02d/%04d %02d:%02d:%02d\n",\
            gProcessName, provDetails.subsInfo.dailyEndTime.tm_mday,\
            provDetails.subsInfo.dailyEndTime.tm_mon + 1,\
            provDetails.subsInfo.dailyEndTime.tm_year + 1900,\
            provDetails.subsInfo.dailyEndTime.tm_hour,\
            provDetails.subsInfo.dailyEndTime.tm_min,\
            provDetails.subsInfo.dailyEndTime.tm_sec););

#define OBD_GET_VALIDITY_MGR_PARAMS \
   lValidityReq.provDetails.subsInfo.subsType = (EnumBillingSubsType) lsCmd.Param ("o_subs_type").asShort ();\
      lValidityReq.provDetails.subsInfo.pkgInfo.pkgId = lsCmd.Param ("o_pkgid").asLong ();\
      lValidityReq.provDetails.subsInfo.subsId        = lsCmd.Param ("o_subsid").asLong ();\
      lValidityReq.provDetails.subsInfo.validityDate  = lsCmd.Param ("o_validity_date").asDateTime ();\
      lValidityReq.provDetails.subsInfo.expiryDate    = lsCmd.Param ("o_expiry_date").asDateTime ();\
      lValidityReq.backlog          = lsCmd.Param ("o_backlog").asShort ();\
      lValidityReq.totalRent        = lsCmd.Param ("o_rent").asShort ();\
      lValidityReq.dailyRent        = lsCmd.Param ("o_daily_renew_rent").asShort ();\
      lValidityReq.pkgRenewAmt      = lsCmd.Param ("o_renew_amt").asShort ();\
      lValidityReq.pkgRenewInterval = lsCmd.Param ("o_renew_interval").asShort ();\
      lValidityReq.gracePeriod      = lsCmd.Param ("o_grace_period").asShort ();\
      lValidityReq.sendSmsFlg       = lsCmd.Param ("o_sms_flg").asShort ();\
      lValidityReq.expired          = lsCmd.Param ("o_expired").asShort ();\
      lValidityReq.provDetails.subsInfo.languageId = lsCmd.Param ("o_languageid").asDateTime ();\
      lValidityReq.provDetails.subsInfo.pkgInfo.pkgName.length = (UINT8)lsCmd.Param ("o_pkg_length").asShort ();\
      memcpy(&lValidityReq.provDetails.subsInfo.pkgInfo.pkgName.data,\
      lsCmd.Param ("o_pkg_name").asBLob (), lValidityReq.provDetails.subsInfo.pkgInfo.pkgName.length);\
      T (gTrace, printf("%s: =================================\n", gProcessName);\
            OBD_PRINT_SPACE;\
            printf ("%s: SubsType-----------:%d\n",\
               gProcessName, lValidityReq.provDetails.subsInfo.subsType);\
            OBD_PRINT_SPACE;\
            printf ("%s: SubsId-------------:%ld\n",\
               gProcessName, lValidityReq.provDetails.subsInfo.subsId);\
            OBD_PRINT_SPACE;\
            printf ("%s: PkgId--------------:%ld\n",\
               gProcessName, lValidityReq.provDetails.subsInfo.pkgInfo.pkgId);\
            OBD_PRINT_SPACE;\
            printf ("%s: PkgName------------:%s[%d]", gProcessName,\
            lValidityReq.provDetails.subsInfo.pkgInfo.pkgName.data,\
            lValidityReq.provDetails.subsInfo.pkgInfo.pkgName.length);\
            printf ("\n");\
            OBD_PRINT_SPACE;\
            printf ("%s: RenewPkgAmt--------:%ld\n",\
               gProcessName, lValidityReq.pkgRenewAmt);\
            OBD_PRINT_SPACE;\
            printf ("%s: RenewInterval------:%d\n",\
               gProcessName, lValidityReq.pkgRenewInterval);\
            OBD_PRINT_SPACE;\
            printf ("%s: RenewDailyRent-----:%d\n",\
                  gProcessName, lValidityReq.dailyRent);\
            OBD_PRINT_SPACE;\
            printf ("%s: Backlog------------:%d\n",\
                  gProcessName, lValidityReq.backlog);\
            OBD_PRINT_SPACE;\
            printf ("%s: TotalRent----------:%d\n",\
                  gProcessName, lValidityReq.totalRent);\
            OBD_PRINT_SPACE;\
            printf ("%s: GracePeriod--------:%d\n",\
                  gProcessName, lValidityReq.gracePeriod);\
            OBD_PRINT_SPACE;\
            printf ("%s: SmsFlag------------:%d\n",\
                  gProcessName, lValidityReq.sendSmsFlg);\
            OBD_PRINT_SPACE;\
            printf ("%s: Expired------------:%d\n",\
                  gProcessName, lValidityReq.expired);\
            OBD_PRINT_SPACE;\
            printf ("%s: Validity dd/mm/yyyy:%02d/%02d/%04d\n",\
                  gProcessName, lValidityReq.provDetails.subsInfo.validityDate.tm_mday,\
                  1 + lValidityReq.provDetails.subsInfo.validityDate.tm_mon,\
                  lValidityReq.provDetails.subsInfo.validityDate.tm_year + 1900);\
            OBD_PRINT_SPACE;\
            printf ("%s: Expiry  dd/mm/yyyy:%02d/%02d/%04d\n",\
                  gProcessName, lValidityReq.provDetails.subsInfo.expiryDate.tm_mday,\
                  1 + lValidityReq.provDetails.subsInfo.expiryDate.tm_mon,\
                  lValidityReq.provDetails.subsInfo.expiryDate.tm_year + 1900););

using namespace std;

class  ObdDbManager
{
   public:

      ObdDbManager();

      ~ObdDbManager();

      //----------------------------------------------------------------
      DbErrorCodes   Connect();

      DbErrorCodes   Init(int lDbClient);
      DbErrorCodes   Init(TEXT* lDbName = "", TEXT* lUser = "", TEXT* lPasswd = "", int lDbClient = 1);

      DbErrorCodes   Disconnect();

      DbErrorCodes    Reconnect();

      DbErrorCodes    CheckDBStatus();

      void           CommitNow();

      //----------------------------------------------------------------
      DbErrorCodes    ErrorHandler(SAException&  err,TEXT*  funcName,TEXT* debugInfo = "");

      //----------------------------------------------------------------
      DbErrorCodes   ReadCfgNum (const TEXT * key, INT32 & Value, INT32 minVal, INT32 maxVal);

      DbErrorCodes   ReadCfgStr (const TEXT * key, TEXT * Value, INT32 minVal, INT32 maxVal);

      //----------------------------------------------------------------
      DbErrorCodes   ObdGetCampaign (int instanceId, int nodeId, ObdCampaign & rCampaign);
      DbErrorCodes ObdCampStrtTimeFetch( CampDet lCampDet,ObdTTSText &lObdTTSText);
      DbErrorCodes   ObdShdTTSParamFetch(ObdCampaign &rCampaign, ObdTTSText &lObdTTSText);
      DbErrorCodes   ObdUpdateTTSStatus(ObdTTSText &lObdTTSText);
      DbErrorCodes   ObdValSchCampaign ( ObdCampaign & rCampaign, INT16 lHomeTz, EnumIvrReason & lScheduler,ObdTTSText &lObdTTSText);
      DbErrorCodes   ObdTTSAPIDetFetch(ObdTTSText &lObdTTSText);
      //----------------------------------------------------------------
      DbErrorCodes   ObdFetchClientInfo (ObdClientInfo & rAlrtInfo, UINT32 & lRecCount);
      DbErrorCodes   UpdateRetryAtmptObdType4(ObdCallFlow & lObdCallFlow, INT16 lRetryFlag);
      DbErrorCodes   ObdUpdateClientAlrtFlg (ObdClientInfo & rAlrtInfo);

      DbErrorCodes   Updatetype4mast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[]);

      DbErrorCodes   ObdUpdateQuotaAdd (ObdClientInfo & rAlrtInfo);

      DbErrorCodes   ObdCheckAccntExpiry (ObdClientInfo & rAlrtInfo, INT16 & lExpiryFlg);

      DbErrorCodes   ObdCheckAccntCreation (ObdClientInfo & rAlrtInfo);

      DbErrorCodes   ObdCheckAccntRenewal (ObdClientInfo & rAlrtInfo);

      DbErrorCodes   ObdCheckAccntDeletion (ObdClientInfo & rAlrtInfo, INT32 & lFlg);

      DbErrorCodes   ObdQuotaResetInterval (ObdClientInfo & rClientInfo, INT16 & lFlg);

      //----------------------------------------------------------------
      DbErrorCodes   ObdFetchCampInfo (ObdCampInfo & rCampInfo, UINT32 & lRecCount);

      DbErrorCodes   ObdFetchCampInfo (UINT32 campId, UINT32 cid, ObdCampInfo & rCampInfo);

      DbErrorCodes   ObdUpdateCamp (ObdCampInfo & rCampInfo);
      DbErrorCodes   GetClientQuota(ObdCallFlow & lObdCallFlow,NObdTTSText & lNObdTTSText);
      //DbErrorCodes   ObdUpdateCampAlrtFlg (ObdCampInfo & rCampInfo);
      DbErrorCodes     ObdUpdateCampAlrtFlg (UINT32& ClientId, UINT32& CampId, TEXT* AlertFlg);

      //----------------------------------------------------------------
      DbErrorCodes   UpdateModuleInstanceStatus (EnumObdModuleId moduleId,
            int instanceId, int nodeId);

      DbErrorCodes   FetchSchedDet(ObdSchedule & lObdSchedule, INT32 &lClId, TEXT* lUser, TEXT* lpass);

      DbErrorCodes   InsertHttpSched(ObdSchedule lObdSchedule);

      DbErrorCodes   GetClientTptDetails(UINT32& ClientId, ObdClientTptInfo& rObdClientTptInfo);

      DbErrorCodes   GetClientTptDetails(ObdClientTptInfo& rObdClientTptInfo);

      DbErrorCodes   FetchSchdReq(ObdScheduleReq& lScheduleReq, UINT32&);
      //DbErrorCodes   FetchSchdReq(ObdScheduleReq& lScheduleReq, UINT32&, UINT32&,UINT32&,UINT32&,UINT32&);
      //DbErrorCodes   FetchSchdReq(ObdScheduleReq& lScheduleReq, UINT32&, CampDet& rCampDet);

      DbErrorCodes   FetchScheduleReq(ObdScheduleReq& lScheduleReq, UINT32&,ObdTTSText &lObdTTSText);

      DbErrorCodes   GetAvgCD(UINT32& ClientId, UINT32& CampId, INT32& AvgCD, INT32&, INT32&);

      //DbErrorCodes   UpdateSchdDet(ObdScheduleReq& ObdSchdReq,EnumObdScheduleStat status, int);
      DbErrorCodes   UpdateSchdDet(ObdScheduleReq& ObdSchdReq,EnumScheduleStatus status, int);

      DbErrorCodes   FetchObdCallFlow(ObdCallFlow & lObdCallFlow);

      DbErrorCodes   UpdateObdCallFlow(ObdCallFlow & lObdCallFlow, INT16 lStatus);

      DbErrorCodes   FetchObdCallFlowDet(ObdCallFlow lObdCallFlow, ObdCallFlow lTempObdCallFlow[], 
            UINT32 & lRecCount);

      DbErrorCodes   FetchObdLangDet(TEXT* lParam, TEXT* lType, TEXT* lFormate);
      
      DbErrorCodes  FetchObdType4Flow(ObdCallFlow & lObdCallFlow,NObdTTSText & lNObdTTSText);

      DbErrorCodes  UpdateObdType4(ObdCallFlow & lObdCallFlow, INT16 lStatus);
      //DbErrorCodes   UpdateSchdStatus(UINT32& CampId,EnumObdScheduleStat& status, int);

      DbErrorCodes   UpdateSchdStatus(UINT32& CampId,EnumScheduleStatus& status, int);

      //DbErrorCodes   UpdateCampStatus(UINT32& CampId,EnumObdCampStatus& status);
      DbErrorCodes   UpdateCampStatus(UINT32& CampId,EnumObdCampStatus& status, int ErrId);

      DbErrorCodes   UpdateDlStatus(UINT32& CampId,int status);

      DbErrorCodes   Updatetypemast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[], INT16 lPromptCount, INT16 lParamCount);

      DbErrorCodes   UpdateSchdStatus(UINT32& SchId,EnumScheduleStatus& status, UINT32 ErrId, UINT32 CallDur, UINT32 SetupDur, TEXT DtmfRcvd[],INT16 HomeTz,  UINT32 QuotaSet);

      DbErrorCodes  FetchDtmfCallFlow(ObdCallFlow & lObdCallFlow);

      DbErrorCodes  UpdateDtmfCallFlow(ObdCallFlow & lObdCallFlow, INT16 lStatus);

      DbErrorCodes  FetchDtmfCallFlowDet(ObdCallFlow lObdCallFlow, ObdCallFlow lTempObdCallFlow[IVR_NO_OF_SCHEDULE_RECORDS], UINT32 & lRecCount);

      DbErrorCodes  Updatenewtypemast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[]);

      DbErrorCodes  FetchObdType1Flow(ObdCallFlow & lObdCallFlow);

      DbErrorCodes  UpdateObdType1(ObdCallFlow & lObdCallFlow, INT16 lStatus);

      DbErrorCodes  Updatetype1mast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[]);

      DbErrorCodes  GetClientSchDetails(UINT32 ScheduleId, UINT32& ClientId, UINT32& CampId);

      DbErrorCodes  GetInPrgDet(UINT32& ClientId, UINT32& CampId, INT32& Count);

      DbErrorCodes  UpdateCampaignStatus(INT32& AppId, EnumObdCampStatus& status, INT32& Type);

      DbErrorCodes  UpdateCampStatusType(EnumObdCampStatus& status,INT32& Type,TEXT tblname[]);

      DbErrorCodes  GetClientAlertDet(ObdClientAlertInfo &lObdClientAlertInfo);

      DbErrorCodes  GetSmsAlertDet(ObdSmsAlertInfo &lObdSmsAlertInfo);  

      DbErrorCodes  InsertAlertMsgToGgiFrmtr(GgiGenMsg &lGgiGenMsg, TEXT dbname[]);

      DbErrorCodes  FetchCampDet(UINT32& CampId, CampDet& rCampDet, BOOLEAN OnlyInPrgFetch);

      DbErrorCodes  FetchNAInPrgReq(UINT32& CampId, INT32& Count, INT16& Attempt, struct tm& EndTime);

      DbErrorCodes  UpdateDispatcherStatus(UINT32& campId, UINT8 status, UINT32 clientId=0);

   public:
      SAString        mPrefetchRows;
      SAConnection    mConnection;
      SAConnection    mAlrtConn;

      SAConnection    mSchConnection;
      SAConnection    mSchUpConnection;
      SAConnection    mTptConn;
      SAConnection    mCampConn;
      SACommand       mCommand;
      SAClient_t      mDbClient;

      TEXT            mDbName[IVR_MAX_DB_NAME_LEN];                  // Database Name
      TEXT            mDbUser[MAX_DB_USER];                  // User Name
      TEXT            mDbPass[MAX_DB_PASS];                  // Password

      TEXT            mLogText[MAX_LOG_TEXT_LEN];            // Log Text
      TEXT            mSqlStr[OBD_MAX_SQL_STR_LEN];          // Sql String
};

#endif

