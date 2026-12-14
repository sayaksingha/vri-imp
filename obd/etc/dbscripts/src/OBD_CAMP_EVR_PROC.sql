--  @(#) $Id: OBD_CAMP_EVR_PROC.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CAMP_EVR_PROC                       */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CAMP_EVR_PROC;
//
CREATE PROCEDURE OBD_CAMP_EVR_PROC()
BEGIN

SET @EVT_OBD_SCHEDULE                     = 51;
SET @EVT_OBD_DISPATCH                     = 52;
SET @EVT_OBD_RSP                          = 53;
SET @EVT_OBD_RETRY_DISPATCH               = 54;
SET @EVT_OBD_RETRY_RSP                    = 55;

SET @CAS_IVR_OBD_SUCCESS                  = 51;
SET @CAS_IVR_OBD_FAILURE                  = 52;
SET @CAS_IVR_OBD_SUBMITTED                = 53;

SET @RSN_OBD_SCHLD_HOLIDAY                = 201;
SET @RSN_OBD_SCHLD_EXPIRY                 = 202;
SET @RSN_OBD_SCHLD_DL_ACTIVE              = 203;
SET @RSN_OBD_SCHLD_INVALID_TIMEZONE       = 204;
SET @RSN_OBD_SCHLD_INVALID_TIMEFRAME      = 205;
SET @RSN_OBD_SCHLD_SYSTEM_BL              = 206;
SET @RSN_OBD_SCHLD_CAMP_EXCEEDED          = 207;
SET @RSN_OBD_SCHLD_SUCCESS                = 208;
SET @RSN_OBD_RESCHLD_SUCCESS              = 209;
SET @RSN_OBD_RETRY_RESCHLD_SUCCESS        = 210;
SET @RSN_OBD_SCHLD_COMPLETE_BL            = 211;
SET @RSN_OBD_SCHLD_CLIENT_BL              = 212;

SET @RSN_OBD_DSPTCH_EXPIRY                = 221;
SET @RSN_OBD_DSPTCH_NO_QUOTA              = 222;
SET @RSN_OBD_DSPTCH_THROTTLE              = 223;
SET @RSN_OBD_SYS_ERR                      = 224;
SET @RSN_OBD_DB_ERR                       = 225;
SET @RSN_OBD_DSPTCH_SUCCESS               = 226;
SET @RSN_OBD_TPT_SUCCESS                  = 228;
SET @RSN_OBD_TPT_INVALID_CLIENT           = 227;
SET @RSN_OBD_TPT_RESERVE_POOL_OVERLOADED  = 229;
SET @RSN_OBD_TPT_NO_CHANNEL               = 230;
SET @RSN_OBD_TPT_INVALID_CATEGORY         = 231;
SET @RSN_OBD_TPT_EXCEEDED                 = 232;
SET @RSN_OBD_TPT_NO_QUOTA                 = 233;

SET @RSN_OBD_RSP_NO_REACH                 = 241;
SET @RSN_OBD_RSP_SWITCH_OFF               = 242;
SET @RSN_OBD_RSP_NO_ANSWER                = 243;
SET @RSN_OBD_RSP_BUSY                     = 244;
SET @RSN_OBD_RSP_REJECT                   = 245;
SET @RSN_OBD_RSP_FAX                      = 246;
SET @RSN_OBD_RSP_ANS_MACHINE              = 247;
SET @RSN_OBD_RSP_INVALID_NUMBER           = 248;
SET @RSN_OBD_RSP_FREE_CHANNEL             = 249;
SET @RSN_OBD_RSP_SMS_SENT                 = 250;
SET @RSN_OBD_RSP_OTHERS                   = 251;
SET @RSN_OBD_RSP_CHANNEL_NOT_AVAILABLE    = 252;

SET @IVR                                  = 0;
SET @SMS                                  = 1;
SET @USSD                                 = 2;
SET @GUI                                  = 3;
SET @VALIDITY                             = 4;

END;
//
