// @(#) $Id: ObdConfigApi.h,v 1.1.4.3 2016/04/12 21:59:55 shijuc Exp $
//----------------------------------------------------------------------
// NAME
// ObdConfigApi.h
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
// Originated : Roopa A M                                    24-APR-2013
//----------------------------------------------------------------------
#ifndef INCL_OBD_CFG_DEF_H
#define INCL_OBD_CFG_DEF_H

#include "ObdUtil.h"
#include "ObdDbManager.h"
#include "ObdStructs.h"
#include "TssLimits.h"

#define MAX_DB_USER             TSS_MAX_DB_USER_LEN
#define MAX_DB_PASS             TSS_MAX_DB_PASS_LEN
#define MAX_SQL_STR_LEN         TSS_MAX_SQL_STR_LEN

enum EnumObdConfigType
{
   CONFIG_OBD_IPC      = 0x01,
   CONFIG_OBD_KERNEL   = 0x02,
   CONFIG_OBD_CHARGING = 0x04,
   CONFIG_OBD_SYSTEM   = 0x08,
   CONFIG_OBD_APPL     = 0x10,
   CONFIG_ALL          = 0xFF
};

class ObdConfigApi
{
   public:
      ObdConfigApi();

      ~ObdConfigApi();

      const char* GetVersion();

      BOOLEAN Init(UINT32 cfgType=CONFIG_ALL);

      BOOLEAN Init(ObdDbManager &dbObj, UINT32 cfgType=CONFIG_ALL);

      BOOLEAN ReloadConfig();

      BOOLEAN ReloadConfig(ObdDbManager &dbObj);

   protected:
      BOOLEAN ReadConfig(BOOLEAN initial=true);

      BOOLEAN ReadConfigFromDb(ObdDbManager &dbObj, BOOLEAN initial=true);

   private:
      UINT32            mConfigType;

   public:
      INT32              mSysDedicationStartTime;
      INT32              mSysDedicationEndTime;
      INT32              mSysDedicationDelAttempts;
      TEXT               mDedicationAppl[SS7_MAX_ADDRESS_LEN + 1];
      INT32              mDailyBillFlg;
      INT32              mGetImsiFlg;
      TEXT               mOpSenderId[SS7_MAX_ADDRESS_LEN + 1];

      INT32              mShmDedicateKey;
      UINT32             mSessionId;
      INT32              mSysOpSmsRsp;

      INT32              mSemBillingRecordKey;
      INT32              mShmBillingRecordKey;
      INT32              mNdcSnLength;
      INT32              mCgwErrLmt;
      INT32              mSendUnreg;
      INT32              mInRetryAttempts;
      TEXT               mHomeCc[OBD_MAX_CC_LEN + 1];

      BOOLEAN            mAllLogsRequired;
      BOOLEAN            mIsObdEnabled;

      int                mDbClient;
      TEXT               mDbName[IVR_MAX_DB_NAME_LEN];                  // Database Name
      TEXT               mDbUser[MAX_DB_USER];                  // User Name
      TEXT               mDbPass[MAX_DB_PASS];                  // Password

      //INT32             mChannelOutRangeStart;     
      //INT32             mChannelOutRangeEnd;      
      INT32             mObdNumOfChannels;
      INT32             mObdReservedPoolPercentage;
      INT32             mObdSharedPoolOverloadFactor;

      INT16             mHomeTz;
      TEXT              mCountryCode[OBD_MAX_CC_LEN + 1];

      INT32             mClientThrottleShmKey;
      INT32             mClientThrottleHTSemKey;
      INT32             mSystemThrottleShmKey;
      INT32             mChannelInfoShmKey;
      INT32             mClientAlertDetInfoKey;
      INT32             mSmsAlertDetInfoKey;
      BOOLEAN           mOverloadReservedChannelPool;
      double            mChannelRefereshInterval;
      INT32             mObdAvgCallDur;
      INT32             mObdQuotaFactor;
      INT32             mObdCalDurConsd;
      INT32             mClientDbSleep;
      INT32             mCampDbSleep;

      TEXT              mQLType1AppPrefix[IVR_MAX_XML_FILE_LEN+1];
      TEXT              mQLType2AppPrefix[IVR_MAX_XML_FILE_LEN+1];
      TEXT              mQLType3AppPrefix[IVR_MAX_XML_FILE_LEN+1];
      TEXT              mTTSTypeAppPrefix[IVR_MAX_XML_FILE_LEN+1];
      TEXT              mNTTSTypeAppPrefix[IVR_MAX_XML_FILE_LEN+1];
      float              mAgeFactor;

      INT16             mAlertNotiGgiInterface;
      INT32             mDispNAInprgSleepInterval;

      UINT32            mMinPercentAlertRecords;
};

#endif

