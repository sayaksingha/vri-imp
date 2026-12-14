static const char* id="@(#) $Id: ObdDbManager.cc,v 1.1.4.3.2.1 2016/05/12 01:09:01 mram Exp $";
//---------------------------------------------------------------------------------
//  NAME       :  ObdDbManager.cc
//
// COPYRIGHT      : TSS -- Copyright (C) 2013 Tayana Software Solutions Pvt Ltd.,
//                  All rights reserved. No part of this computer program
//                  may be used or reproduced in any form by any
//                  means without prior written permission of
//                  Tayana Software Solutions Pvt Ltd.
//
// Originated  :  Roopa A M                                    Dated: 24-APR-2013
//---------------------------------------------------------------------------------
#include "ObdDbManager.h"

extern  int      errno;
UINT32            gDbClientVal;
//-------------------------------------------------------------
// METHOD      : ObdDbManager
// DESCRIPTION : constructor
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdDbManager::ObdDbManager()
{
   memset(mDbName, 0, IVR_MAX_DB_NAME_LEN);
   memset(mDbUser, 0, MAX_DB_USER);
   memset(mDbPass, 0, MAX_DB_PASS);

   mPrefetchRows.Format ("%d", OBD_DEFAULT_PREFETCH_ROWS);
}

//-------------------------------------------------------------
// METHOD      : ~ObdDbManager
// DESCRIPTION : Destructor
// PARAMETER   : None
// RETURN      : BOOLEAN
//-------------------------------------------------------------
ObdDbManager::~ObdDbManager()
{
   this->Disconnect();
}

//-------------------------------------------------------------------------------
// METHOD      : commit
// DESCRIPTION : Default Destructor
// PARAMETER   : no arguments
// RETURN      : no return value
//-------------------------------------------------------------------------------
void ObdDbManager::CommitNow()
{
   mConnection.Commit();
}

//-------------------------------------------------------------
// METHOD        : Init()
// DESCRIPTION   :
// PARAMETER     : None
// RETURN        : success/failure status
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::Init(int lDbClient)
{

   gDbClientVal = lDbClient;
   TEXT*   lpTempPtr = NULL;
   TEXT    lLogText[MAX_LOG_TEXT_LEN + 1]= "";

   lpTempPtr = getenv("OBD_DB_NAME");


   if (NULLPTR == lpTempPtr)
      strncpy(mDbName, DB_NAME, IVR_MAX_DB_NAME_LEN - 1);
   else
      strncpy(mDbName, lpTempPtr, IVR_MAX_DB_NAME_LEN - 1);

   lpTempPtr = getenv("OBD_DB_USER");

   if (NULLPTR == lpTempPtr)
      strncpy(mDbUser, DB_USER, MAX_DB_USER - 1);
   else
      strncpy(mDbUser, lpTempPtr, MAX_DB_USER - 1);

   lpTempPtr = getenv("OBD_DB_PASS");

   if (NULLPTR == lpTempPtr)
      strncpy(mDbPass, DB_PASS, MAX_DB_PASS - 1);
   else
      strncpy(mDbPass, lpTempPtr, MAX_DB_PASS - 1);

   if(lDbClient == 1)
      mDbClient = SA_MySQL_Client;
   else if(lDbClient == 10)
      mDbClient = SA_PostgreSQL_Client;
   else
      mDbClient = SA_Oracle_Client;

   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "Connecting to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d Original mDbClient %d", mDbName, mDbUser,
         ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"),lDbClient,mDbClient);
   T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););

   try
   {
      mConnection.setClient(mDbClient);
      mConnection.Connect(mDbName,  mDbUser, mDbPass, mDbClient);
      mConnection.setAutoCommit (SA_AutoCommitOn);
      mConnection.setOption("store");
      mCommand.setConnection (&mConnection);

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Connected to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d Original mDbClient %d", mDbName, mDbUser,
            ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL"  :"Oracle"),lDbClient,mDbClient);
      gLog.GenerateLog(DBP08 , lLogText);
      T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););

      return DB_NO_ERR;
   }

   catch(SAException& e)
   {
      this->ErrorHandler(e,"Init()");
      return DB_INIT_ERR;
   }
}

//-------------------------------------------------------------
// METHOD        : Init()
// DESCRIPTION   :
// PARAMETER     : None
// RETURN        : success/failure status
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::Init(TEXT* lDbName, TEXT* lUser, TEXT* lPasswd, int lDbClient)
{
   TEXT*   lpTempPtr = NULL;
   TEXT    lLogText[MAX_LOG_TEXT_LEN + 1]= "";

   if(lDbName[0] != '\0')
   {
      strncpy(mDbName, lDbName, IVR_MAX_DB_NAME_LEN - 1);
   }
   else
   {
      lpTempPtr = getenv("OBD_DB_NAME");
      if (NULLPTR != lpTempPtr)
         strncpy(mDbName, lpTempPtr, IVR_MAX_DB_NAME_LEN - 1);
   }

   if (lUser[0] != '\0')
   {
      strncpy(mDbUser, lUser, MAX_DB_USER - 1);
   }
   else
   {
      lpTempPtr = getenv("OBD_DB_USER");
      if (NULLPTR != lpTempPtr)
         strncpy(mDbUser, lpTempPtr, MAX_DB_USER - 1);
   }

   if (lPasswd[0] != '\0')
   {
      strncpy(mDbPass, lPasswd, MAX_DB_PASS - 1);
   }
   else
   {
      lpTempPtr = getenv("OBD_DB_PASS");
      if (NULLPTR != lpTempPtr)
         strncpy(mDbPass, lpTempPtr, MAX_DB_PASS - 1);
   }

   if(lDbClient == 1)
      mDbClient = SA_MySQL_Client;
   else if(lDbClient == 10)
      mDbClient = SA_PostgreSQL_Client;
   else
      mDbClient = SA_Oracle_Client;


   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "Connecting to Database lDbName:%s DbUser:%s DbClient:%s lDbClient: %d  mDbClient: %d",
         mDbName, mDbUser,
         ((mDbClient == SA_MySQL_Client)?"MySQL" :
          (mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"),
         lDbClient, mDbClient);

   T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
   try
   {
      mConnection.setClient(mDbClient);
      mConnection.setAutoCommit (SA_AutoCommitOn);
      mCommand.setConnection (&mConnection);

      snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "Connecting to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d", mDbName, mDbUser,
            ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"
            ),mDbClient);
      gLog.GenerateLog(DBP08 , lLogText);
      T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););

      return DB_NO_ERR;
   }

   catch(SAException& e)
   {
      this->ErrorHandler(e,"Init(With Connect Param)");
      return DB_INIT_ERR;
   }
   return DB_NO_ERR;
}

//-------------------------------------------------------------
// METHOD      : Disconnect
// DESCRIPTION :
// PARAMETER   : None
// RETURN      : success/failure status
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::Disconnect()
{
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1]= "";

   try
   {
      if(mConnection.isConnected())
      {
         mConnection.Disconnect();
         snprintf(lLogText, MAX_LOG_TEXT_LEN, "Disconnected from Database");
         gLog.GenerateLog(DBP09, lLogText);
      }

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      this->ErrorHandler(e,"disconnect()");
      return DB_INIT_ERR;
   }
}

//-------------------------------------------------------------
// METHOD      : Reconnect
// DESCRIPTION : Disconnects and Connects again
// PARAMETER   :
// RETURN      : BOOLEAN
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::Reconnect()
{
   DbErrorCodes lDbErr = DB_NO_ERR;
   TEXT lLogText[MAX_LOG_TEXT_LEN+1] = "";
   try
   {
      if (mConnection.isConnected ())
         mConnection.Disconnect ();

      if(!mConnection.isConnected ())
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Connecting to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d", mDbName, mDbUser,
               ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"
               ),mDbClient);
         T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););

         mConnection.Connect (mDbName, mDbUser, mDbPass, mDbClient);
         mConnection.setAutoCommit (SA_AutoCommitOn);
         mCommand.setConnection (&mConnection);
      }

      gLog.GenerateLog (DBP08);
   }

   catch (SAException & e)
   {
      T (gTrace, printf ("%s: Exception while Reconnecting to DB\n",
               gProcessName););

      return this->ErrorHandler (e, "Reconnect ()");
   }

   return lDbErr;
}

//-------------------------------------------------------------
// METHOD      : CheckDBStatus
// DESCRIPTION : Chacking Status of Database
// PARAMETER   :
// RETURN      : BOOLEAN
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::CheckDBStatus()
{
   DbErrorCodes   lDbErr = DB_NO_ERR;
   TEXT lLogText[MAX_LOG_TEXT_LEN+1]="";

   try
   {

      if (mConnection.isAlive ())
      {


       lDbErr = DB_NO_ERR;

      }
      else if (mConnection.isConnected ())
      {

         mConnection.Disconnect ();


         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Connecting to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d", mDbName, mDbUser,
               ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"
               ),mDbClient);
         T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog (DBP08,lLogText);
         mConnection.Connect (mDbName, mDbUser, mDbPass, mDbClient);
         mConnection.setAutoCommit (SA_AutoCommitOn);
         mCommand.setConnection (&mConnection);
         gLog.GenerateLog (DBP08);

      }
      else
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN, " Re-establishing the connection for database ");
         T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
gLog.GenerateLog (DBP08,lLogText);

         mConnection.Disconnect ();
       

         mConnection.Connect (mDbName, mDbUser, mDbPass, mDbClient);
         mConnection.setAutoCommit (SA_AutoCommitOn);
         mCommand.setConnection (&mConnection);
         //gLog.GenerateLog (DBP08);

         return DB_UNKNOWN_ERR;
      }

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      T (gTrace, printf ("%s: Exception while checking Db Status\n",
               gProcessName););
      return this->ErrorHandler (e, "CheckDBStatus()");
   }
}


//------------------------------------------------------------------------------
// METHOD      : ErrorHandler
// DESCRIPTION : This function  sets global errno depending upon error retrived
//               from database and generates appropriate log
// PARAMETER   : Reference to SAException , Function Name , Debug Information
// RETURN      : success/failure status
//-------------------------------------------------------------------------------
DbErrorCodes ObdDbManager::ErrorHandler(SAException& err, TEXT* funcName, TEXT* debugInfo)
{
   TEXT            lErrMsg[MAX_LOG_TEXT_LEN];
   DbErrorCodes     lDbError;
   TEXT            lLogText[MAX_LOG_TEXT_LEN+1]="";
   snprintf(lErrMsg, MAX_LOG_TEXT_LEN, "DBP: Func:%s Arg:%s Err:%s,Code %d",
         funcName,debugInfo,(const char *)err.ErrText(),err.ErrNativeCode());

   TERR(gTrace, printf("%s: %s\n", gProcessName, lErrMsg););

   switch(err.ErrNativeCode())
   {
      case 1:
         {
            lDbError = DB_UNIQUE_KEY_VIOLATION_ERR;
            gLog.GenerateLog(DBP04, lErrMsg);
         }
         break;

      case 1403:
         {
            lDbError = DB_NO_RECORD_FOUND_ERR;
            gLog.GenerateLog(DBP03, lErrMsg);
         }
         break;

      case 1012:
      case 1034:
      case 1092:
      case 3113:
      case 3114:
      case 12514:
      case 12519:
      case 12541:
      case 12571:
      case 2006:  //MySQL server has gone away,Code 2006 (DB_CLIENT = 1)
      case 0:
      case -1: //SQLAPI - API client not set
      case 2013:
      case 2014:  // MySql - Commands out of sync; you can't run this command now
         {
            gLog.GenerateLog (DBP00, lErrMsg);
            try
            {
               if (mConnection.isConnected ())
                  mConnection.Disconnect ();

               snprintf(lLogText, MAX_LOG_TEXT_LEN,
                     "Connecting to Database lDbName:%s DbUser:%s DbClient:%s mDbClient %d", mDbName, mDbUser,
                     ((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" : "Oracle"
                     ),mDbClient);
               T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(DBP08, lLogText);

               mConnection.Connect (mDbName, mDbUser, mDbPass, mDbClient);
               mCommand.setConnection (&mConnection);

               T (gTrace, printf ("%s: DbName:%s DbUser:%s DbClient:%s Connected to Db\n",
                        gProcessName, mDbName, mDbUser,((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL"  :"Oracle")););
               gLog.GenerateLog (DBP08);
               return  DB_NO_ERR;
            }
            catch (SAException & e)
            {
               T (gTrace, printf ("%s: DbName:%s DbUser:%s DbClient:%s Failed to Connect\n",
                        gProcessName, mDbName, mDbUser,((mDbClient == SA_MySQL_Client)?"MySQL" :(mDbClient == SA_PostgreSQL_Client )? "PostgreSQL" :"Oracle")););
     
               snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "%s: DbName:%s DbUser:%s DbClient:%s Failed to Connect\n",
         gProcessName, mDbName, mDbUser,
         (mDbClient == SA_MySQL_Client) ? "MySQL" :
         (mDbClient == SA_PostgreSQL_Client) ? "PostgreSQL" : "Oracle");

gLog.GenerateLog(OBD_SCH01, lLogText);

                     gLog.GenerateLog(DBP08, lLogText);


               usleep (100);
            }
            lDbError = DB_CONNECT_FAILURE_ERR;
         }
         break;

      default:
         {
            lDbError = DB_UNKNOWN_ERR;
            //gLog.GenerateLog(DBP07, lErrMsg, UNKNOWN);
            gLog.GenerateLog(DBP07, lErrMsg);	         
         }
         break;
   }

   return lDbError;
}

//----------------------------------------------------------------------
// METHOD      : ReadCfgNum
// DESCRIPTION : Reads the configuration details from the
//               CONFIG_DETAILS table.
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ReadCfgNum (const TEXT * key, INT32 & cfgVal,
      INT32 minVal, INT32 maxVal)
{
   TEXT lCfgStr[MAX_LOG_TEXT_LEN + 1] = "";
   INT32 lCfgVal = 0;
   DbErrorCodes lDbErr;

   // Number can't go beyond 10 digits in a 32 bit machine
   lDbErr = this->ReadCfgStr (key, lCfgStr, 1, 14);
   if (DB_NO_ERR != lDbErr)
   {
      return lDbErr;
   }

   lCfgVal = atol (lCfgStr);

   if (lCfgVal < minVal || lCfgVal > maxVal)
   {
      TERR (gTrace,
            printf ("%s: %s Parameter Value exceeds boundary values.\n",
               gProcessName, key););
      return DB_UNKNOWN_ERR;
   }

   cfgVal = lCfgVal;

   return DB_NO_ERR;
}

//----------------------------------------------------------------------
// METHOD      : ReadCfgStr
// DESCRIPTION : Reads the string configuration details from the
//               CONFIG_DETAILS table.
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ReadCfgStr (const TEXT * key, TEXT * Value,
      INT32 minStrLen, INT32 maxStrLen)
{
   static BOOLEAN lsCmdSet = false;
   static SACommand lsCmd;
   int lRecordCnt = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      //if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
         //T(gTrace, printf("%s: DB API Client : %s\n", gProcessName,
         //            ((mConnection.Client() == SA_MySQL_Client)?"MySQL":"Oracle")););
         lsCmd.setConnection (&mConnection);

         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT VALUE "
               "  FROM IVR_CONFIG_MAIN "
               " WHERE CONFIG_KEY = :key "
               "   AND (LENGTH(VALUE) >= :minval "
               "   AND LENGTH(VALUE) <= :maxval)");

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("key").setAsString () = key;
      lsCmd.Param ("minval").setAsLong () = minStrLen;
      lsCmd.Param ("maxval").setAsLong () = maxStrLen;
      lsCmd.Execute ();
      while(true == lsCmd.FetchNext ())
      {
         lRecordCnt++;
         strcpy (Value, lsCmd.Field ("VALUE").asString ());
         while(true == lsCmd.FetchNext ());
         //lsCmd.FetchLast ();
      }

      if(lRecordCnt > 0)
         return DB_NO_ERR;
      else
         return DB_NO_RECORD_FOUND_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ReadCfgStr()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateModuleInstanceStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateModuleInstanceStatus (EnumObdModuleId moduleId,
      int instanceId, int nodeId)
{
   static SACommand lsCmd;
   static BOOLEAN lsCmdSet = false;

   try
   {
      TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

      if (false == lsCmdSet)
      {
         lsCmd.setConnection (&mConnection);

         sprintf (lSqlStr, "manage_obd_process_instances");
         lsCmd.setCommandText (lSqlStr);

         lsCmdSet = true;
      } 

      //-------------- Set Input Parameters -------------------------
      lsCmd.Param ("i_moduleid").setAsLong () = (EnumObdModuleId) moduleId;
      lsCmd.Param ("i_instanceid").setAsUShort () = instanceId;
      lsCmd.Param ("i_nodeid").setAsUShort () = nodeId;

      lsCmd.Execute ();
      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "UpdateModuleInstanceStatus()");
   }
}

//--------------------------------------------------------------------//
//----------------------- SCHEDULER SPECIFIC -------------------------//
//--------------------------------------------------------------------//
//----------------------------------------------------------------------
// METHOD      : ObdGetCampaign ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdGetCampaign (int instanceId, int nodeId, 
      ObdCampaign & rCampaign)
{
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   static SACommand lsCmd;
//   static BOOLEAN lsCmdSet = false;
 BOOLEAN lsCmdSet = false;

   memset(&rCampaign, 0, sizeof(rCampaign));

   DbErrorCodes lDbErr = CheckDBStatus();

   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

      if (lsCmdSet == false)
      {
         lsCmd.setConnection (&mConnection);


         memset(&lSqlStr, 0, sizeof(lSqlStr));

         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID, a.CAMP_ID "
                  " FROM OBD_CAMPAIGN_MAST a, OBD_CLIENT_MAST b, OBD_DL_MAST c "
                  " WHERE a.LAUNCH_TIME <= NOW() AND a.END_TIME >= NOW() "
                  " AND (a.CAMP_STATUS = 0 OR a.CAMP_STATUS = 9 OR a.CAMP_STATUS = 11) "
                  " AND a.SEQUENCE = 0 AND b.CLIENT_STATUS = 0 "
                  " AND a.LIST_ID = c.DL_ID AND c.DL_STATUS != 2 "
                  " AND a.CLIENT_ID = b.CLIENT_ID "
                  " AND b.IN_PROGRESS < (SELECT VALUE::int FROM IVR_CONFIG_MAIN "
                  " WHERE CONFIG_KEY = 'SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT') "
                  " ORDER BY b.PRIORITY DESC");
         }
         else {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID, a.CAMP_ID "
                  " FROM OBD_CAMPAIGN_MAST a, OBD_CLIENT_MAST b, OBD_DL_MAST c "
                  " WHERE a.LAUNCH_TIME <= SYSDATE() AND a.END_TIME >= SYSDATE() "
                  " AND (a.CAMP_STATUS = %d OR a.CAMP_STATUS = %d OR a.CAMP_STATUS = %d) "
                  " AND a.SEQUENCE = 0 AND b.CLIENT_STATUS = %d "
                  " AND a.LIST_ID = c.DL_ID AND c.DL_STATUS != %d "
                  " AND a.CLIENT_ID = b.CLIENT_ID "
                  " AND b.IN_PROGRESS < (SELECT VALUE FROM IVR_CONFIG_MAIN "
                  " WHERE CONFIG_KEY = 'SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT') "
                  " ORDER BY b.PRIORITY DESC",
                  OBD_CAMP_STATUS_CREATED, OBD_CAMP_STATUS_RESCHEDULED,
                  OBD_CAMP_STATUS_RETRY_RESCHEDULED, OBD_CLIENT_ACTIVE,
                  OBD_DL_STATUS_IN_USE);
         }

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;

      }
      T(gTrace, printf ("%s: Get Camp TBR ---- 1\n", gProcessName););


      try {
   

         lsCmd.Execute();
      }
      catch (SAException &ex) {
         //  lsCmdSet = false;  // Reset on failure
         // Handle error, log message
         DbErrorCodes lDbErr = CheckDBStatus();

         if (DB_NO_ERR != lDbErr)
         {
            lsCmdSet = false;
            snprintf (lLogText, MAX_LOG_TEXT_LEN,
         "GetCampaign exception is gettingi 1   ");
   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP08, lLogText);

            return lDbErr;
         }
      }
      //lsCmd.Execute ();


      if(true == lsCmd.FetchNext ())
      {

         T(gTrace, printf ("%s: Get Camp TBR ---- 3\n", gProcessName););
         //       rCampaign.clientId = lsCmd["CLIENT_ID"].asLong ();
         //     rCampaign.campId   = lsCmd["CAMP_ID"].asLong ();

         rCampaign.clientId = lsCmd.Field ("client_id").asLong ();
         rCampaign.campId   = lsCmd.Field ("camp_id").asLong ();
         //------------------------------------------------------------
         T (gTrace, printf ("%s: \33[33m========= ObdGetCampaign ======\33[0m\n", gProcessName);
               OBD_PRINT_SPACE;
               printf ("%s: ClientId-----------:%d\n", gProcessName, rCampaign.clientId);
               OBD_PRINT_SPACE;
               printf ("%s: CampId-------------:%d\n", gProcessName, rCampaign.campId);
               OBD_PRINT_SPACE;
               printf("%s: =====================================\n", gProcessName););


      }
      else
      {


         return DB_NO_RECORD_FOUND_ERR;


      }



      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      ErrorHandler (e, "ObdGetCampaign ()");
      return DB_CONNECT_FAILURE_ERR;
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdValSchCampaign ()
// DESCRIPTION : Function validates the campaign and schedules it
// PARAMETER   : ObdCampaign
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdValSchCampaign (ObdCampaign & rCampaign, 
      INT16 lHomeTz, EnumIvrReason & lScheduler,ObdTTSText &lObdTTSText)
{
   //static BOOLEAN     lsCmdSet = false;
   TEXT            lLogText[MAX_LOG_TEXT_LEN+1]="";
   BOOLEAN     lsCmdSet = false;
   static SACommand   lsCmd;
   static SACommand lsSelCmd;
   BOOLEAN lsSelCmdSet = false;

   static SACommand lsSelApiCmd;
   BOOLEAN lsSelApiCmdSet = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      lsSelCmdSet = false;
      return lDbErr;
   }

   try
   {
      lsCmd.setConnection (&mConnection);
      /*lsCmd.setCommandText(
            "CALL obd_val_and_sch_camp_proc("
            ":i_client_id, :i_campid, :i_home_tz, "
            ":o_scheduler, :o_tz_flg, :o_gmt_tz_flg, "
            ":o_holiday_flg, :o_list_id, :o_rec_cnt, "
            ":o_bl_cnt, :o_launch_time, :o_end_time, "
            ":o_camp_type, :o_camp_status, :o_camp_quota, "
            ":o_used_quota, :o_cal_limit, :o_caller_id)");
*/
      if (mDbClient == SA_PostgreSQL_Client) {
         lsCmd.setCommandText(
               "CALL obd_val_and_sch_camp_proc("
               ":i_client_id, :i_campid, :i_home_tz, "
               ":o_scheduler, :o_tz_flg, :o_gmt_tz_flg, "
               ":o_holiday_flg, :o_list_id, :o_rec_cnt, "
               ":o_bl_cnt, :o_launch_time, :o_end_time, "
               ":o_camp_type, :o_camp_status, :o_camp_quota, "
               ":o_used_quota, :o_cal_limit, :o_caller_id)");

         lsCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsCmd.Param("i_client_id").setAsShort() = (short)rCampaign.clientId;

         lsCmd.Param("i_campid").setParamType(SA_dtShort);
         lsCmd.Param("i_campid").setAsShort() = (short)rCampaign.campId;

         lsCmd.Param("i_home_tz").setParamType(SA_dtShort);
         lsCmd.Param("i_home_tz").setAsShort() = lHomeTz;

         short clientId = (short)rCampaign.clientId;
         short campId = (short)rCampaign.campId;
         short homeTz = lHomeTz;

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "Fetching schedule status | i_client_id=%d i_campid=%d i_home_tz=%d",
               clientId, campId, homeTz);
         T (gTrace, printf ("%s: %s\n", gProcessName, lLogText););
         /*     lsCmd.Param("o_scheduler").setParamType(SA_dtShort);

                lsCmd.Param("o_tz_flg").setParamType(SA_dtShort);
                lsCmd.Param("o_gmt_tz_flg").setParamType(SA_dtShort);

                lsCmd.Param("o_holiday_flg").setParamType(SA_dtShort);

                lsCmd.Param("o_list_id").setParamType(SA_dtLong);
                lsCmd.Param("o_rec_cnt").setParamType(SA_dtLong);
                lsCmd.Param("o_bl_cnt").setParamType(SA_dtLong);

                lsCmd.Param("o_launch_time").setParamType(SA_dtDateTime);
                lsCmd.Param("o_end_time").setParamType(SA_dtDateTime);

                lsCmd.Param("o_camp_type").setParamType(SA_dtShort);
                lsCmd.Param("o_camp_status").setParamType(SA_dtShort);
                lsCmd.Param("o_camp_quota").setParamType(SA_dtLong);
                lsCmd.Param("o_used_quota").setParamType(SA_dtShort);
                lsCmd.Param("o_cal_limit").setParamType(SA_dtShort);

                lsCmd.Param("o_caller_id").setParamType(SA_dtString);
                */

         //         lsCmd.Param ("o_scheduler").setParamType (SA_dtNumeric);

         lsCmd.Param("o_scheduler").setParamType(SA_dtShort);
         lsCmd.Param ("o_tz_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_gmt_tz_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_holiday_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_list_id").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_rec_cnt").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_bl_cnt").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_launch_time").setParamType (SA_dtDateTime);
         lsCmd.Param ("o_end_time").setParamType (SA_dtDateTime);
         lsCmd.Param ("o_camp_type").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_camp_status").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_camp_quota").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_used_quota").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_cal_limit").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_caller_id").setParamType (SA_dtString);
      }
      else {
         lsCmd.setCommandText("OBD_VAL_AND_SCH_CAMP_PROC");
         //--------------i Set Input Parameters -------------------------
         lsCmd.Param ("i_client_id").setParamType (SA_dtNumeric);
         lsCmd.Param ("i_campid").setParamType (SA_dtNumeric);
         lsCmd.Param ("i_home_tz").setParamType (SA_dtNumeric);

         lsCmd.Param ("i_client_id").setAsLong () = rCampaign.clientId;
         lsCmd.Param ("i_campid").setAsLong ()    = rCampaign.campId;
         lsCmd.Param ("i_home_tz").setAsLong ()   = lHomeTz;

         lsCmd.Param ("o_scheduler").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_tz_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_gmt_tz_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_holiday_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_list_id").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_rec_cnt").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_bl_cnt").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_launch_time").setParamType (SA_dtDateTime);
         lsCmd.Param ("o_end_time").setParamType (SA_dtDateTime);
         lsCmd.Param ("o_camp_type").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_camp_status").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_camp_quota").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_used_quota").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_cal_limit").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_caller_id").setParamType (SA_dtString);
      }


      lsCmd.Execute ();

      /*      lScheduler = (EnumIvrReason)lsCmd.Param("o_scheduler").asShort();
              rCampaign.timeZoneFlg = lsCmd.Param("o_tz_flg").asShort();
              rCampaign.gmtTzFlg = lsCmd.Param("o_gmt_tz_flg").asShort();
              rCampaign.holidayFlg = lsCmd.Param("o_holiday_flg").asShort();

              rCampaign.listId = lsCmd.Param("o_list_id").asLong();
              rCampaign.listRecCnt = lsCmd.Param("o_rec_cnt").asLong();
              rCampaign.listblCnt = lsCmd.Param("o_bl_cnt").asLong();

              rCampaign.launchTime = lsCmd.Param("o_launch_time").asDateTime();
              rCampaign.endTime = lsCmd.Param("o_end_time").asDateTime();

              rCampaign.campType = (EnumObdCampType)lsCmd.Param("o_camp_type").asShort();
              rCampaign.campStatus = (EnumObdCampStatus)lsCmd.Param("o_camp_status").asShort();

              rCampaign.campQuota = lsCmd.Param("o_camp_quota").asLong();
              rCampaign.usedQuota = lsCmd.Param("o_used_quota").asShort();
              rCampaign.callLimit = lsCmd.Param("o_cal_limit").asShort();
              */
      if (mDbClient == SA_PostgreSQL_Client) {
         if(lsCmd.FetchNext()){   

            lScheduler = (EnumIvrReason) lsCmd["o_scheduler"].asShort ();
            rCampaign.timeZoneFlg = lsCmd["o_tz_flg"].asShort ();
            //        rCampaign.timeZoneFlg = lsCmd["o_tz_flg"].asShort ();
            rCampaign.gmtTzFlg = lsCmd["o_gmt_tz_flg"].asShort ();
            rCampaign.holidayFlg = lsCmd["o_holiday_flg"].asShort ();
            rCampaign.listId = lsCmd["o_list_id"].asLong ();
            rCampaign.listRecCnt = lsCmd["o_rec_cnt"].asLong ();
            rCampaign.listblCnt = lsCmd["o_bl_cnt"].asLong ();
            rCampaign.launchTime = lsCmd["o_launch_time"].asDateTime ();
            rCampaign.endTime = lsCmd["o_end_time"].asDateTime ();
            rCampaign.campType = (EnumObdCampType) lsCmd["o_camp_type"].asLong ();
            rCampaign.campStatus = (EnumObdCampStatus) lsCmd["o_camp_status"].asLong ();
            rCampaign.campQuota = lsCmd["o_camp_quota"].asShort ();
            rCampaign.usedQuota = lsCmd["o_used_quota"].asShort ();
            rCampaign.callLimit = lsCmd["o_cal_limit"].asShort ();
            strcpy(rCampaign.callerId, lsCmd["o_caller_id"].asString ());
         }
      }
      else {
         lScheduler = (EnumIvrReason) lsCmd.Param("o_scheduler").asShort();
         rCampaign.timeZoneFlg = lsCmd.Param("o_tz_flg").asShort();
         rCampaign.gmtTzFlg = lsCmd.Param("o_gmt_tz_flg").asShort();
         rCampaign.holidayFlg = lsCmd.Param("o_holiday_flg").asShort();
         rCampaign.listId = lsCmd.Param("o_list_id").asLong();
         rCampaign.listRecCnt = lsCmd.Param("o_rec_cnt").asLong();
         rCampaign.listblCnt = lsCmd.Param("o_bl_cnt").asLong();
         rCampaign.launchTime = lsCmd.Param("o_launch_time").asDateTime();
         rCampaign.endTime = lsCmd.Param("o_end_time").asDateTime();
         rCampaign.campType = (EnumObdCampType) lsCmd.Param("o_camp_type").asLong();
         rCampaign.campStatus = (EnumObdCampStatus) lsCmd.Param("o_camp_status").asLong();
         rCampaign.campQuota = lsCmd.Param("o_camp_quota").asShort();
         rCampaign.usedQuota = lsCmd.Param("o_used_quota").asShort();
         rCampaign.callLimit = lsCmd.Param("o_cal_limit").asShort();
         strcpy(rCampaign.callerId, lsCmd.Param("o_caller_id").asString());
      }

      strcpy(rCampaign.callerId, lsCmd.Param("o_caller_id").asString());
      T (gTrace, printf ("%s: \33[33m====== ObdValSchCampaign ======\33[0m\n", gProcessName);
            OBD_PRINT_SPACE;
            printf ("%s: Scheduler----------:%s[%d]\n", gProcessName, 
               IvrUtil::ConvertEvrReasonToStr(lScheduler), lScheduler);
            OBD_PRINT_SPACE;
            printf ("%s: TzFlag-------------:%d\n", gProcessName, rCampaign.timeZoneFlg);
            OBD_PRINT_SPACE;
            printf ("%s: GmtTzFlag----------:%d\n", gProcessName, rCampaign.gmtTzFlg);
            OBD_PRINT_SPACE;
            printf ("%s: HolidayFlg---------:%d\n", gProcessName, rCampaign.holidayFlg);
            OBD_PRINT_SPACE;
            printf ("%s: ListId-------------:%d\n", gProcessName, rCampaign.listId);
            OBD_PRINT_SPACE;
            printf ("%s: RecCount-----------:%d\n", gProcessName, rCampaign.listRecCnt);
            OBD_PRINT_SPACE;
            printf ("%s: BlCount------------:%d\n", gProcessName, rCampaign.listblCnt);
            OBD_PRINT_SPACE;
            printf ("%s: LaunchTime---------:%02d/%02d/%04d %02d:%02d:%02d\n", gProcessName, 
               rCampaign.launchTime.tm_mday, 
               rCampaign.launchTime.tm_mon + 1, 
               rCampaign.launchTime.tm_year + 1900, 
               rCampaign.launchTime.tm_hour, 
               rCampaign.launchTime.tm_min,
               rCampaign.launchTime.tm_sec);
            OBD_PRINT_SPACE;
            printf ("%s: EndTime------------:%02d/%02d/%04d %02d:%02d:%02d\n", gProcessName, 
                  rCampaign.endTime.tm_mday,
                  rCampaign.endTime.tm_mon + 1,
                  rCampaign.endTime.tm_year + 1900,
                  rCampaign.endTime.tm_hour,
                  rCampaign.endTime.tm_min,
                  rCampaign.endTime.tm_sec);
            OBD_PRINT_SPACE;
            printf ("%s: CampType-----------:%s[%d]\n", gProcessName, 
                  ObdUtil::ConvertCampTypeToStr (rCampaign.campType), rCampaign.campType);
            OBD_PRINT_SPACE;
            printf ("%s: CampStatus---------:%s[%d]\n", gProcessName, 
                  ObdUtil::ConvertCampStatusToStr (rCampaign.campStatus), rCampaign.campStatus);
            OBD_PRINT_SPACE;
            printf ("%s: CampQuota----------:%d\n", gProcessName, rCampaign.campQuota);
            OBD_PRINT_SPACE;
            printf ("%s: UsedQuota----------:%d\n", gProcessName, rCampaign.usedQuota);
            OBD_PRINT_SPACE;
            printf ("%s: CallLimit----------:%d\n", gProcessName, rCampaign.callLimit);
            OBD_PRINT_SPACE;
            printf ("%s: CallerId-----------:%s\n", gProcessName, rCampaign.callerId););

            while(lsCmd.FetchNext());

      try
      {
         if(!lsSelCmdSet)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
            lsSelCmd.setConnection(&mConnection);
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT dl_type,dl_id FROM obd_dl_mast "
                  "WHERE dl_id =:i_dlId and client_id =:i_client_id");

            lsSelCmd.setCommandText(lSqlStr);
            lsSelCmd.Param("i_client_id").setParamType(SA_dtShort);
            lsSelCmd.Param("i_client_id").setAsShort() = (short)rCampaign.clientId;
            lsSelCmd.Param("i_dlId").setParamType(SA_dtShort);
            lsSelCmd.Param("i_dlId").setAsShort() = (short)rCampaign.listId;

            lsSelCmdSet = true;
         }

         lsSelCmd.Execute();
         if (lsSelCmd.FetchNext())
         {
            lObdTTSText.dlType     = lsSelCmd.Field("dl_type").asLong();
            lObdTTSText.dlId       = lsSelCmd.Field("dl_id").asLong();
            lObdTTSText.campId = rCampaign.campId;
            lObdTTSText.clientId = rCampaign.clientId;
         }

         if(lObdTTSText.dlType ==4)
         {
            if(!lsSelApiCmdSet)
            {
               TEXT lSqlStr2[MAX_SQL_STR_LEN + 1] = "";
               lsSelApiCmd.setConnection(&mConnection);
               snprintf(lSqlStr2, MAX_SQL_STR_LEN,
                     "SELECT vtm.voice_value, otvm.model_value "
                     "FROM obd_campaign_mast ocm "
                     "JOIN obd_model_voice_map mvm ON ocm.model_id = mvm.model_id AND ocm.voice_type_id = mvm.voice_type_id "
                     "JOIN obd_tts_voice_model otvm ON ocm.model_id = otvm.model_id "
                     "JOIN voice_type_mast vtm ON ocm.voice_type_id = vtm.voice_type_id "
                     "WHERE ocm.client_id = :i_client_id "
                     "AND ocm.camp_id = :i_camp_id");

               lsSelApiCmd.setCommandText(lSqlStr2);

               // Set parameters
               lsSelApiCmd.Param("i_client_id").setParamType(SA_dtShort);
               lsSelApiCmd.Param("i_client_id").setAsShort() = (short)lObdTTSText.clientId;
               lsSelApiCmd.Param("i_camp_id").setParamType(SA_dtShort);
               lsSelApiCmd.Param("i_camp_id").setAsShort() = (short)lObdTTSText.campId;

               lsSelApiCmdSet = true;
            }

            lsSelApiCmd.Execute();
            if (lsSelApiCmd.FetchNext())
            {

               strncpy(lObdTTSText.modelId, lsSelApiCmd.Field("model_value").asString(), sizeof(lObdTTSText.modelId) - 1);
               strncpy(lObdTTSText.voiceId, lsSelApiCmd.Field("voice_value").asString(), sizeof(lObdTTSText.voiceId) - 1);
               return DB_NO_ERR;
            }
            else{
               return DB_NO_RECORD_FOUND_ERR;
            }
         }
      }
      catch(SAException &e)
      {
         lsCmdSet = false;

         return ErrorHandler(e, "ObdValSchCampaign()");
      }

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      lsSelCmdSet =false;
      return ErrorHandler (e, "ObdValSchCampaign()");
   }
}

//--------------------------------------------------------------------//
//----------------------- ALERT MGR SPECIFIC -------------------------//
//--------------------------------------------------------------------//
//----------------------------------------------------------------------
// METHOD      : ObdFetchClientInfo ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdFetchClientInfo (ObdClientInfo & rAlrtInfo, UINT32 & lRecCount)
{
   static SACommand lsCmd;
   static SACommand lsUpCmd;
   static SACommand lsCntCmd;
   static SACommand lsFlgUpCmd;
   BOOLEAN lsCmdSet = false;
   BOOLEAN lsUpCmdSet = false;
   BOOLEAN lsCntCmdSet = false;
   BOOLEAN lsFlgUpCmdSet = false;

   lRecCount = 0;

   TEXT   lAlertEvt[OBD_MAX_ALERT_EVTS + 1] = "";

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      lsUpCmdSet = false;
      lsCntCmdSet = false;
      lsFlgUpCmdSet = false;
      return lDbErr;
   }
   try
   {
      TEXT lSqlStr[OBD_MAX_SQL_STR_LEN + 1] = "";

      if (lsCmdSet == false)
      {

         lsCmd.setConnection (&mConnection);

         memset(&lSqlStr, 0, sizeof(lSqlStr));

         if (mDbClient == SA_PostgreSQL_Client) {
            /*        snprintf (lSqlStr, MAX_SQL_STR_LEN,
                      "SELECT CLIENT_ID, CLIENT_NAME, EMAIL_ID, PHONE_NUM, QUOTA_TYPE, CALL_LIMIT,"
                      " ALLOCATED_QUOTA, AVAILABLE_QUOTA, ADD_TO_CURRENT_QUOTA, QUOTA_RESET_INTERVAL,"
                      " CREATION_DATE, ACTIVATION_DATE, EXPIRY_DATE, RENEWAL_FLAG, TIME_ZONE_FLAG,"
                      " GMT_TIME_ZONE_FLAG, HOLIDAY_FLAG, CLIENT_STATUS, PRIORITY, ALERT_FLAG, ALERT_EVENTS,"
                      " ALERT_MODE, LIMIT_CONTROL, THRESHOLD_PERCENTAGE"
                      " FROM OBD_CLIENT_MAST"
                      "WHERE POSITION('1' IN ALERT_EVENTS) > 0 AND SUBSTRING(ALERT_FLAG FROM 1 FOR 1) = '0'"
                      " LIMIT 1");
                      */
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT CLIENT_ID, CLIENT_NAME, EMAIL_ID, PHONE_NUM, QUOTA_TYPE, CALL_LIMIT, "
                  "ALLOCATED_QUOTA, AVAILABLE_QUOTA, ADD_TO_CURRENT_QUOTA, QUOTA_RESET_INTERVAL, "
                  "CREATION_DATE, ACTIVATION_DATE, EXPIRY_DATE, RENEWAL_FLAG, TIME_ZONE_FLAG, "
                  "GMT_TIME_ZONE_FLAG, HOLIDAY_FLAG, CLIENT_STATUS, PRIORITY, ALERT_FLAG, ALERT_EVENTS, "
                  "ALERT_MODE, LIMIT_CONTROL, THRESHOLD_PERCENTAGE "
                  "FROM OBD_CLIENT_MAST "
                     "WHERE   (POSITION('1' IN ALERT_EVENTS) >= 0)"
                     "AND (POSITION('0' IN ALERT_FLAG) = 1)"
         "LIMIT 1");

         }
         else
         {
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT CLIENT_ID, CLIENT_NAME, EMAIL_ID, PHONE_NUM, QUOTA_TYPE, CALL_LIMIT,"
                  " ALLOCATED_QUOTA, AVAILABLE_QUOTA, ADD_TO_CURRENT_QUOTA, QUOTA_RESET_INTERVAL,"
                  " CREATION_DATE, ACTIVATION_DATE, EXPIRY_DATE, RENEWAL_FLAG, TIME_ZONE_FLAG,"
                  " GMT_TIME_ZONE_FLAG, HOLIDAY_FLAG, CLIENT_STATUS, PRIORITY, ALERT_FLAG, ALERT_EVENTS,"
                  " ALERT_MODE, LIMIT_CONTROL, THRESHOLD_PERCENTAGE"
                  " FROM OBD_CLIENT_MAST"
                  " WHERE (INSTR(ALERT_EVENTS, 1) >= 0) AND (INSTR(ALERT_FLAG, 0) = 1) LIMIT 1");

         }

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      } 

      lsCmd.Execute ();

      //-------------- Get Output Parameters ------------------------
      if(true == lsCmd.FetchNext ())
      {

         TEXT lStr[2] = "";
         rAlrtInfo.clientId = lsCmd.Field ("CLIENT_ID").asLong ();
         strcpy(rAlrtInfo.clientName, lsCmd.Field ("CLIENT_NAME").asString ());
         strcpy(rAlrtInfo.email, lsCmd.Field ("EMAIL_ID").asString ());
         strcpy(rAlrtInfo.msisdn, lsCmd.Field ("PHONE_NUM").asString ());

         strcpy(lStr, lsCmd.Field ("QUOTA_TYPE").asString ());

         if (lStr[0] == 'P')
         {
            rAlrtInfo.quotaType = OBD_QUOTA_SHARED;
         }
         else if (lStr[0] == 'R')
         {
            rAlrtInfo.quotaType = OBD_QUOTA_RESERVED;
         }

         rAlrtInfo.callLmt = lsCmd.Field ("CALL_LIMIT").asLong ();
         rAlrtInfo.allocatedQuota = lsCmd.Field ("ALLOCATED_QUOTA").asLong ();
         rAlrtInfo.availableQuota = lsCmd.Field ("AVAILABLE_QUOTA").asLong ();
         rAlrtInfo.addToCurQuota = lsCmd.Field ("ADD_TO_CURRENT_QUOTA").asLong ();
         rAlrtInfo.quotaResetIntr = (EnumObdQuotaInterval) 
            lsCmd.Field ("QUOTA_RESET_INTERVAL").asLong ();
         rAlrtInfo.createdDate = lsCmd.Field ("CREATION_DATE").asDateTime ();
         rAlrtInfo.activationDate = lsCmd.Field ("ACTIVATION_DATE").asDateTime ();
         rAlrtInfo.expiryDate = lsCmd.Field ("EXPIRY_DATE").asDateTime ();
         rAlrtInfo.renewFlg = lsCmd.Field ("RENEWAL_FLAG").asShort ();
         rAlrtInfo.tzFlg = lsCmd.Field ("TIME_ZONE_FLAG").asShort ();
         rAlrtInfo.gmtTzFlg = lsCmd.Field ("GMT_TIME_ZONE_FLAG").asShort ();
         rAlrtInfo.holidayFlg = lsCmd.Field ("HOLIDAY_FLAG").asShort ();
         rAlrtInfo.clientStatus = (EnumObdClientStatus) lsCmd.Field ("CLIENT_STATUS").asLong ();
         rAlrtInfo.clientPri = (EnumClientPriority) lsCmd.Field ("PRIORITY").asLong ();
         strcpy(rAlrtInfo.alertFlg, lsCmd.Field ("ALERT_FLAG").asString ());
         //strcpy(rAlrtInfo.alertEvt, lsCmd.Field ("ALERT_EVENTS").asString ());
         strcpy(lAlertEvt, lsCmd.Field ("ALERT_EVENTS").asString ());
         rAlrtInfo.alertMode =  (EnumObdAlertMode) lsCmd.Field ("ALERT_MODE").asLong ();
         rAlrtInfo.lmtCtrl = lsCmd.Field ("LIMIT_CONTROL").asLong ();
         rAlrtInfo.thresholdPercent = lsCmd.Field ("THRESHOLD_PERCENTAGE").asLong ();

         rAlrtInfo.alertEvt[0] = 0;
         strcpy(&rAlrtInfo.alertEvt[1],lAlertEvt);
         //------------------------------------------------------------
         T (gTrace, printf ("%s: \33[33m=====  ObdFetchClientInfo  ====\33[0m\n", gProcessName);
               OBD_PRINT_SPACE;
               printf ("%s: ClientId-----------:%d\n", gProcessName, rAlrtInfo.clientId);
               OBD_PRINT_SPACE;
               printf ("%s: ClientName---------:%s\n", gProcessName, rAlrtInfo.clientName);
               OBD_PRINT_SPACE;
               printf ("%s: Email--------------:%s\n", gProcessName, rAlrtInfo.email);
               OBD_PRINT_SPACE;
               printf ("%s: Msisdn-------------:%s\n", gProcessName, rAlrtInfo.msisdn);
               OBD_PRINT_SPACE;
               printf ("%s: QuotaType----------:%d[%s]\n", gProcessName, rAlrtInfo.quotaType,
                  ObdUtil::ConvertPoolCategoryToStr(rAlrtInfo.quotaType));
               OBD_PRINT_SPACE;
               printf ("%s: CallLmt------------:%d\n", gProcessName, rAlrtInfo.callLmt);
               OBD_PRINT_SPACE;
               printf ("%s: AllocQuota---------:%d\n", gProcessName, rAlrtInfo.allocatedQuota);
               OBD_PRINT_SPACE;
               printf ("%s: AvailQuota---------:%d\n", gProcessName, rAlrtInfo.availableQuota);
               OBD_PRINT_SPACE;
               printf ("%s: AddToCurQuota------:%d\n", gProcessName, rAlrtInfo.addToCurQuota);
               OBD_PRINT_SPACE;
               printf ("%s: QuotRestIntrval----:%s[%d]\n", gProcessName, 
                     ObdUtil::ConvertQuotaIntervalToStr(rAlrtInfo.quotaResetIntr),
                     rAlrtInfo.quotaResetIntr);
               OBD_PRINT_SPACE;
               printf ("%s: RenewFlg-----------:%d\n", gProcessName, rAlrtInfo.renewFlg);
               OBD_PRINT_SPACE;
               printf ("%s: TzFlg--------------:%d\n", gProcessName, rAlrtInfo.tzFlg);
               OBD_PRINT_SPACE;
               printf ("%s: GmtTzFlg-----------:%d\n", gProcessName, rAlrtInfo.gmtTzFlg);
               OBD_PRINT_SPACE;
               printf ("%s: HolidayFlg---------:%d\n", gProcessName, rAlrtInfo.holidayFlg);
               OBD_PRINT_SPACE;
               printf ("%s: ClientStatus-------:%d[%s]\n", gProcessName, rAlrtInfo.clientStatus,
                     ObdUtil::ConvertClientStatusToStr(rAlrtInfo.clientStatus));
               OBD_PRINT_SPACE;
               printf ("%s: Priority-----------:%d\n", gProcessName, rAlrtInfo.clientPri);
               OBD_PRINT_SPACE;
               printf ("%s: AlertFlg-----------:%s\n", gProcessName, rAlrtInfo.alertFlg);
               OBD_PRINT_SPACE;
               printf ("%s: AlertEvent---------:%s\n", gProcessName, rAlrtInfo.alertEvt);
               OBD_PRINT_SPACE;
               printf ("%s: AlertMode----------:%d[%s]\n", gProcessName, rAlrtInfo.alertMode,
                     ObdUtil::ConvertAlertModeToStr(rAlrtInfo.alertMode));
               OBD_PRINT_SPACE;
               printf ("%s: LmitCtrl-----------:%d\n", gProcessName, rAlrtInfo.lmtCtrl);
               OBD_PRINT_SPACE;
               printf ("%s: ThresholdPercntg---:%d\n", gProcessName, rAlrtInfo.thresholdPercent);
               OBD_PRINT_SPACE;
               printf("%s: =====================================\n", gProcessName););

               while(lsCmd.FetchNext());

         TEXT lFlg[OBD_MAX_ALERT_FLG_EVTS + 1] = "";

         strcpy(lFlg, rAlrtInfo.alertFlg);
         lFlg[OBD_CLIENT_FLG_PROCESS] = '1';
         strcpy(rAlrtInfo.alertFlg, lFlg);

         if(!lsUpCmdSet)
         {

            TEXT  lSqlStr1[MAX_SQL_STR_LEN + 1] = "";

            lsUpCmd.setConnection (&mConnection);
            snprintf (lSqlStr1, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                  " SET ALERT_FLAG = :cflg"
                  " WHERE CLIENT_ID = :cid");
            lsUpCmd.setCommandText (lSqlStr1);

            lsUpCmdSet = true;
         }

         lsUpCmd.Param ("cflg").setAsString () = lFlg;
         lsUpCmd.Param ("cid").setAsLong () = rAlrtInfo.clientId;
         lsUpCmd.Execute ();
         int lrows = lsUpCmd.RowsAffected ();
         T(gTrace, printf("%s: Rowsprocessed-----------------:%d\n", gProcessName, lrows););
         while(lsUpCmd.FetchNext());

         if(!lsCntCmdSet)
         {
            TEXT  lSqlStr2[MAX_SQL_STR_LEN + 1] = "";

            lsCntCmd.setConnection (&mConnection);

            /*   snprintf (lSqlStr2, MAX_SQL_STR_LEN, "SELECT COUNT(*) AS REC_COUNT"
                 " FROM OBD_CLIENT_MAST"
                 " WHERE (INSTR(ALERT_EVENTS,1)>=0) AND (INSTR(ALERT_FLAG, 0) = 1)");
                 */

            if (mDbClient == SA_PostgreSQL_Client) {
               snprintf (lSqlStr2, MAX_SQL_STR_LEN,
                     "SELECT COUNT(*) AS REC_COUNT "
                     "FROM OBD_CLIENT_MAST "
                      "WHERE   (POSITION('1' IN ALERT_EVENTS) >= 0)"
                     "AND (POSITION('0' IN ALERT_FLAG) = 1)");

//                     "WHERE POSITION('1' IN ALERT_EVENTS) > 0 AND SUBSTRING(ALERT_FLAG, 1, 1) = '0'");

            }else {
               snprintf (lSqlStr2, MAX_SQL_STR_LEN, "SELECT COUNT(*) AS REC_COUNT"
                     " FROM OBD_CLIENT_MAST"
                     " WHERE (INSTR(ALERT_EVENTS,1)>=0) AND (INSTR(ALERT_FLAG, 0) = 1)");
            }
            lsCntCmd.setCommandText (lSqlStr2);
            lsCntCmdSet = true;

            lsCntCmd.Execute ();
         }


         if(true == lsCntCmd.FetchNext ())
         {
            lRecCount = lsCntCmd.Field ("REC_COUNT").asLong ();

            T (gTrace, printf ("%s: RecCount---------------:%d\n", 
                     gProcessName, lRecCount););

         while(lsCntCmd.FetchNext());

         if (!lRecCount)
         {
            if(!lsFlgUpCmdSet)
            {
               TEXT  lSqlStr3[MAX_SQL_STR_LEN + 1] = "";

               lsFlgUpCmd.setConnection (&mConnection);

               /*                  snprintf (lSqlStr3, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                                   " SET ALERT_FLAG = CONCAT(0, SUBSTRING(ALERT_FLAG, 2, 19))");
                                   */

               if (mDbClient == SA_PostgreSQL_Client) {
                  snprintf (lSqlStr3, MAX_SQL_STR_LEN,
                        "UPDATE OBD_CLIENT_MAST "
                        "SET ALERT_FLAG = '0' || SUBSTRING(ALERT_FLAG FROM 2 FOR 19)");
               }
               else {
                  snprintf (lSqlStr3, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                        " SET ALERT_FLAG = CONCAT(0, SUBSTRING(ALERT_FLAG, 2, 19))");
               }
               lsFlgUpCmd.setCommandText (lSqlStr3);

               lsFlgUpCmdSet = true;
            }

            lsFlgUpCmd.Execute ();
            INT32 lrows = lsFlgUpCmd.RowsAffected ();

            T (gTrace, printf ("%s: RowsAffected----------:%d\n", 
                     gProcessName, lrows););

            while(lsFlgUpCmd.FetchNext());

            return DB_NO_ERR;
         }
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
      return DB_NO_ERR;
   }
   else
   {

      return DB_NO_RECORD_FOUND_ERR;
   }
}

catch (SAException & e)
{
   lsCmdSet = false;
   lsUpCmdSet = false;
   lsCntCmdSet = false;
   lsFlgUpCmdSet = false;
   ErrorHandler (e, "ObdFetchClientInfo ()");
   return DB_CONNECT_FAILURE_ERR;
}
}

//----------------------------------------------------------------------
// METHOD      : ObdUpdateClientAlrtFlg
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdUpdateClientAlrtFlg (ObdClientInfo & rAlrtInfo)
{
   static SACommand   lsUpCmd;
   static BOOLEAN     lsUpCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsUpCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " UPDATE OBD_CLIENT_MAST"
               " SET ALERT_FLAG = :flg"
               " WHERE CLIENT_ID = :cid");
         lsUpCmd.setCommandText (lSqlStr);
         lsUpCmdSet = true;
      }

      lsUpCmd.Param ("cid").setAsLong()    = rAlrtInfo.clientId;
      lsUpCmd.Param ("flg").setAsString () = rAlrtInfo.alertFlg;

      lsUpCmd.Execute ();
      while(lsUpCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch(SAException& e)
   {
      lsUpCmdSet = false;
      return ErrorHandler(e, "ObdUpdateClientAlrtFlg ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdUpdateQuotaAdd ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdUpdateQuotaAdd (ObdClientInfo & rAlrtInfo)
{
   static SACommand   lsUpCmd;
   static BOOLEAN     lsUpCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsUpCmdSet == false)
      {

         lsUpCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
       lsUpCmd.setCommandText ("CALL obd_client_add_quota(:i_client_id, :i_quota, :i_alert_flg)");
         
         }else {
               lsUpCmd.setCommandText ("OBD_CLIENT_ADD_QUOTA");
         }
         lsUpCmdSet = true;
      }

      if(mDbClient == SA_PostgreSQL_Client) {
         lsUpCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsUpCmd.Param("i_client_id").setAsShort() = (short)rAlrtInfo.clientId;

         lsUpCmd.Param("i_quota").setParamType(SA_dtShort);
         lsUpCmd.Param("i_quota").setAsShort() = (short)rAlrtInfo.addToCurQuota;

         lsUpCmd.Param("i_alert_flg").setParamType(SA_dtString);
         lsUpCmd.Param("i_alert_flg").setAsString() = rAlrtInfo.alertFlg;

      }else{
         lsUpCmd.Param ("i_client_id").setAsLong()    = rAlrtInfo.clientId;
         lsUpCmd.Param ("i_quota").setAsLong () = rAlrtInfo.addToCurQuota;
         lsUpCmd.Param ("i_alert_flg").setAsString () = rAlrtInfo.alertFlg;
      }
      lsUpCmd.Execute ();
      while(lsUpCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch(SAException& e)
   {
      lsUpCmdSet = false;
      return ErrorHandler(e, "ObdUpdateQuotaAdd ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdCheckAccntExpiry ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdCheckAccntExpiry (ObdClientInfo & rAlrtInfo, INT16 & lExpiryFlg)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         lsCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
            lsCmd.setCommandText("CALL obd_alert_on_accnt_expiry(:i_client_id, :o_expiry_flg)");
         }else{
            lsCmd.setCommandText ("OBD_ALERT_ON_ACCNT_EXPIRY");
         }
         lsCmdSet = true;
      }

      if (mDbClient == SA_PostgreSQL_Client) {
         lsCmd.Param("i_client_id").setParamType(SA_dtShort); 
         lsCmd.Param("i_client_id").setAsShort() = (short)rAlrtInfo.clientId;

         lsCmd.Param("o_expiry_flg").setParamType(SA_dtShort);

      }else{

         //--------------i Set Input Parameters -------------------------
         lsCmd.Param ("i_client_id").setParamType (SA_dtNumeric);
         lsCmd.Param ("o_expiry_flg").setParamType (SA_dtNumeric);
         lsCmd.Param ("i_client_id").setAsLong () = rAlrtInfo.clientId;
      }
      lsCmd.Execute ();
      if (mDbClient == SA_PostgreSQL_Client) {
         lExpiryFlg = lsCmd["o_expiry_flg"].asShort ();
      }else{
         lExpiryFlg = lsCmd.Param("o_expiry_flg").asLong ();
      }
      T (gTrace, printf ("%s: ExpiryFlg----------:%d\n", gProcessName, lExpiryFlg););

      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdCheckAccntExpiry ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdCheckAccntCreation ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdCheckAccntCreation (ObdClientInfo & rAlrtInfo)
{
   static SACommand   lsCmd;
   static SACommand   lsUpCmd;
   static SACommand   lsEvtUpCmd;
   static BOOLEAN     lsCmdSet   = false;
   static BOOLEAN     lsUpCmdSet = false;
   static BOOLEAN     lsEvtUpCmdSet = false;
   UINT32 lCount = 0;
   TEXT   lAlrtEvt[OBD_MAX_ALERT_EVTS + 1] = "";

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      lsUpCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT COUNT(*) AS cnt"
               " FROM OBD_CLIENT_MAST"
               " WHERE CLIENT_ID = :cid and CLIENT_STATUS = %d", OBD_CLIENT_CREATED);

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cid").setAsLong () = rAlrtInfo.clientId;
      lsCmd.Execute ();


      if (true == lsCmd.FetchNext ())
      {

         lCount = lsCmd.Field ("cnt").asLong ();

         while(lsCmd.FetchNext());

         //strncpy(lAlrtEvt, rAlrtInfo.alertEvt, OBD_MAX_ALERT_EVTS);
         //strcpy(lAlrtEvt, rAlrtInfo.alertEvt);
         strcpy(lAlrtEvt, &rAlrtInfo.alertEvt[1]);
         lAlrtEvt[OBD_ALERT_ACCOUNT_CREATION] = '0';

         if(lsEvtUpCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
            lsEvtUpCmd.setConnection (&mConnection);
            /*   snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                 " SET ALERT_EVENTS = :event"
                 " WHERE CLIENT_ID = :cid AND"
                 " SUBSTRING(ALERT_EVENTS, %d, 1) = 1", OBD_ALERT_ACCOUNT_CREATION);
                 */

            if (mDbClient == SA_PostgreSQL_Client) {
               snprintf (lSqlStr, MAX_SQL_STR_LEN,
                     "UPDATE OBD_CLIENT_MAST "
                     "SET ALERT_EVENTS = :event "
                     "WHERE CLIENT_ID = :cid AND "
                     "SUBSTRING(ALERT_EVENTS, %d, 1) = '1'", OBD_ALERT_ACCOUNT_CREATION);
            }else{
               snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                     " SET ALERT_EVENTS = :event"
                     " WHERE CLIENT_ID = :cid AND"
                     " SUBSTRING(ALERT_EVENTS, %d, 1) = 1", OBD_ALERT_ACCOUNT_CREATION);
            }


            lsEvtUpCmd.setCommandText (lSqlStr);
            lsEvtUpCmdSet = true;
         }

         lsEvtUpCmd.Param ("cid").setAsLong ()  = rAlrtInfo.clientId;
         lsEvtUpCmd.Param ("event").setAsString () = lAlrtEvt;


         lsEvtUpCmd.Execute ();
         INT16 lRowsAffected = lsEvtUpCmd.RowsAffected();


         T(gTrace, printf("%s: RowsAffected(Evt)-----------%d\n", gProcessName, lRowsAffected););
         while(lsEvtUpCmd.FetchNext());

         if(lsUpCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
            lsUpCmd.setConnection (&mConnection);
            /*            snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                          " SET CLIENT_STATUS = %d WHERE CLIENT_ID = :cid AND CLIENT_STATUS = %d"
                          " AND DAY(ACTIVATION_DATE) = DAY(SYSDATE())", 
                          OBD_CLIENT_ACTIVE, OBD_CLIENT_CREATED);

*/

            if (mDbClient == SA_PostgreSQL_Client) {
               snprintf (lSqlStr, MAX_SQL_STR_LEN,
                     "UPDATE OBD_CLIENT_MAST "
                     "SET CLIENT_STATUS = %d "
                     "WHERE CLIENT_ID = :cid "
                     "AND CLIENT_STATUS = %d "
                     "AND EXTRACT(DAY FROM ACTIVATION_DATE) = EXTRACT(DAY FROM CURRENT_DATE)",
                     OBD_CLIENT_ACTIVE, OBD_CLIENT_CREATED);
            }else{
               snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
                     " SET CLIENT_STATUS = %d WHERE CLIENT_ID = :cid AND CLIENT_STATUS = %d"
                     " AND DAY(ACTIVATION_DATE) = DAY(SYSDATE())",
                     OBD_CLIENT_ACTIVE, OBD_CLIENT_CREATED);
            }
            lsUpCmd.setCommandText (lSqlStr);
            lsUpCmdSet = true;
         }

         lsUpCmd.Param ("cid").setAsLong ()  = rAlrtInfo.clientId;
         lsUpCmd.Execute ();
         while(lsUpCmd.FetchNext());
      }
      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      lsUpCmdSet = false;
      return ErrorHandler (e, "ObdCheckAccntCreation ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdCheckAccntRenewal ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdCheckAccntRenewal (ObdClientInfo & rAlrtInfo)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
               " SET RENEWAL_FLAG = 0"
               " WHERE CLIENT_ID = :cid");

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cid").setAsLong () = rAlrtInfo.clientId;
      lsCmd.Execute ();
      while(lsCmd.FetchNext());
      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdCheckAccntRenewal ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdCheckAccntDeletion ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdCheckAccntDeletion (ObdClientInfo & rAlrtInfo, INT32 & lFlg)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet   = false;
   lFlg = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CLIENT_MAST"
               " SET ALERT_EVENTS = SUBSTRING(:alrtevt, 1, 100), ALERT_FLAG = :alrtflg"
               " WHERE CLIENT_ID = :cid AND CLIENT_STATUS = %d", OBD_CLIENT_DELETED);

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cid").setAsLong () = rAlrtInfo.clientId;
      lsCmd.Param ("alrtevt").setAsString () = rAlrtInfo.alertEvt;
      lsCmd.Param ("alrtflg").setAsString () = rAlrtInfo.alertFlg;
      lsCmd.Execute ();
      if(lsCmd.RowsAffected() > 0)
         lFlg = 1; 

      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdCheckAccntDeletion ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdQuotaResetInterval()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdQuotaResetInterval (ObdClientInfo & rAlrtInfo, INT16 & lFlg)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         lsCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
            lsCmd.setCommandText("CALL obd_client_quota_reset(:i_client_id, :i_reset_interval, :i_alert_flg, :o_quota)");
         }else{
            lsCmd.setCommandText ("OBD_CLIENT_QUOTA_RESET");
         }
         lsCmdSet = true;
      }
      if (mDbClient == SA_PostgreSQL_Client) {
         lsCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsCmd.Param("i_client_id").setAsShort() = (short)rAlrtInfo.clientId;

         lsCmd.Param("i_reset_interval").setParamType(SA_dtShort);
         lsCmd.Param("i_reset_interval").setAsShort() = (short)rAlrtInfo.quotaResetIntr;

         lsCmd.Param("i_alert_flg").setParamType(SA_dtString);
         lsCmd.Param("i_alert_flg").setAsString() = rAlrtInfo.alertFlg;

         lsCmd.Param("o_quota").setParamType(SA_dtShort);
      }else{
         //--------------i Set Input Parameters -------------------------
         lsCmd.Param ("i_client_id").setParamType (SA_dtNumeric);
         lsCmd.Param ("i_reset_interval").setParamType (SA_dtNumeric);
         lsCmd.Param ("i_alert_flg").setParamType (SA_dtString);
         lsCmd.Param ("o_quota").setParamType (SA_dtNumeric);

         lsCmd.Param ("i_client_id").setAsLong () = rAlrtInfo.clientId;
         lsCmd.Param ("i_reset_interval").setAsLong () = rAlrtInfo.quotaResetIntr;
         lsCmd.Param ("i_alert_flg").setAsString () = rAlrtInfo.alertFlg;
      }
      lsCmd.Execute ();
      if (mDbClient == SA_PostgreSQL_Client) {
         lFlg = lsCmd["o_quota"].asShort();
      } else{
         lFlg = lsCmd.Param ("o_quota").asLong ();
      }
      T(gTrace, printf("%s: ResetFlg-----------------:%d\n", gProcessName, lFlg););

      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdQuotaResetInterval ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdFetchCampInfo ()
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdFetchCampInfo (ObdCampInfo & rCampInfo, UINT32 & lRecCount)
{
   static SACommand lsCmd;
   static SACommand lsUpCmd;
   static SACommand lsCntCmd;
   static SACommand lsFlgUpCmd;
   static BOOLEAN lsCmdSet = false;
   static BOOLEAN lsUpCmdSet = false;
   static BOOLEAN lsCntCmdSet = false;
   static BOOLEAN lsFlgUpCmdSet = false;
   lRecCount = 0;
   TEXT   lAlertEvt[OBD_MAX_ALERT_EVTS + 1] = "";

   memset(&rCampInfo, 0, sizeof(rCampInfo));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      lsUpCmdSet = false;
      lsCntCmdSet = false;
      lsFlgUpCmdSet = false;
      return lDbErr;
   }

   try
   {
      TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

      if (lsCmdSet == false)
      {
         lsCmd.setConnection (&mConnection);

         memset(&lSqlStr, 0, sizeof(lSqlStr));

         //   snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //       "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN,"
         //     " b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME,"
         //   " b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME,"
         /// " b.LIST_REC_COUNT AS LCNT, b.DIALLED_COUNT AS DCNT, b.SUCCESS_COUNT AS SCNT,"
         //         " b.FAILURE_COUNT AS FCNT, b.CAMP_QUOTA AS CQUOTA, b.USED_QUOTA AS UQUOTA,"
         //       " b.START_TIME AS STIME, b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME,"
         //     " b.ALERT_FLAG AS AFLAG"
         //    //   " FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b"
         //     " WHERE a.CLIENT_ID = b.CLIENT_ID AND (INSTR(b.ALERT_EVENTS,1)>0)"
         //   " AND (INSTR(b.ALERT_FLAG, 0) = 1) AND a.CLIENT_STATUS = %d LIMIT 1", 
         //     OBD_CLIENT_ACTIVE);
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN,"
                  " b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME,"
                  " b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME,"
                  " b.LIST_REC_COUNT AS LCNT, b.DIALLED_COUNT AS DCNT, b.SUCCESS_COUNT AS SCNT,"
                  " b.FAILURE_COUNT AS FCNT, b.CAMP_QUOTA AS CQUOTA, b.USED_QUOTA AS UQUOTA,"
                  " b.START_TIME AS STIME, b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME,"
                  " b.ALERT_FLAG AS AFLAG"
                  " FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b"
                  " WHERE a.CLIENT_ID = b.CLIENT_ID AND (POSITION('1' IN b.ALERT_EVENTS) > 0)"
                  " AND (POSITION('0' IN b.ALERT_FLAG) = 1) AND a.CLIENT_STATUS = %d LIMIT 1",
                  OBD_CLIENT_ACTIVE);
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN,"
                  " b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME,"
                  " b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME,"
                  " b.LIST_REC_COUNT AS LCNT, b.DIALLED_COUNT AS DCNT, b.SUCCESS_COUNT AS SCNT,"
                  " b.FAILURE_COUNT AS FCNT, b.CAMP_QUOTA AS CQUOTA, b.USED_QUOTA AS UQUOTA,"
                  " b.START_TIME AS STIME, b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME,"
                  " b.ALERT_FLAG AS AFLAG"
                  " FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b"
                  " WHERE a.CLIENT_ID = b.CLIENT_ID AND (INSTR(b.ALERT_EVENTS,1)>0)"
                  " AND (INSTR(b.ALERT_FLAG, 0) = 1) AND a.CLIENT_STATUS = %d LIMIT 1",
                  OBD_CLIENT_ACTIVE);
         }
         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Execute ();
      //-------------- Get Output Parameters ------------------------
      if(true == lsCmd.FetchNext ())
      {
         rCampInfo.clientId = lsCmd.Field ("CID").asLong ();
         strcpy(rCampInfo.email, lsCmd.Field ("EMAIL").asString ());
         strcpy(rCampInfo.msisdn, lsCmd.Field ("MSISDN").asString ());
         //strcpy(rCampInfo.alertEvt, lsCmd.Field ("AEVENT").asString ());
         strcpy(lAlertEvt, lsCmd.Field ("AEVENT").asString ());
         rCampInfo.alertMode =  (EnumObdAlertMode) lsCmd.Field ("AMODE").asLong ();
         strcpy(rCampInfo.clientName, lsCmd.Field ("CNAME").asString ());
         rCampInfo.campId = lsCmd.Field ("CAMPID").asLong ();
         rCampInfo.campStatus = (EnumObdCampStatus) lsCmd.Field ("CSTATUS").asLong ();
         strcpy(rCampInfo.campName, lsCmd.Field ("CAMPNAME").asString ());
         rCampInfo.listRecCnt = lsCmd.Field ("LCNT").asLong ();
         rCampInfo.dialCnt = lsCmd.Field ("DCNT").asLong ();
         rCampInfo.successCnt = lsCmd.Field ("SCNT").asLong ();
         rCampInfo.failureCnt = lsCmd.Field ("FCNT").asLong ();
         rCampInfo.campQuota = lsCmd.Field ("CQUOTA").asLong ();
         rCampInfo.usedQuota = lsCmd.Field ("UQUOTA").asLong ();
         rCampInfo.startTime = lsCmd.Field ("STIME").asDateTime ();
         rCampInfo.endTime = lsCmd.Field ("ETIME").asDateTime ();
         rCampInfo.launchTime = lsCmd.Field ("LTIME").asDateTime ();
         strcpy(rCampInfo.alertFlg, lsCmd.Field ("AFLAG").asString ());

         rCampInfo.alertEvt[0] = '0';
         strcpy(&rCampInfo.alertEvt[1],lAlertEvt);
         //strcpy(rCampInfo.alertEvt,lAlertEvt);
         //printf("TBRRR===> lAlertEvt = %s\n rCampInfo.alertEvt[1] = %s\n", lAlertEvt, rCampInfo.alertEvt);

         //------------------------------------------------------------
         T (gTrace, printf ("%s: \33[33m==== ObdFetchCampInfo ===\33[0m\n", gProcessName);
               OBD_PRINT_SPACE;
               printf ("%s: ClientId-----------:%d\n", gProcessName, rCampInfo.clientId);
               OBD_PRINT_SPACE;
               printf ("%s: ClientName---------:%s\n", gProcessName, rCampInfo.clientName);
               OBD_PRINT_SPACE;
               printf ("%s: Email--------------:%s\n", gProcessName, rCampInfo.email);
               OBD_PRINT_SPACE;
               printf ("%s: Msisdn-------------:%s\n", gProcessName, rCampInfo.msisdn);
               OBD_PRINT_SPACE;
               printf ("%s: AlertEvent---------:%s\n", gProcessName, rCampInfo.alertEvt);
               OBD_PRINT_SPACE;
               printf ("%s: AlertMode----------:%d[%s]\n", gProcessName, rCampInfo.alertMode,
                  ObdUtil::ConvertAlertModeToStr(rCampInfo.alertMode));
               OBD_PRINT_SPACE;
               printf ("%s: CampId-------------:%d\n", gProcessName, rCampInfo.campId);
               OBD_PRINT_SPACE;
               printf ("%s: CampName-----------:%s\n", gProcessName, rCampInfo.campName);
               OBD_PRINT_SPACE;
               printf ("%s: CampStatus---------:%d\n", gProcessName, rCampInfo.campStatus);
               OBD_PRINT_SPACE;
               printf ("%s: ListCnt------------:%d\n", gProcessName, rCampInfo.listRecCnt);
               OBD_PRINT_SPACE;
               printf ("%s: DialledCnt---------:%d\n", gProcessName, rCampInfo.dialCnt);
               OBD_PRINT_SPACE;
               printf ("%s: SuccessCnt---------:%d\n", gProcessName, rCampInfo.successCnt);
               OBD_PRINT_SPACE;
               printf ("%s: FailureCnt---------:%d\n", gProcessName, rCampInfo.failureCnt);
               OBD_PRINT_SPACE;
               printf ("%s: CampQuota----------:%d\n", gProcessName, rCampInfo.campQuota);
               OBD_PRINT_SPACE;
               printf ("%s: UsedQuota----------:%d\n", gProcessName, rCampInfo.usedQuota);
               OBD_PRINT_SPACE;
               printf ("%s: AlrtFlag-----------:%s\n", gProcessName, rCampInfo.alertFlg);
               OBD_PRINT_SPACE;
               printf("%s: =====================================\n", gProcessName););

               while(lsCmd.FetchNext());

         if(!lsUpCmdSet)
         {
            TEXT  lSqlStr1[MAX_SQL_STR_LEN + 1] = "";
            lsUpCmd.setConnection (&mConnection);
            snprintf (lSqlStr1, MAX_SQL_STR_LEN, "UPDATE OBD_CAMPAIGN_MAST"
                  " SET ALERT_FLAG = CONCAT(1, (SELECT SUBSTRING(ALERT_FLAG, 2, 19)))"
                  " WHERE CLIENT_ID = :cid AND CAMP_ID = :campid");

            lsUpCmd.setCommandText (lSqlStr1);

            lsUpCmdSet = true;
         }

         lsUpCmd.Param ("cid").setAsLong () = rCampInfo.clientId;
         lsUpCmd.Param ("campid").setAsLong () = rCampInfo.campId;
         lsUpCmd.Execute ();
         while(lsUpCmd.FetchNext());

         if(!lsCntCmdSet)
         {

            TEXT  lSqlStr2[MAX_SQL_STR_LEN + 1] = "";

            lsCntCmd.setConnection (&mConnection);
            /*     snprintf (lSqlStr2, MAX_SQL_STR_LEN, "SELECT COUNT(*) AS REC_COUNT"
                   " FROM OBD_CAMPAIGN_MAST"
                   " WHERE (INSTR(ALERT_EVENTS,1)>0) AND (INSTR(ALERT_FLAG, 0) = 1)");
                   */
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr2, MAX_SQL_STR_LEN,
                  "SELECT COUNT(*) AS REC_COUNT "
                  "FROM OBD_CAMPAIGN_MAST "
                  "WHERE ALERT_EVENTS LIKE '%%1%%' "
                  "AND ALERT_FLAG LIKE '0%%'");
         }else{
            snprintf (lSqlStr2, MAX_SQL_STR_LEN, "SELECT COUNT(*) AS REC_COUNT"
                  " FROM OBD_CAMPAIGN_MAST"
                  " WHERE (INSTR(ALERT_EVENTS,1)>0) AND (INSTR(ALERT_FLAG, 0) = 1)");
         }
         lsCntCmd.setCommandText (lSqlStr2);
         lsCntCmdSet = true;
         // }

         lsCntCmd.Execute ();
      }
      lRecCount = lsCntCmd.Field ("REC_COUNT").asLong ();

      if(true == lsCntCmd.FetchNext ())
      {
         lRecCount = lsCntCmd.Field ("REC_COUNT").asLong ();

         T (gTrace, printf ("%s: RecCount---------------:%d\n",
                  gProcessName, lRecCount););

         while(lsCntCmd.FetchNext());

         if (!lRecCount)
         {
            if(!lsFlgUpCmdSet)
            {
               TEXT  lSqlStr3[MAX_SQL_STR_LEN + 1] = "";

               lsFlgUpCmd.setConnection (&mConnection);
               if (mDbClient == SA_PostgreSQL_Client) {
                  snprintf(lSqlStr3, MAX_SQL_STR_LEN,
                        "UPDATE OBD_CAMPAIGN_MAST "
                        "SET ALERT_FLAG = '0' || SUBSTRING(ALERT_FLAG FROM 2 FOR 19)");

               } else{
                  snprintf (lSqlStr3, MAX_SQL_STR_LEN, "UPDATE OBD_CAMPAIGN_MAST"
                        " SET ALERT_FLAG = CONCAT(0, (SELECT SUBSTRING(ALERT_FLAG, 2, 19)))");
               }
               lsFlgUpCmd.setCommandText (lSqlStr3);

               lsFlgUpCmdSet = true;
            }

            lsFlgUpCmd.Execute ();
            INT32 lrows = lsFlgUpCmd.RowsAffected ();

            T (gTrace, printf ("%s: RowsAffected----------:%d\n",
                     gProcessName, lrows););

            while(lsFlgUpCmd.FetchNext());

            return DB_NO_ERR;
         }
         else
            rCampInfo.alertFlg[OBD_CAMP_FLG_PROCESS]='1';


      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }

      return DB_NO_ERR;
   }
   else
   {
      return DB_NO_RECORD_FOUND_ERR;
   }
}

catch (SAException & e)
{
   lsCmdSet = false;
   lsUpCmdSet = false;
   lsCntCmdSet = false;
   lsFlgUpCmdSet = false;
   return ErrorHandler (e, "ObdFetchCampInfo()");
}
}

//----------------------------------------------------------------------
// METHOD      : ObdFetchCampInfo
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdFetchCampInfo (UINT32 campId, UINT32 cid, 
      ObdCampInfo & rCampInfo)
{
   static SACommand lsCmd;
   static BOOLEAN lsCmdSet = false;
   memset(&rCampInfo, 0, sizeof(rCampInfo));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

      if (lsCmdSet == false)
      {
         lsCmd.setConnection (&mConnection);

         memset(&lSqlStr, 0, sizeof(lSqlStr));

         /*     snprintf (lSqlStr, MAX_SQL_STR_LEN,
                "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN,"
                " b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME,"
                " b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME,"
                " b.LIST_REC_COUNT AS LCNT, b.SUCCESS_COUNT AS SCNT, b.FAILURE_COUNT AS FCNT,"
                " b.CAMP_QUOTA AS CQUOTA,b.USED_QUOTA AS UQUOTA, b.START_TIME AS STIME,"
                " b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME, b.ALERT_FLAG AS AFLAG"
                " FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b"
                " WHERE a.CLIENT_ID = b.CLIENT_ID AND a.CLIENT_ID = :cid AND b.CAMP_ID = :campid"
                " AND (INSTR(b.ALERT_EVENTS,1)>=0) AND a.CLIENT_STATUS = %d", OBD_CLIENT_ACTIVE);
                */
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN, "
                  "b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME, "
                  "b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME, "
                  "b.LIST_REC_COUNT AS LCNT, b.SUCCESS_COUNT AS SCNT, b.FAILURE_COUNT AS FCNT, "
                  "b.CAMP_QUOTA AS CQUOTA, b.USED_QUOTA AS UQUOTA, b.START_TIME AS STIME, "
                  "b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME, b.ALERT_FLAG AS AFLAG "
                  "FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b "
                  "WHERE a.CLIENT_ID = b.CLIENT_ID AND a.CLIENT_ID = %d AND b.CAMP_ID = %d "
                  "AND POSITION('1' IN b.ALERT_EVENTS) >= 1 AND a.CLIENT_STATUS = %d",
                  OBD_CLIENT_ACTIVE);
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT a.CLIENT_ID AS CID, a.EMAIL_ID AS EMAIL, a.PHONE_NUM AS MSISDN,"
                  " b.ALERT_EVENTS AS AEVENT, a.ALERT_MODE AS AMODE, a.CLIENT_NAME AS CNAME,"
                  " b.CAMP_ID AS CAMPID, b.CAMP_STATUS AS CSTATUS, b.CAMP_NAME AS CAMPNAME,"
                  " b.LIST_REC_COUNT AS LCNT, b.SUCCESS_COUNT AS SCNT, b.FAILURE_COUNT AS FCNT,"
                  " b.CAMP_QUOTA AS CQUOTA,b.USED_QUOTA AS UQUOTA, b.START_TIME AS STIME,"
                  " b.END_TIME AS ETIME, b.LAUNCH_TIME AS LTIME, b.ALERT_FLAG AS AFLAG"
                  " FROM OBD_CLIENT_MAST a, OBD_CAMPAIGN_MAST b"
                  " WHERE a.CLIENT_ID = b.CLIENT_ID AND a.CLIENT_ID = :cid AND b.CAMP_ID = :campid"
                  " AND (INSTR(b.ALERT_EVENTS,1)>=0) AND a.CLIENT_STATUS = %d", OBD_CLIENT_ACTIVE);
         }
         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cid").setAsLong () = cid;
      lsCmd.Param ("campid").setAsLong () = campId;

      T(gTrace, printf("%s: %d %d\n", gProcessName, cid, campId););

      lsCmd.Execute ();

      //-------------- Get Output Parameters ------------------------
      if(true == lsCmd.FetchNext ())
      {
         rCampInfo.clientId = lsCmd.Field ("CID").asLong ();
         strcpy(rCampInfo.email, lsCmd.Field ("EMAIL").asString ());
         strcpy(rCampInfo.msisdn, lsCmd.Field ("MSISDN").asString ());
         strcpy(rCampInfo.alertEvt, lsCmd.Field ("AEVENT").asString ());
         rCampInfo.alertMode =  (EnumObdAlertMode) lsCmd.Field ("AMODE").asLong ();
         strcpy(rCampInfo.clientName, lsCmd.Field ("CNAME").asString ());
         rCampInfo.campId = lsCmd.Field ("CAMPID").asLong ();
         rCampInfo.campStatus = (EnumObdCampStatus) lsCmd.Field ("CSTATUS").asLong ();
         strcpy(rCampInfo.campName, lsCmd.Field ("CAMPNAME").asString ());
         rCampInfo.listRecCnt = lsCmd.Field ("LCNT").asLong ();
         rCampInfo.successCnt = lsCmd.Field ("SCNT").asLong ();
         rCampInfo.failureCnt = lsCmd.Field ("FCNT").asLong ();
         rCampInfo.campQuota = lsCmd.Field ("CQUOTA").asLong ();
         rCampInfo.usedQuota = lsCmd.Field ("UQUOTA").asLong ();
         rCampInfo.startTime = lsCmd.Field ("STIME").asDateTime ();
         rCampInfo.endTime = lsCmd.Field ("ETIME").asDateTime ();
         rCampInfo.launchTime = lsCmd.Field ("LTIME").asDateTime ();
         strcpy(rCampInfo.alertFlg, lsCmd.Field ("AFLAG").asString ());

         //------------------------------------------------------------
         T (gTrace, printf ("%s: \33[33m===== ObdFetchCampInfo - SCH ======\33[0m\n", gProcessName);
               OBD_PRINT_SPACE;
               printf ("%s: ClientId-----------:%d\n", gProcessName, rCampInfo.clientId);
               OBD_PRINT_SPACE;
               printf ("%s: ClientName---------:%s\n", gProcessName, rCampInfo.clientName);
               OBD_PRINT_SPACE;
               printf ("%s: Email--------------:%s\n", gProcessName, rCampInfo.email);
               OBD_PRINT_SPACE;
               printf ("%s: Msisdn-------------:%s\n", gProcessName, rCampInfo.msisdn);
               OBD_PRINT_SPACE;
               printf ("%s: AlertEvent---------:%s\n", gProcessName, rCampInfo.alertEvt);
               OBD_PRINT_SPACE;
               printf ("%s: AlertMode----------:%d[%s]\n", gProcessName, rCampInfo.alertMode,
                  ObdUtil::ConvertAlertModeToStr(rCampInfo.alertMode));
               OBD_PRINT_SPACE;
               printf ("%s: CampId-------------:%d\n", gProcessName, rCampInfo.campId);
               OBD_PRINT_SPACE;
               printf ("%s: CampName-----------:%s\n", gProcessName, rCampInfo.campName);
               OBD_PRINT_SPACE;
               printf ("%s: CampStatus---------:%d\n", gProcessName, rCampInfo.campStatus);
               OBD_PRINT_SPACE;
               printf ("%s: LIstCnt------------:%d\n", gProcessName, rCampInfo.listRecCnt);
               OBD_PRINT_SPACE;
               printf ("%s: SuccessCnt---------:%d\n", gProcessName, rCampInfo.successCnt);
               OBD_PRINT_SPACE;
               printf ("%s: FailureCnt---------:%d\n", gProcessName, rCampInfo.failureCnt);
               OBD_PRINT_SPACE;
               printf ("%s: CampQuota----------:%d\n", gProcessName, rCampInfo.campQuota);
               OBD_PRINT_SPACE;
               printf ("%s: UsedQuota----------:%d\n", gProcessName, rCampInfo.usedQuota);
               OBD_PRINT_SPACE;
               printf ("%s: AlrtFlag-----------:%s\n", gProcessName, rCampInfo.alertFlg);
               OBD_PRINT_SPACE;
               printf("%s: =====================================\n", gProcessName););

               while(lsCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdFetchCampInfo()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdUpdateCampAlrtFlg
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
//DbErrorCodes ObdDbManager::ObdUpdateCampAlrtFlg (ObdCampInfo & rCampInfo)
DbErrorCodes ObdDbManager::ObdUpdateCampAlrtFlg (UINT32& ClientId, UINT32& CampId, TEXT* AlertFlg)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         printf("ALERT_FLAG: %s\n", AlertFlg);
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CAMPAIGN_MAST"
               " SET ALERT_FLAG = :flg"
               " WHERE CLIENT_ID = :cid AND CAMP_ID = :campid");

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cid").setAsLong ()    = ClientId;
      lsCmd.Param ("campid").setAsLong () = CampId;
      lsCmd.Param ("flg").setAsString ()  = AlertFlg;

      lsCmd.Execute ();
      while(lsCmd.FetchNext());
      printf("ALERT_FLAG: %s, ClientId = %d, CampId = %d\n", AlertFlg, ClientId, CampId);
      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdUpdateCampAlrtFlg ()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdUpdateCamp
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdUpdateCamp (ObdCampInfo & rCampInfo)
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "UPDATE OBD_CAMPAIGN_MAST"
               " SET ALERT_EVENTS = :alrtevt, ALERT_FLAG = :flg, CAMP_STATUS = :status"
               " WHERE CLIENT_ID = :cid AND CAMP_ID = :campid");

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      TEXT   lAlertEvt[OBD_MAX_ALERT_EVTS + 1] = "";
      strcpy(lAlertEvt,&rCampInfo.alertEvt[1]);
      lsCmd.Param ("cid").setAsLong () = rCampInfo.clientId;
      lsCmd.Param ("campid").setAsLong () = rCampInfo.campId;
      //lsCmd.Param ("alrtevt").setAsString () = rCampInfo.alertEvt;
      lsCmd.Param ("alrtevt").setAsString () = lAlertEvt;
      lsCmd.Param ("flg").setAsString () = rCampInfo.alertFlg;
      lsCmd.Param ("status").setAsLong () = rCampInfo.campStatus;

      lsCmd.Execute ();
      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch (SAException & e)
   {
      lsCmdSet = false;
      return ErrorHandler (e, "ObdUpdateCamp ()");
   }
}

//-------------------------------------------------------------
//-------------------------------------------------------------
//-------------------------------------------------------------
// METHOD      : FetchSchedDet()
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchSchedDet(ObdSchedule & lObdSchedule, INT32 & lClntId, 
      TEXT* lUserName, TEXT* lPasswd)
{
   static BOOLEAN lsCmdSet = false;
   static SACommand   lsSelCmd;

   time_t t;
   struct tm resultstart;
   struct tm resultend;
   TEXT lSqlStr1[MAX_SQL_STR_LEN + 1] = "";

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID, START_TIME, END_TIME, CALLER_ID"
               " FROM OBD_CAMPAIGN_MAST "
               " WHERE CAMP_ID=:cpid");

         snprintf (lSqlStr1, MAX_SQL_STR_LEN,
               "SELECT CLIENT_NAME, PASSWORD"
               " FROM  OBD_CLIENT_MAST"
               " WHERE CLIENT_ID=:clid");

         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Param("cpid").setAsLong() = lObdSchedule.obdCampaign.campId;
      lsSelCmd.Execute();
      if (true == lsSelCmd.FetchNext())
      {

         lClntId = lsSelCmd.Field ("CLIENT_ID").asLong ();

         resultstart                = lsSelCmd.Field("START_TIME").asDateTime();
         t = mktime(&resultstart);
         lObdSchedule.StartTime = (UINT32)t;

         resultend                  = lsSelCmd.Field("END_TIME").asDateTime();
         t = mktime(&resultend);
         lObdSchedule.EndTime = (UINT32)t;

         strcpy( lObdSchedule.callerId     , lsSelCmd.Field("CALLER_ID").asString());

         while(lsSelCmd.FetchNext());
         lsSelCmd.setCommandText (lSqlStr1);
         lsSelCmd.Param("clid").setAsLong() = lClntId;
         lsSelCmd.Execute();

         if (true == lsSelCmd.FetchNext())
         {
            strcpy(lUserName, lsSelCmd.Field("CLIENT_NAME").asString());
            strcpy(lPasswd, lsSelCmd.Field("PASSWORD").asString());
            while(lsSelCmd.FetchNext());
         }

      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return this->ErrorHandler(e,"FetchSchedDet()");
   }
}

//-------------------------------------------------------------
// METHOD      : InsertHttpSched
// DESCRIPTION :
// PARAMETER   : EvrGen
// RETURN      : BOOLEAN
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::InsertHttpSched(ObdSchedule lObdSchedule)
{
   //TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
   static SACommand lsCmd;
   static BOOLEAN lsCmdSet = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf(lSqlStr, MAX_SQL_STR_LEN, "INSERT INTO OBD_SCHEDULE (CAMP_ID,  SCHEDULE_MODE, START_TIME, END_TIME,"
               " CALL_ATTEMPTS, CALLER_ID, DIAL_NUMBER, PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5,"
               " SCHEDULE_STATUS, ERROR_ID ) VALUES (:campId, :schmode, :startTime, :endTime, :callattempt," 
               " :callerid, :msisdn, :param1, :param2, :param3, :param4, :param5, :schedstatus, :errorId)");
         //snprintf(lSqlStr, MAX_SQL_STR_LEN, "INSERT INTO OBD_SCHEDULE (CAMP_ID,  SCHEDULE_MODE)"
         //                  " VALUES (:campId, :schmode)");
         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param("campId").setAsLong()   = lObdSchedule.obdCampaign.campId;

      lsCmd.Param("schmode").setAsShort() = lObdSchedule.scheduleMode;

      struct tm *lCurrentTime;
      time_t  lSeconds;

      lSeconds = lObdSchedule.StartTime;
      lCurrentTime = localtime( &lSeconds );

      lsCmd.Param("startTime").setAsDateTime() = SADateTime(*lCurrentTime);

      lSeconds = lObdSchedule.EndTime;
      lCurrentTime = localtime( &lSeconds );

      lsCmd.Param("endTime").setAsDateTime() = SADateTime(*lCurrentTime);

      lsCmd.Param("callattempt").setAsLong() = lObdSchedule.callAttemp;

      lsCmd.Param("callerid").setAsString() =  lObdSchedule.callerId;

      lsCmd.Param("msisdn").setAsString() =  lObdSchedule.dialNumber;

      lsCmd.Param("param1").setAsString() =  lObdSchedule.param1;

      lsCmd.Param("param2").setAsString() =  lObdSchedule.param2;

      lsCmd.Param("param3").setAsString() =  lObdSchedule.param3;

      lsCmd.Param("param4").setAsString() =  lObdSchedule.param4;

      //lsCmd.Param("param5").setParamType(SA_dtString) ;
      lsCmd.Param("param5").setAsString() =  lObdSchedule.param5;

      //lsCmd.Param("schedstatus").setParamType(SA_dtLong) ;
      lsCmd.Param("schedstatus").setAsLong() = lObdSchedule.scheduleStatus;

      //lsCmd.Param("errorId").setParamType(SA_dtLong) ;
      lsCmd.Param("errorId").setAsLong() = lObdSchedule.errId;

      lsCmd.Execute();
      //mConnection.Commit();

      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }

   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e, "InsertHttpSched()");
   }
}

//-------------------------------------------------------------
// METHOD      : GetClientTptDetails 
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::GetClientTptDetails(ObdClientTptInfo& rObdClientTptInfo)
{
   static BOOLEAN     lsCmdSet         = false;
   static BOOLEAN     lsExeQueryCmdSet = true;
   static SACommand   lsSelCmd;
   TEXT               lQuotaType[2] = "";

   memset(&rObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      lsExeQueryCmdSet = true;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID,CALL_LIMIT,PRIORITY,QUOTA_TYPE,AVAILABLE_QUOTA "
               " FROM OBD_CLIENT_MAST WHERE CLIENT_STATUS IN (:cst,  :cst2) ");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      if(lsExeQueryCmdSet)
      {
         lsSelCmd.Param("cst").setAsShort() = OBD_CLIENT_ACTIVE;
         lsSelCmd.Param("cst2").setAsShort() = OBD_CLIENT_CREATED;
         lsSelCmd.Execute();
         lsExeQueryCmdSet = false;
      }

      if (true == lsSelCmd.FetchNext())
      {
         rObdClientTptInfo.clientId       = lsSelCmd.Field("CLIENT_ID").asLong();
         rObdClientTptInfo.totalChannels  = lsSelCmd.Field("CALL_LIMIT").asLong();
         rObdClientTptInfo.priority       = (EnumClientPriority)lsSelCmd.Field("PRIORITY").asShort();
         rObdClientTptInfo.availableQuota = lsSelCmd.Field("AVAILABLE_QUOTA").asLong();
         strcpy(lQuotaType, lsSelCmd.Field("QUOTA_TYPE").asString());
         rObdClientTptInfo.totalchannelsAllocated = 0;

         if(strcmp(lQuotaType,"R") == 0)
         {
            rObdClientTptInfo.poolCategory = OBD_QUOTA_RESERVED;
         }
         else if(strcmp(lQuotaType,"P") == 0)
         {
            rObdClientTptInfo.poolCategory = OBD_QUOTA_SHARED;
         }

         return DB_NO_ERR;
      }
      else
      {
         lsExeQueryCmdSet = true;
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"GetClientTptDetails()");
   }
}

//-------------------------------------------------------------
// METHOD      : GetClientTptDetails 
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::GetClientTptDetails(UINT32& ClientId, ObdClientTptInfo& rObdClientTptInfo)
{
   static BOOLEAN     lsCmdSet         = false;
   static SACommand   lsSelCmd;
   TEXT               lQuotaType[2] = "";

   memset(&rObdClientTptInfo, '\0', sizeof(ObdClientTptInfo));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID,CALL_LIMIT,PRIORITY,QUOTA_TYPE,AVAILABLE_QUOTA "
               " FROM OBD_CLIENT_MAST WHERE CLIENT_STATUS IN (:cst, :cst2) AND CLIENT_ID = :cid");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Param("cst").setAsShort() = OBD_CLIENT_ACTIVE;
      lsSelCmd.Param("cst2").setAsShort() = OBD_CLIENT_CREATED;
      lsSelCmd.Param("cid").setAsLong()  = ClientId;
      lsSelCmd.Execute();
      if (true == lsSelCmd.FetchNext())
      {
         rObdClientTptInfo.clientId       = lsSelCmd.Field("CLIENT_ID").asLong();
         rObdClientTptInfo.totalChannels  = lsSelCmd.Field("CALL_LIMIT").asLong();
         rObdClientTptInfo.priority       = (EnumClientPriority)lsSelCmd.Field("PRIORITY").asShort();
         rObdClientTptInfo.availableQuota = lsSelCmd.Field("AVAILABLE_QUOTA").asLong();
         strcpy(lQuotaType, lsSelCmd.Field("QUOTA_TYPE").asString());

         if(strcmp(lQuotaType,"R") == 0)
         {
            rObdClientTptInfo.poolCategory = OBD_QUOTA_RESERVED;
         }
         else if(strcmp(lQuotaType,"P") == 0)
         {
            rObdClientTptInfo.poolCategory = OBD_QUOTA_SHARED;
         }

         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"GetClientTptDetails()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchSchdReq
// DESCRIPTION : Fetches the scheduled request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
//DbErrorCodes ObdDbManager::FetchSchdReq(ObdScheduleReq& ObdSchdReq, UINT32& CampId, CampDet& rCampDet) 
DbErrorCodes ObdDbManager::FetchSchdReq(ObdScheduleReq& ObdSchdReq, UINT32& CampId) 
{
   static SACommand   lsCmd;
   static SACommand   lsSelCmd;
   static SACommand   lsSelInPrgCmd;
   static SACommand   lsUpCmd;
   static BOOLEAN     lsCmdSet           = false;
   static BOOLEAN     lsSelCmdSet        = false;
   static BOOLEAN     lsSelInPrgCmdSet   = false;
   TEXT               lAlrtEvt[100]      = "";
   //TEXT               lAlrtFlg[20] = "";

   //memset(&rCampDet, 0, sizeof(CampDet));
   memset(lAlrtEvt, '\0', sizeof(lAlrtEvt));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {
      /*if (lsSelInPrgCmdSet == false)
        {
        TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

        lsSelInPrgCmd.setConnection (&mConnection);
        snprintf (lSqlStr, MAX_SQL_STR_LEN, 
        " SELECT COUNT(*) AS CNT FROM OBD_SCHEDULE A, "
        " OBD_CAMPAIGN_MAST B, OBD_CLIENT_MAST C"
        " WHERE A.CAMP_ID = B.CAMP_ID AND C.CLIENT_ID = B.CLIENT_ID AND B.CAMP_ID = :cmId "
        " AND A.SCHEDULE_STATUS = :InPrgSt");

        lsSelInPrgCmd.setCommandText (lSqlStr);
        lsSelInPrgCmdSet = true;
        }

        lsSelInPrgCmd.Param ("cmId").setAsLong ()     = CampId;
        lsSelInPrgCmd.Param ("InPrgSt").setAsShort () = IVR_IN_PROCESS;
        lsSelInPrgCmd.Execute ();

        if(lsSelInPrgCmd.FetchNext())
        rCampDet.inPrgCount = lsSelInPrgCmd.Field ("CNT").asLong ();
        else
        rCampDet.inPrgCount = 0;

        while(lsSelInPrgCmd.FetchNext())

        printf(" \n");
        if (lsSelCmdSet == false)
        {
        TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

        lsSelCmd.setConnection (&mConnection);
        snprintf (lSqlStr, MAX_SQL_STR_LEN, 
        " SELECT B.CALL_LIMIT AS CAMP_CALL_LIMIT,"
        " C.CALL_LIMIT AS CLI_CALL_LIMIT, B.CAMP_ID, C.CLIENT_ID, "
        " B.LIST_REC_COUNT, B.DIALLED_COUNT, B.SUCCESS_COUNT, B.FAILURE_COUNT, "
        " C.ALERT_MODE,C.ALLOCATED_QUOTA, C.EXPIRY_DATE, C.AVAILABLE_QUOTA, "
        " B.CAMP_QUOTA, B.END_TIME, B.CAMP_NAME, C.CLIENT_NAME, B.CAMP_STATUS, "
        " B.ALERT_EVENTS AS CAMP_AEVENT, C.ALERT_EVENTS AS CLIENT_AEVENT, C.ALERT_FLAG "
        " FROM OBD_CAMPAIGN_MAST B, OBD_CLIENT_MAST C"
        " WHERE C.CLIENT_ID = B.CLIENT_ID AND B.CAMP_ID = :cmpId ");

        lsSelCmd.setCommandText (lSqlStr);
        lsSelCmdSet = true;
        }
        printf(" \n");

        lsSelCmd.Param ("cmpId").setAsLong ()    = CampId;
        lsSelCmd.Execute ();

        if(lsSelCmd.FetchNext())
        {
        rCampDet.campCallLimit     = lsSelCmd.Field ("CAMP_CALL_LIMIT").asLong ();
        rCampDet.clientCallLimit   = lsSelCmd.Field ("CLI_CALL_LIMIT").asLong ();
        rCampDet.clientId          = lsSelCmd.Field ("CLIENT_ID").asLong ();
        rCampDet.campStatus        = (EnumObdCampStatus)lsSelCmd.Field ("CAMP_STATUS").asLong ();
        rCampDet.ListRecCount      = lsSelCmd.Field ("LIST_REC_COUNT").asLong ();
        rCampDet.dialledCount      = lsSelCmd.Field ("DIALLED_COUNT").asLong ();
        rCampDet.successCount      = lsSelCmd.Field ("SUCCESS_COUNT").asLong ();
        rCampDet.cliAllocQuota     = lsSelCmd.Field ("ALLOCATED_QUOTA").asLong ();
        rCampDet.cliAvQuota        = lsSelCmd.Field ("AVAILABLE_QUOTA").asLong ();
        rCampDet.campQuota         = lsSelCmd.Field ("CAMP_QUOTA").asLong ();
        rCampDet.expiryDate        = lsSelCmd.Field ("EXPIRY_DATE").asDateTime ();
        rCampDet.campEndTime       = lsSelCmd.Field ("END_TIME").asDateTime ();
        strcpy(rCampDet.campName   , lsSelCmd.Field ("CAMP_NAME").asString ());
        strcpy(rCampDet.clientName , lsSelCmd.Field ("CLIENT_NAME").asString ());
        rCampDet.alertMode         = (EnumObdAlertMode) lsSelCmd.Field ("ALERT_MODE").asShort();
        strcpy(lAlrtEvt            , lsSelCmd.Field ("CAMP_AEVENT").asString ());
        rCampDet.campAlertEvt[0] = '0';
        strncpy(&rCampDet.campAlertEvt[1], &lAlrtEvt[1], 99);
        memset(lAlrtEvt, '\0', sizeof(lAlrtEvt));
      strcpy(lAlrtEvt            , lsSelCmd.Field ("CLIENT_AEVENT").asString ());
      rCampDet.clientAlertEvt[0] = '0';
      strncpy(&rCampDet.clientAlertEvt[1], &lAlrtEvt[1], 99);

      strcpy(lAlrtFlg            , lsSelCmd.Field ("ALERT_FLAG").asString ());
      rCampDet.clientAlertFlg[0] = '0';
      strncpy(&rCampDet.clientAlertFlg[1], &lAlrtFlg[1], 19);
   }
   //lsSelCmd.FetchLast();
   while(lsSelCmd.FetchNext());

   if(((rCampDet.inPrgCount < rCampDet.campCallLimit ) && (rCampDet.campCallLimit <= rCampDet.clientCallLimit )) 
         || rCampDet.inPrgCount == 0)
   {*/
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT A.SCHEDULE_ID, A.SCHEDULE_MODE,A.DIAL_NUMBER,"
               " B.CAMP_NAME, B.CAMP_TYPE, B.CAMP_APPL_ID, "
               " A.CALLER_ID, A.CAMP_ID, A.PARAM_1, A.PARAM_2, A.PARAM_3, A.PARAM_4, A.PARAM_5, "
               " B.CLIENT_ID, A.END_TIME, A.START_TIME FROM OBD_SCHEDULE A, OBD_CAMPAIGN_MAST B "
               " WHERE A.START_TIME <= SYSDATE() AND A.CAMP_ID = :cmid AND A.CAMP_ID = B.CAMP_ID"
               " AND A.SCHEDULE_STATUS IN (:st1) AND DIAL_NUMBER NOT IN "
               " (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =:st2 ) " //AND A.CAMP_ID=:cmpid1)"
            " ORDER BY A.END_TIME ASC, CALL_ATTEMPTS ASC LIMIT 1");

         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsCmd.Param ("cmid").setAsLong ()    = CampId;
      lsCmd.Param ("st2").setAsShort ()    = IVR_IN_PROCESS;
      lsCmd.Param ("st1").setAsShort ()    = IVR_SCHEDULED;
      //lsCmd.Param ("cmpid1").setAsLong ()    = CampId;
      lsCmd.Execute ();
      if (true == lsCmd.FetchNext ())
      {
         //ObdSchdReq.scheduleReq.type = IVR_OBD;
         ObdSchdReq.scheduleReq.scheduleId       = lsCmd.Field ("SCHEDULE_ID").asLong ();
         ObdSchdReq.clientId                     = lsCmd.Field ("CLIENT_ID").asLong ();
         ObdSchdReq.campId                       = lsCmd.Field ("CAMP_ID").asLong ();
         ObdSchdReq.startTime                    = lsCmd.Field ("START_TIME").asDateTime ();
         ObdSchdReq.endTime                      = lsCmd.Field ("END_TIME").asDateTime ();
         ObdSchdReq.applType                     = lsCmd.Field ("CAMP_TYPE").asShort ();
         ObdSchdReq.applId                       = lsCmd.Field ("CAMP_APPL_ID").asLong ();

         ObdSchdReq.scheduleReq.mode             = (EnumReqMode)lsCmd.Field ("SCHEDULE_MODE").asShort ();
         sprintf(ObdSchdReq.scheduleReq.shortCode, "%d", ObdSchdReq.campId);
         strcpy(ObdSchdReq.scheduleReq.origAddr  , lsCmd.Field ("CALLER_ID").asString());
         strcpy(ObdSchdReq.scheduleReq.destAddr  , lsCmd.Field ("DIAL_NUMBER").asString());
         strcpy(ObdSchdReq.scheduleReq.appName  , lsCmd.Field ("CAMP_NAME").asString());
         strcpy(ObdSchdReq.scheduleReq.var[0]    , lsCmd.Field ("PARAM_1").asString());
         strcpy(ObdSchdReq.scheduleReq.var[1]    , lsCmd.Field ("PARAM_2").asString());
         strcpy(ObdSchdReq.scheduleReq.var[2]    , lsCmd.Field ("PARAM_3").asString());
         strcpy(ObdSchdReq.scheduleReq.var[3]    , lsCmd.Field ("PARAM_4").asString());
         strcpy(ObdSchdReq.scheduleReq.var[4]    , lsCmd.Field ("PARAM_5").asString());

         //ObdSchdReq.endTime.tm_mon = ObdSchdReq.endTime.tm_mon + 1;
         //ObdSchdReq.endTime.tm_year = ObdSchdReq.endTime.tm_year + 1900;
         ObdSchdReq.scheduleReq.varCount = 5;

         //lsCmd.FetchLast();
         while(lsCmd.FetchNext());
         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
      /*}
        else
        {
        return DB_RECORD_EXIST_ERR;
        }*/

   }
   catch (SAException & e)
   {
      lsCmdSet         = false;
      lsSelCmdSet      = true;
      lsSelInPrgCmdSet = true;

      return ErrorHandler (e, "FetchSchdReq()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchScheduleReq
// DESCRIPTION : Fetches the scheduled request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchScheduleReq(ObdScheduleReq& ObdSchdReq, UINT32& CampId,ObdTTSText &lObdTTSText) 
{
   static SACommand   lsCmd;
   static SACommand   lsRetryCmd;
   static SACommand   lsMinMaxCmd;
   static BOOLEAN     lsCmdSet         = false;
   static BOOLEAN     lsRetryCmdSet    = false;
   static BOOLEAN     lsMinMaxCmdSet   = false;
   static UINT32      lsLastScheduleId = 0;
   static UINT32      lsMinScheduleId  = 0;
   static UINT32      lsMaxScheduleId  = -1;
   static BOOLEAN     lsFirstRound     = true;

   TEXT    lLogText[MAX_LOG_TEXT_LEN + 1]= "";
   memset(&ObdSchdReq, 0, sizeof(ObdScheduleReq));
   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {

      if (lsMinMaxCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsMinMaxCmd.setConnection (&mConnection);
         /*      snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT MIN(SCHEDULE_ID) AS MIN_SCHEDULE_ID, "
                 " MAX(SCHEDULE_ID) AS MAX_SCHEDULE_ID, CAMP_ID "
                 " FROM OBD_SCHEDULE USE INDEX (PRIMARY) "
                 " WHERE CAMP_ID = :cmpId ");
                 */
         /*         snprintf (lSqlStr, MAX_SQL_STR_LEN,
                    "SELECT MIN(SCHEDULE_ID) AS MIN_SCHEDULE_ID, "
                    "MAX(SCHEDULE_ID) AS MAX_SCHEDULE_ID, CAMP_ID "
                    "FROM OBD_SCHEDULE "
                    "WHERE CAMP_ID = :cmpId ");
                    */
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "SELECT MIN(SCHEDULE_ID) AS MIN_SCHEDULE_ID, "
                  "MAX(SCHEDULE_ID) AS MAX_SCHEDULE_ID, CAMP_ID "
                  "FROM OBD_SCHEDULE "
                  "WHERE CAMP_ID = :cmpId "
                  "GROUP BY CAMP_ID");
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT MIN(SCHEDULE_ID) AS MIN_SCHEDULE_ID, "
                  " MAX(SCHEDULE_ID) AS MAX_SCHEDULE_ID, CAMP_ID "
                  " FROM OBD_SCHEDULE USE INDEX (PRIMARY) "
                  " WHERE CAMP_ID = :cmpId ");
         }
         lsMinMaxCmd.setCommandText (lSqlStr);
         lsMinMaxCmdSet = true;

         lsMinMaxCmd.Param ("cmpId").setAsLong ()    = CampId;
         lsMinMaxCmd.Execute ();

         if (true == lsMinMaxCmd.FetchNext ())
         {
            lsMinScheduleId = lsMinMaxCmd.Field ("MIN_SCHEDULE_ID").asLong ();
            lsMaxScheduleId = lsMinMaxCmd.Field ("MAX_SCHEDULE_ID").asLong ();
            lsLastScheduleId = lsMinScheduleId - 1;
            lsMaxScheduleId = lsMaxScheduleId + 1;//Divya
         }
         while(lsMinMaxCmd.FetchNext ());

         snprintf(lLogText, MAX_LOG_TEXT_LEN, "CMPID:%d MinSID:%d MaxSID:%d", CampId, lsMinScheduleId, lsMaxScheduleId);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP14, lLogText);
      }

      if(lsFirstRound)
      {
         if (lsCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

            lsCmd.setConnection (&mConnection);
            /* snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT SCHEDULE_ID, SCHEDULE_MODE,DIAL_NUMBER,"
               " CALLER_ID, CAMP_ID, PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, "
               " END_TIME, START_TIME FROM OBD_SCHEDULE USE INDEX (PRIMARY)"
               " WHERE SCHEDULE_ID >= :lastScheduleId AND SCHEDULE_ID <= :maxScheduleId AND CALL_ATTEMPTS = 0"
               " AND START_TIME <= SYSDATE() AND CAMP_ID = :cmpId "
               " AND SCHEDULE_STATUS IN (:status) AND DIAL_NUMBER NOT IN "
               " (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =:inProgressStatus)"
               " LIMIT 1");
               */
            /*            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                          "SELECT SCHEDULE_ID, SCHEDULE_MODE, DIAL_NUMBER, CALLER_ID, CAMP_ID, "
                          "PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, END_TIME, START_TIME "
                          "FROM OBD_SCHEDULE "
                          "WHERE SCHEDULE_ID >= :lastScheduleId "
                          "AND SCHEDULE_ID <= :maxScheduleId "
                          "AND CALL_ATTEMPTS = :callAttempts " // <- this must be passed in your bind variables
                          "AND START_TIME <= CURRENT_TIMESTAMP " // PostgreSQL equivalent of SYSDATE()
                          "AND CAMP_ID = :cmpId "
                          "AND SCHEDULE_STATUS IN (:status) "
                          "AND DIAL_NUMBER NOT IN ("
                          "SELECT DIAL_NUMBER FROM OBD_SCHEDULE "
                          "WHERE SCHEDULE_STATUS = :inProgressStatus"
                          ") "
                          "LIMIT 1");
                          */
            if (mDbClient == SA_PostgreSQL_Client) {
               snprintf(lLogText, MAX_LOG_TEXT_LEN,
                     "Calling query for TTS feature: lObdTTSText.dlType=%d", lObdTTSText.dlType);
               T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(DBP08, lLogText);


               if(lObdTTSText.dlType ==4){

                  snprintf(lLogText, MAX_LOG_TEXT_LEN,
                        "Using TTS-enabled filter in query for CAMP_ID=%d", lObdTTSText.campId);
                  T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(DBP08, lLogText);

                  snprintf(lSqlStr, MAX_SQL_STR_LEN,
                        "SELECT SCHEDULE_ID, SCHEDULE_MODE, DIAL_NUMBER, CALLER_ID, CAMP_ID, "
                        "PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, END_TIME, START_TIME "
                        "FROM OBD_SCHEDULE "
                        "WHERE SCHEDULE_ID >= :lastScheduleId "
                        "AND SCHEDULE_ID <= :maxScheduleId "
                        "AND CALL_ATTEMPTS = :callAttempts "
                        "AND START_TIME <= CURRENT_TIMESTAMP "
                        "AND CAMP_ID = :cmpId "
                        "AND SCHEDULE_STATUS IN (:status) AND tts_enabled=2 "
                        "AND DIAL_NUMBER NOT IN ("
                        "SELECT DIAL_NUMBER FROM OBD_SCHEDULE "
                        "WHERE SCHEDULE_STATUS = :inProgressStatus "
                        ") "
                        "LIMIT 1");
               }else{
                  snprintf(lLogText, MAX_LOG_TEXT_LEN,
                        "Using standard query for dlType=%d without TTS filter", lObdTTSText.dlType);
                  T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
                  gLog.GenerateLog(DBP08, lLogText);

                  snprintf(lSqlStr, MAX_SQL_STR_LEN,
                        "SELECT SCHEDULE_ID, SCHEDULE_MODE, DIAL_NUMBER, CALLER_ID, CAMP_ID, "
                        "PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, END_TIME, START_TIME "
                        "FROM OBD_SCHEDULE "
                        "WHERE SCHEDULE_ID >= :lastScheduleId "
                        "AND SCHEDULE_ID <= :maxScheduleId "
                        "AND CALL_ATTEMPTS = :callAttempts "
                        "AND START_TIME <= CURRENT_TIMESTAMP "
                        "AND CAMP_ID = :cmpId "
                        "AND SCHEDULE_STATUS IN (:status) "
                        "AND DIAL_NUMBER NOT IN ("
                        "SELECT DIAL_NUMBER FROM OBD_SCHEDULE "
                        "WHERE SCHEDULE_STATUS = :inProgressStatus "
                        ") "
                        "LIMIT 1");
               }
            }else{
               snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT SCHEDULE_ID, SCHEDULE_MODE,DIAL_NUMBER,"
                     " CALLER_ID, CAMP_ID, PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, "
                     " END_TIME, START_TIME FROM OBD_SCHEDULE USE INDEX (PRIMARY)"
                     " WHERE SCHEDULE_ID >= :lastScheduleId AND SCHEDULE_ID <= :maxScheduleId AND CALL_ATTEMPTS = 0"
                     " AND START_TIME <= SYSDATE() AND CAMP_ID = :cmpId "
                     " AND SCHEDULE_STATUS IN (:status) AND DIAL_NUMBER NOT IN "
                     " (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =:inProgressStatus)"
                     " LIMIT 1");
            }
            lsCmd.setCommandText (lSqlStr);
            lsCmdSet = true;
         }

         lsCmd.Param ("maxScheduleId").setAsLong ()    = lsMaxScheduleId; 
         lsCmd.Param ("lastScheduleId").setAsLong ()   = lsLastScheduleId;
         lsCmd.Param ("cmpId").setAsLong ()            = CampId;
         lsCmd.Param ("status").setAsShort ()    = IVR_SCHEDULED;
         lsCmd.Param ("inProgressStatus").setAsShort ()    = IVR_IN_PROCESS;
         lsCmd.Param ("callAttempts").setAsShort () = ObdSchdReq.callAttempts;

         lsCmd.Execute ();

         if (true == lsCmd.FetchNext ())
         {
            //ObdSchdReq.clientId                     = lsCmd.Field ("CLIENT_ID").asLong ();
            //ObdSchdReq.applType                     = lsCmd.Field ("CAMP_TYPE").asShort ();
            //ObdSchdReq.applId                       = lsCmd.Field ("CAMP_APPL_ID").asLong ();
            //strcpy(ObdSchdReq.scheduleReq.appName  , lsCmd.Field ("CAMP_NAME").asString());

            //ObdSchdReq.scheduleReq.type = IVR_OBD;
            ObdSchdReq.scheduleReq.scheduleId       = lsCmd.Field ("SCHEDULE_ID").asLong ();
            ObdSchdReq.campId                       = lsCmd.Field ("CAMP_ID").asLong ();
            ObdSchdReq.startTime                    = lsCmd.Field ("START_TIME").asDateTime ();
            ObdSchdReq.endTime                      = lsCmd.Field ("END_TIME").asDateTime ();
            ObdSchdReq.callAttempts                 = 0;

            ObdSchdReq.scheduleReq.mode             = (EnumReqMode)lsCmd.Field ("SCHEDULE_MODE").asShort ();
            sprintf(ObdSchdReq.scheduleReq.shortCode, "%d", ObdSchdReq.campId);
            strcpy(ObdSchdReq.scheduleReq.origAddr  , lsCmd.Field ("CALLER_ID").asString());
            strcpy(ObdSchdReq.scheduleReq.destAddr  , lsCmd.Field ("DIAL_NUMBER").asString());
            strcpy(ObdSchdReq.scheduleReq.var[0]    , lsCmd.Field ("PARAM_1").asString());
            strcpy(ObdSchdReq.scheduleReq.var[1]    , lsCmd.Field ("PARAM_2").asString());
            strcpy(ObdSchdReq.scheduleReq.var[2]    , lsCmd.Field ("PARAM_3").asString());
            strcpy(ObdSchdReq.scheduleReq.var[3]    , lsCmd.Field ("PARAM_4").asString());
            strcpy(ObdSchdReq.scheduleReq.var[4]    , lsCmd.Field ("PARAM_5").asString());

            //ObdSchdReq.endTime.tm_mon = ObdSchdReq.endTime.tm_mon + 1;
            //ObdSchdReq.endTime.tm_year = ObdSchdReq.endTime.tm_year + 1900;
            ObdSchdReq.scheduleReq.varCount = 5;

            while(lsCmd.FetchNext());

            lsLastScheduleId = ObdSchdReq.scheduleReq.scheduleId;
            if ((0 == lsMinScheduleId) || (lsLastScheduleId < lsMinScheduleId ))
               lsMinScheduleId = lsLastScheduleId;
            if ((0 == lsMaxScheduleId) || (lsLastScheduleId > lsMaxScheduleId ))
               lsMaxScheduleId = lsLastScheduleId;

            return DB_NO_ERR;
         }
         else
            lsFirstRound = false;

      }

      if (lsRetryCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsRetryCmd.setConnection (&mConnection);
         /*         snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT SCHEDULE_ID, SCHEDULE_MODE,DIAL_NUMBER,"
                    " CALLER_ID, CAMP_ID, PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, "
                    " END_TIME, START_TIME, CALL_ATTEMPTS"
                    " FROM OBD_SCHEDULE " //  USE INDEX (PRIMARY) - In case of retry use OBD_SCHEDULE_STATUS index
                    " WHERE SCHEDULE_ID >= :minScheduleId AND SCHEDULE_ID <= :maxScheduleId "
                    " AND START_TIME <= SYSDATE() AND CAMP_ID = :cmpId "
                    " AND SCHEDULE_STATUS IN (:status) AND DIAL_NUMBER NOT IN "
                    " (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =:inProgressStatus)"
                    " LIMIT 1");
                    */
         if (mDbClient == SA_PostgreSQL_Client) {
            if(lObdTTSText.dlType ==4){

               snprintf(lLogText, MAX_LOG_TEXT_LEN,
                     "Using TTS-enabled filter in query for CAMP_ID=%d", lObdTTSText.campId);
               T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(DBP08, lLogText);
               snprintf(lSqlStr, MAX_SQL_STR_LEN,
                     "SELECT SCHEDULE_ID, SCHEDULE_MODE, DIAL_NUMBER, CALLER_ID, CAMP_ID, "
                     "PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, END_TIME, START_TIME, CALL_ATTEMPTS "
                     "FROM OBD_SCHEDULE "
                     "WHERE SCHEDULE_ID >= :minScheduleId "
                     "AND SCHEDULE_ID <= :maxScheduleId "
                     "AND START_TIME <= CURRENT_TIMESTAMP "
                     "AND CAMP_ID = :cmpId "
                     "AND SCHEDULE_STATUS IN (:status) AND tts_enabled=2  "
                     "AND DIAL_NUMBER NOT IN ("
                     "SELECT DIAL_NUMBER FROM OBD_SCHEDULE "
                     "WHERE SCHEDULE_STATUS = :inProgressStatus"
                     ") "
                     "LIMIT 1");

            }else{
               snprintf(lLogText, MAX_LOG_TEXT_LEN,
                     "Using standard query for dlType=%d without TTS filter", lObdTTSText.dlType);
               T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
               gLog.GenerateLog(DBP08, lLogText);

               snprintf(lSqlStr, MAX_SQL_STR_LEN,
                     "SELECT SCHEDULE_ID, SCHEDULE_MODE, DIAL_NUMBER, CALLER_ID, CAMP_ID, "
                     "PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, END_TIME, START_TIME, CALL_ATTEMPTS "
                     "FROM OBD_SCHEDULE "
                     "WHERE SCHEDULE_ID >= :minScheduleId "
                     "AND SCHEDULE_ID <= :maxScheduleId "
                     "AND START_TIME <= CURRENT_TIMESTAMP "
                     "AND CAMP_ID = :cmpId "
                     "AND SCHEDULE_STATUS IN (:status) "
                     "AND DIAL_NUMBER NOT IN ("
                     "SELECT DIAL_NUMBER FROM OBD_SCHEDULE "
                     "WHERE SCHEDULE_STATUS = :inProgressStatus"
                     ") "
                     "LIMIT 1");
            }
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN, "SELECT SCHEDULE_ID, SCHEDULE_MODE,DIAL_NUMBER,"
                  " CALLER_ID, CAMP_ID, PARAM_1, PARAM_2, PARAM_3, PARAM_4, PARAM_5, "
                  " END_TIME, START_TIME, CALL_ATTEMPTS"
                  " FROM OBD_SCHEDULE " //  USE INDEX (PRIMARY) - In case of retry use OBD_SCHEDULE_STATUS index
                  " WHERE SCHEDULE_ID >= :minScheduleId AND SCHEDULE_ID <= :maxScheduleId "
                  " AND START_TIME <= SYSDATE() AND CAMP_ID = :cmpId "
                  " AND SCHEDULE_STATUS IN (:status) AND DIAL_NUMBER NOT IN "
                  " (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =:inProgressStatus)"
                  " LIMIT 1");
         }
         lsRetryCmd.setCommandText (lSqlStr);
         lsRetryCmdSet = true;
      }

      lsRetryCmd.Param ("minScheduleId").setAsLong ()    = lsMinScheduleId;
      lsRetryCmd.Param ("maxScheduleId").setAsLong ()    = lsMaxScheduleId;
      lsRetryCmd.Param ("cmpId").setAsLong ()    = CampId;
      lsRetryCmd.Param ("status").setAsShort ()    = IVR_SCHEDULED;
      lsRetryCmd.Param ("inProgressStatus").setAsShort ()    = IVR_IN_PROCESS;



      lsRetryCmd.Execute ();
      if (true == lsRetryCmd.FetchNext ())
      {
         T(gTrace, printf("%s: TBR :  Retry Record Found\n", gProcessName););
         //ObdSchdReq.clientId                     = lsRetryCmd.Field ("CLIENT_ID").asLong ();
         //ObdSchdReq.applType                     = lsRetryCmd.Field ("CAMP_TYPE").asShort ();
         //ObdSchdReq.applId                       = lsRetryCmd.Field ("CAMP_APPL_ID").asLong ();
         //strcpy(ObdSchdReq.scheduleReq.appName  , lsRetryCmd.Field ("CAMP_NAME").asString());
         //ObdSchdReq.scheduleReq.type = IVR_OBD;
         ObdSchdReq.scheduleReq.scheduleId       = lsRetryCmd.Field ("SCHEDULE_ID").asLong ();
         ObdSchdReq.campId                       = lsRetryCmd.Field ("CAMP_ID").asLong ();
         ObdSchdReq.startTime                    = lsRetryCmd.Field ("START_TIME").asDateTime ();
         ObdSchdReq.endTime                      = lsRetryCmd.Field ("END_TIME").asDateTime ();
         ObdSchdReq.callAttempts                 = lsRetryCmd.Field ("CALL_ATTEMPTS").asShort ();

         ObdSchdReq.scheduleReq.mode             = (EnumReqMode)lsRetryCmd.Field ("SCHEDULE_MODE").asShort ();
         sprintf(ObdSchdReq.scheduleReq.shortCode, "%d", ObdSchdReq.campId);
         strcpy(ObdSchdReq.scheduleReq.origAddr  , lsRetryCmd.Field ("CALLER_ID").asString());
         strcpy(ObdSchdReq.scheduleReq.destAddr  , lsRetryCmd.Field ("DIAL_NUMBER").asString());
         strcpy(ObdSchdReq.scheduleReq.var[0]    , lsRetryCmd.Field ("PARAM_1").asString());
         strcpy(ObdSchdReq.scheduleReq.var[1]    , lsRetryCmd.Field ("PARAM_2").asString());
         strcpy(ObdSchdReq.scheduleReq.var[2]    , lsRetryCmd.Field ("PARAM_3").asString());
         strcpy(ObdSchdReq.scheduleReq.var[3]    , lsRetryCmd.Field ("PARAM_4").asString());
         strcpy(ObdSchdReq.scheduleReq.var[4]    , lsRetryCmd.Field ("PARAM_5").asString());

         //ObdSchdReq.endTime.tm_mon = ObdSchdReq.endTime.tm_mon + 1;
         //ObdSchdReq.endTime.tm_year = ObdSchdReq.endTime.tm_year + 1900;
         ObdSchdReq.scheduleReq.varCount = 5;

         while(lsRetryCmd.FetchNext());
         return DB_NO_ERR;
      }
      else
      {
         T(gTrace, printf("%s: TBR :  Retry Record Not Found\n", gProcessName););
         lsFirstRound = true;
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch (SAException & e)
   {
      lsCmdSet         = false;
      lsRetryCmdSet    = false;
      return ErrorHandler (e, "FetchScheduleReq()");
   }
}

//----------------------------------------------------------------------
// METHOD      : GetAvgCD
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::GetAvgCD(UINT32& ClientId, UINT32& CampId, INT32& AvgCD, INT32& CQ, INT32& CUQ)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsSelCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsSelCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " SELECT SUCCESS_COUNT, CAMP_QUOTA, USED_QUOTA FROM "
               " OBD_CAMPAIGN_MAST WHERE CAMP_ID=:cmpid AND CLIENT_ID = :cid"
               );

         lsSelCmd.setCommandText (lSqlStr);
         lsSelCmdSet = true;
      }

      lsSelCmd.Param ("cmpid").setAsLong () = CampId;
      lsSelCmd.Param ("cid").setAsLong ()   = ClientId;
      lsSelCmd.Execute ();
      if (true == lsSelCmd.FetchNext ())
      {
         //AvgCD = lsSelCmd.Field ("AVGT").asLong ();
         AvgCD = lsSelCmd.Field ("SUCCESS_COUNT").asLong ();
         //INT16 AvgCD1 = lsSelCmd.Field ("SUCCESS_COUNT").asShort ();
         CQ    = lsSelCmd.Field ("CAMP_QUOTA").asLong ();
         CUQ   = lsSelCmd.Field ("USED_QUOTA").asLong ();
         while(lsSelCmd.FetchNext());
         return DB_NO_ERR;
      }
      return DB_NO_RECORD_FOUND_ERR;
   }
   catch(SAException& e)
   {
      lsSelCmdSet = false;
      return ErrorHandler(e, "GetAvgCD()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateSchdDet 
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateSchdDet(ObdScheduleReq& ObdSchdReq,EnumScheduleStatus status, int ErrCode)
{
   static SACommand   lsUpCmd;
   static SACommand   lsUpShCmd;
   static BOOLEAN     lsUpCmdSet   = false;
   static BOOLEAN     lsUpShCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet   = false;
      lsUpShCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpShCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpShCmd.setConnection (&mConnection);
         /*     snprintf (lSqlStr, MAX_SQL_STR_LEN, 
                " UPDATE OBD_SCHEDULE SET SCHEDULE_STATUS=:st, DISPATCH_TIME=SYSDATE(),ERROR_ID=:eid "
                " WHERE SCHEDULE_ID =:sid" );
                */
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "UPDATE OBD_SCHEDULE SET SCHEDULE_STATUS = :st, "
                  "DISPATCH_TIME = CURRENT_TIMESTAMP, ERROR_ID = :eid "
                  "WHERE SCHEDULE_ID = :sid");
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_SCHEDULE SET SCHEDULE_STATUS=:st, DISPATCH_TIME=SYSDATE(),ERROR_ID=:eid "
                  " WHERE SCHEDULE_ID =:sid" );
         }
         lsUpShCmd.setCommandText (lSqlStr);
         lsUpShCmdSet = true;
      }

      lsUpShCmd.Param ("st").setAsShort()        = status;
      //lsUpShCmd.Param ("dispt").setAsDateTime () = ObdSchdReq.dispTime;
      lsUpShCmd.Param ("sid").setAsLong ()       = ObdSchdReq.scheduleReq.scheduleId;
      lsUpShCmd.Param ("eid").setAsLong ()       = ErrCode;
      lsUpShCmd.Execute ();
      INT16 lRowsAffected = lsUpShCmd.RowsAffected();

      while(lsUpShCmd.FetchNext());

      if(lRowsAffected > 0)
      {
         //UpdateSchdStatus(ObdSchdReq.campId, status, 0);
         if(status == IVR_IN_PROCESS)
         {
            if (lsUpCmdSet == false)
            {
               TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

               lsUpCmd.setConnection (&mConnection);
               snprintf (lSqlStr, MAX_SQL_STR_LEN, 
                     " UPDATE OBD_CAMPAIGN_MAST SET DIALLED_COUNT = DIALLED_COUNT + 1 , "
                     "  FIRST_ATTEMPT_COUNT  = FIRST_ATTEMPT_COUNT + :isFirstAttempt , "
                     "  CALLS_IN_PROGRESS = CALLS_IN_PROGRESS + 1 "
                     " WHERE CAMP_ID =:cmid" );

               lsUpCmd.setCommandText (lSqlStr);

               lsUpCmdSet = true;
            }

            lsUpCmd.Param ("cmid").setAsLong () = ObdSchdReq.campId;
            lsUpCmd.Param ("isFirstAttempt").setAsShort () = (ObdSchdReq.callAttempts?0:1);
            lsUpCmd.Execute ();
         }

         return DB_NO_ERR;
      }
      return DB_NO_RECORD_FOUND_ERR;
   }
   catch(SAException& e)
   {
      lsUpCmdSet = false;
      lsUpShCmdSet = true;
      return ErrorHandler(e, "UpdateSchdDet()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdCallFlow 
// DESCRIPTION : Fetches the Call Flow request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchObdCallFlow(ObdCallFlow & lObdCallFlow)
{
   static SACommand   lsSelCmd;
   static SACommand   lsUpdateCmd;
   static BOOLEAN     lsCmdSet         = false;
   UINT32 lCount       = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID, QL_APP_ID, QL_APP_NAME, LANGUAGE_ID, NUM_OF_PROMPTS, PARAM_COUNT "
               " FROM OBD_QL_TYPE2_MAST WHERE STATUS = 0 LIMIT 1");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Execute();
      lCount=0;

      if (true == lsSelCmd.FetchNext())
      {
         lObdCallFlow.clientId  = lsSelCmd.Field("CLIENT_ID").asLong();
         lObdCallFlow.appId  = lsSelCmd.Field("QL_APP_ID").asLong();
         strcpy(lObdCallFlow.appName, lsSelCmd.Field("QL_APP_NAME").asString());
         lObdCallFlow.langId = lsSelCmd.Field("LANGUAGE_ID").asShort();
         lObdCallFlow.promptNum = lsSelCmd.Field("NUM_OF_PROMPTS").asLong();
         lObdCallFlow.promptCount = lsSelCmd.Field("PARAM_COUNT").asLong();
         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"FetchObdCallFlow()");
   }
}
//----------------------------------------------------------------------
// METHOD      : UpdateObdCallFlow
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateObdCallFlow(ObdCallFlow & lObdCallFlow, INT16 lStatus)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         //      snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //          " UPDATE OBD_QL_TYPE2_MAST SET STATUS=:lstatus"
         //        " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "UPDATE OBD_QL_TYPE2_MAST SET STATUS = :lstatus "
                  "WHERE ctid = ( "
                  "   SELECT ctid FROM OBD_QL_TYPE2_MAST "
                  "   WHERE CLIENT_ID = :clid AND QL_APP_ID = :appid "
                  "   LIMIT 1 "
                  ")");
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE2_MAST SET STATUS=:lstatus"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lstatus").setAsShort ()  = lStatus;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();

      while(lsUpVxmlCmd.FetchNext());

      if(lRowsAffected > 0)
      {
         T(gTrace, printf("%s: Status updated for Application Id: %d\n",
                  gProcessName, lObdCallFlow.appId););

         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "UpdateObdCallFlow()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdCallFlowDet 
// DESCRIPTION : Fetches the Call Flow request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchObdCallFlowDet(ObdCallFlow lObdCallFlow, ObdCallFlow lTempObdCallFlow[IVR_NO_OF_SCHEDULE_RECORDS], UINT32 & lRecCount)
{
   static SACommand   lsSelFlowCmd;
   static BOOLEAN     lsCmdFlowSet         = false;
   static BOOLEAN     lsCmdExeSet          = false;
   UINT32 lCount       = 0;
   // INT16  lRecordCnt   = 0;

   try
   {
      if (lsCmdFlowSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelFlowCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT SEQUENCE_NUM, PROMPT_TYPE, PROMPT_NAME, PARAM_FORMAT"
               " FROM OBD_QL_TYPE2_DETAILS  WHERE QL_APP_ID=:appid ORDER BY SEQUENCE_NUM ");
         lsSelFlowCmd.setCommandText (lSqlStr);
         lsCmdFlowSet = true;
      }

      lsSelFlowCmd.Param ("appid").setAsLong ()  = lObdCallFlow.appId;
      lsSelFlowCmd.Execute();
      lCount=0;
      while(true == lsSelFlowCmd.FetchNext ())
      {
         lTempObdCallFlow[lCount].seqnum     = lsSelFlowCmd.Field("SEQUENCE_NUM").asLong();
         lTempObdCallFlow[lCount].promptype     = lsSelFlowCmd.Field("PROMPT_TYPE").asShort();
         strcpy(lTempObdCallFlow[lCount].audioFilePath, lsSelFlowCmd.Field("PROMPT_NAME").asString());
         strcpy(lTempObdCallFlow[lCount].paramFormate, lsSelFlowCmd.Field("PARAM_FORMAT").asString());
         lRecCount++;
         lCount++;
      }

      while(lsSelFlowCmd.FetchNext());

      if( lRecCount > 0)
         return DB_NO_ERR;
      else
         return DB_NO_RECORD_FOUND_ERR;

   }
   catch(SAException& e)
   {
      lsCmdFlowSet = false;
      lsCmdExeSet = false;
      return ErrorHandler(e,"FetchObdCallFlowDet()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdLangDet
// DESCRIPTION : Fetches the Language details
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchObdLangDet(TEXT* lParam, TEXT* lType, TEXT* rFormat)
{
   static SACommand   lsSelCmd;
   static SACommand   lsFormatSelCmd;
   static SACommand   lsUpdateCmd;
   static BOOLEAN     lsCmdSet         = false;
   UINT32             lSpeakId = 0;
   lSpeakId = atoi((char*)lParam);

   T(gTrace, printf("%s: Format: %s, SpeakId:%d\n", gProcessName, lParam, lSpeakId););

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsFormatSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT TYPE, FORMAT"
               " FROM SPEAK_FORMAT_DISPLAY WHERE FORMAT=:format LIMIT 1");
         lsFormatSelCmd.setCommandText (lSqlStr);

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT TYPE, FORMAT"
               " FROM SPEAK_FORMAT_DISPLAY WHERE SPEAK_ID=:spkid LIMIT 1");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      if(lSpeakId != 0)
      {
         lsSelCmd.Param ("spkid").setAsShort() = lSpeakId;
         lsSelCmd.Execute();

         if (true == lsSelCmd.FetchNext())
         {
            strcpy(lType, lsSelCmd.Field("TYPE").asString());
            strcpy(rFormat, lsSelCmd.Field("FORMAT").asString());
            T(gTrace, printf("%s: Type: %s, Format: %s\n", gProcessName, lType, rFormat););
            while(lsSelCmd.FetchNext());
            return DB_NO_ERR;
         }
         else
         {
            return DB_NO_RECORD_FOUND_ERR;
         }
      }
      else
      {
         lsFormatSelCmd.Param ("format").setAsString() = lParam;
         lsFormatSelCmd.Execute();

         if (true == lsFormatSelCmd.FetchNext())
         {
            strcpy(lType, lsFormatSelCmd.Field("TYPE").asString());
            strcpy(rFormat, lsFormatSelCmd.Field("FORMAT").asString());
            T(gTrace, printf("%s: Type: %s, Format: %s\n", gProcessName, lType, rFormat););
            while(lsFormatSelCmd.FetchNext());
            return DB_NO_ERR;
         }
         else
         {
            return DB_NO_RECORD_FOUND_ERR;
         }
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"FetchObdLangDet()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateDispatcherStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateDispatcherStatus(UINT32& campId, UINT8 status, UINT32 clientId)
{
   static SACommand   lsUpCmd;
   static BOOLEAN     lsUpCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               " UPDATE OBD_CAMPAIGN_MAST SET DISP_ACTIVE =:status"
               " WHERE CAMP_ID = :campId" );
         T(gTrace, printf("%s SQL STRING:%s\n", gProcessName, lSqlStr););

         lsUpCmd.setCommandText (lSqlStr);
         lsUpCmdSet = true;
      }

      lsUpCmd.Param ("status").setAsShort()  = status;
      lsUpCmd.Param ("campId").setAsLong () = campId;
      lsUpCmd.Execute ();
      while(lsUpCmd.FetchNext());

      INT16 lRowsAffected = lsUpCmd.RowsAffected();
      if(lRowsAffected > 0)
      {
         if(status == 0)
         {
            UINT8 lDispatcherExit=1;
            SACommand lsRescheduleCmd;
            lsRescheduleCmd.setConnection (&mConnection);
            if (mDbClient == SA_PostgreSQL_Client) {
               lsRescheduleCmd.setCommandText("CALL reschedule_camp(:i_campid, :i_clientid, :i_dispatcher_exit)");
               lsRescheduleCmd.Param("i_campid").setParamType(SA_dtNumeric);
               lsRescheduleCmd.Param("i_clientid").setParamType(SA_dtNumeric);
               lsRescheduleCmd.Param("i_dispatcher_exit").setParamType(SA_dtNumeric);

               lsRescheduleCmd.Param("i_campid").setAsLong() = campId;
               lsRescheduleCmd.Param("i_clientid").setAsLong() = clientId;
               lsRescheduleCmd.Param("i_dispatcher_exit").setAsLong() = lDispatcherExit;
            }else{
               lsRescheduleCmd.setCommandText ("RESCHEDULE_CAMP");

               lsRescheduleCmd.Param ("i_campid").setParamType (SA_dtNumeric);
               lsRescheduleCmd.Param ("i_clientid").setParamType (SA_dtNumeric);
               lsRescheduleCmd.Param ("i_dispatcher_exit").setParamType (SA_dtNumeric);

               lsRescheduleCmd.Param ("i_campid").setAsLong () = campId;
               lsRescheduleCmd.Param ("i_clientid").setAsLong () = clientId;
               lsRescheduleCmd.Param ("i_dispatcher_exit").setAsShort() = lDispatcherExit ;
            }
            lsRescheduleCmd.Execute ();

            while(lsRescheduleCmd.FetchNext());

         }
         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpCmdSet     = false;
      return ErrorHandler(e, "UpdateDispatcherStatus()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateSchdStatus 
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateSchdStatus(UINT32& SchId,EnumScheduleStatus& status, int ErrId)
{
   static SACommand   lsUpCmd;
   static BOOLEAN     lsUpCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " UPDATE OBD_SCHEDULE SET SCHEDULE_STATUS=:st, ERROR_ID=:eid"
               " WHERE SCHEDULE_ID = :sid" );
         T(gTrace, printf("%s SQL STRING:%s\n", gProcessName, lSqlStr););

         lsUpCmd.setCommandText (lSqlStr);
         lsUpCmdSet = true;
      }

      lsUpCmd.Param ("st").setAsShort()  = status;
      lsUpCmd.Param ("eid").setAsLong () = ErrId;
      lsUpCmd.Param ("sid").setAsLong () = SchId;
      lsUpCmd.Execute ();
      // }
      while(lsUpCmd.FetchNext());

   INT16 lRowsAffected = lsUpCmd.RowsAffected();
   if(lRowsAffected > 0)
   {
      return DB_NO_ERR;
   }
   else
   {
      return DB_UPDATE_FAILURE_ERR;
   }
}
catch(SAException& e)
{
   lsUpCmdSet     = false;
   ErrorHandler(e, "UpdateSchdStatus()");
   return DB_UPDATE_FAILURE_ERR;
}
}

//----------------------------------------------------------------------
// METHOD      : UpdateCampStatus 
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateCampStatus(UINT32& CampId,EnumObdCampStatus& status, int ErrId)
{
   static SACommand   lsUpCampCmd;
   static SACommand   lsUpDlCampCmd;
   static SACommand   lsUpShCampCmd;
   static BOOLEAN     lsUpCampCmdSet = false;
   static BOOLEAN     lsUpDlCmdSet   = false;
   static BOOLEAN     lsUpShCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCampCmdSet   = false;
      return lDbErr;
   }

   try
   {


      if (lsUpCampCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCampCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " UPDATE OBD_CAMPAIGN_MAST SET CAMP_STATUS=:cst"
               " WHERE CAMP_ID = :cid" );

         lsUpCampCmd.setCommandText (lSqlStr);
         lsUpCampCmdSet = true;
      }

      lsUpCampCmd.Param ("cid").setAsLong () = CampId;
      lsUpCampCmd.Param ("cst").setAsShort() =  status;

      lsUpCampCmd.Execute ();

      while(lsUpCampCmd.FetchNext());

      if(status == OBD_CAMP_STATUS_PAUSED
            || status == OBD_CAMP_STATUS_EXPIRED
            || status == OBD_CAMP_STATUS_STOPPED)
      {

         //UpdateDlStatus(CampId, 0);

         if(ErrId != 0)
         {
            if (lsUpShCmdSet == false)
            {
               TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

               lsUpShCampCmd.setConnection (&mConnection);
               snprintf (lSqlStr, MAX_SQL_STR_LEN, 
                     " UPDATE OBD_SCHEDULE SET ERROR_ID = :eid"
                     " WHERE SCHEDULE_STATUS = 0 AND CAMP_ID = :cmid");

               lsUpShCampCmd.setCommandText (lSqlStr);
               lsUpShCmdSet = true;
            }

            lsUpShCampCmd.Param ("eid").setAsLong ()  = ErrId;
            lsUpShCampCmd.Param ("cmid").setAsLong () = CampId;

            lsUpShCampCmd.Execute ();

            while(lsUpShCampCmd.FetchNext());
         }
      }

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpCampCmdSet = false;
      lsUpDlCmdSet   = false;
      lsUpShCmdSet   = false;
      ErrorHandler(e, "UpdateCampStatus()");
      return DB_UPDATE_FAILURE_ERR;
   }
}
//----------------------------------------------------------------------
// METHOD      : UpdateSchdStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateSchdStatus(UINT32& SchId,EnumScheduleStatus& status, UINT32 ErrId, UINT32 CallDur, UINT32 SetupDur, TEXT DtmfRcvd[], INT16 HomeTz, UINT32 QuotaSet)
{ 
   static SACommand   lsUpCmd;
   static SACommand   lsUpCampCmd;
   static BOOLEAN     lsUpCmdSet   = false;

   INT16  lResult = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCmdSet   = false;
      return lDbErr;
   }
   try
   {
      if (lsUpCmdSet == false)
      {
         lsUpCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
            lsUpCmd.setCommandText("CALL OBD_RESP_STATUS_UPDATE_PROC("
                  ":in_schedule_id, :in_schedule_status, :in_error_id,"
                  ":in_call_duration, :in_setup_duration, :in_dtmf_rcvd,"
                  ":in_home_tz, :in_quota_mod, :o_result)");
         }else{
            lsUpCmd.setCommandText ("OBD_RESP_STATUS_UPDATE_PROC");
         }
         lsUpCmdSet = true;
      }
      lsUpCmd.Param ("in_schedule_id").setParamType (SA_dtNumeric);
      lsUpCmd.Param ("in_schedule_status").setParamType (SA_dtNumeric);
      lsUpCmd.Param ("in_error_id").setParamType (SA_dtNumeric);
      lsUpCmd.Param ("in_call_duration").setParamType(SA_dtNumeric);
      lsUpCmd.Param ("in_setup_duration").setParamType(SA_dtNumeric);
      lsUpCmd.Param ("in_dtmf_rcvd").setParamType(SA_dtString);
      lsUpCmd.Param ("in_home_tz").setParamType (SA_dtNumeric);
      lsUpCmd.Param ("in_quota_mod").setParamType(SA_dtNumeric);
      lsUpCmd.Param ("o_result").setParamType (SA_dtNumeric);

      lsUpCmd.Param ("in_schedule_status").setAsShort() = status;
      lsUpCmd.Param ("in_error_id").setAsLong () = ErrId;
      lsUpCmd.Param ("in_schedule_id").setAsLong () = SchId;
      lsUpCmd.Param ("in_call_duration").setAsLong() = CallDur;
      lsUpCmd.Param ("in_setup_duration").setAsLong() = SetupDur;
      lsUpCmd.Param ("in_dtmf_rcvd").setAsString() = DtmfRcvd;
      lsUpCmd.Param ("in_home_tz").setAsLong ()   = HomeTz;
      lsUpCmd.Param ("in_quota_mod").setAsLong() = QuotaSet;

      lsUpCmd.Execute ();
      if (mDbClient == SA_PostgreSQL_Client) {
         if (lsUpCmd.FetchNext()) {
            lResult= lsUpCmd[1].asShort();  // 1-based indexing for result columns
         }
      }else{
         lResult = lsUpCmd.Param("o_result").asShort ();
      }
      /*if(lsUpCmd.FetchNext()){

        lResult = lsUpCmd["o_result"].asShort ();

        }
        */
      //if (true == lsUpCmd.FetchNext())
      //{  
      //   lsUpCmd.FetchLast();
      //   while(lsUpCmd.FetchNext());
      //   return DB_NO_ERR;
      //}
      while(lsUpCmd.FetchNext());

      if(lResult)
         return DB_NO_ERR;
      else
         return DB_UPDATE_FAILURE_ERR;
   }

   catch (SAException & e)
   {
      lsUpCmdSet = false;

      ErrorHandler (e, "UpdateSchdStatus()");
      return DB_UPDATE_FAILURE_ERR;
   }
}

//----------------------------------------------------------------------
// METHOD      : Updatetypemast
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::Updatetypemast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[], INT16 lPromptCount, INT16 lParamCount)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);

         //     snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //         " UPDATE OBD_QL_TYPE2_MAST SET VXML_APP_DIR=:ldir, NUM_OF_PROMPTS=:lpromptCount, PARAM_COUNT=:lparamCount"
         //       " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH one_row AS (                                                  "
                  "    SELECT ctid                                                    "
                  "    FROM OBD_QL_TYPE2_MAST                                         "
                  "    WHERE CLIENT_ID = :clid AND QL_APP_ID = :appid                 "
                  "    LIMIT 1                                                        "
                  ")                                                                   "
                  "UPDATE OBD_QL_TYPE2_MAST AS m                                      "
                  "SET VXML_APP_DIR = :ldir,                                          "
                  "    NUM_OF_PROMPTS = :lpromptCount,                                "
                  "    PARAM_COUNT = :lparamCount                                     "
                  "FROM one_row o                                                     "
                  "WHERE m.ctid = o.ctid;                                             "
                  );
         }else{

            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE2_MAST SET VXML_APP_DIR=:ldir, NUM_OF_PROMPTS=:lpromptCount, PARAM_COUNT=:lparamCount"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lpromptCount").setAsShort ()  = lPromptCount;
      lsUpVxmlCmd.Param ("lparamCount").setAsShort ()  = lParamCount;
      lsUpVxmlCmd.Param ("ldir").setAsString() = lUpdateDir;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      /*INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();

        if(lRowsAffected > 0)
        {
        T(gTrace, printf("%s: Status updated for Application Id: %ld\n",
        gProcessName, lObdCallFlow.appId););

        return DB_NO_ERR;
        }
        else
        {
        return DB_UPDATE_FAILURE_ERR;
        }*/

      while(lsUpVxmlCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "Updatetypemast()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchDtmfCallFlow 
// DESCRIPTION : Fetches the Call Flow request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchDtmfCallFlow(ObdCallFlow & lObdCallFlow)
{
   static SACommand   lsSelCmd;
   static SACommand   lsUpdateCmd;
   static BOOLEAN     lsCmdSet         = false;
   UINT32 lCount       = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID, QL_APP_ID, QL_APP_NAME, LANGUAGE_ID, WELCOME_PROMPT, NUM_OF_PROMPTS, REPROMPT_ATTEMPTS, INVALID_PROMPT, NOINPUT_PROMPT"
               " FROM OBD_QL_TYPE3_MAST WHERE STATUS = 0 LIMIT 1");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Execute();
      lCount=0;

      if (true == lsSelCmd.FetchNext())
      {
         lObdCallFlow.clientId  = lsSelCmd.Field("CLIENT_ID").asLong();
         lObdCallFlow.appId  = lsSelCmd.Field("QL_APP_ID").asLong();
         strcpy(lObdCallFlow.appName, lsSelCmd.Field("QL_APP_NAME").asString());
         lObdCallFlow.langId = lsSelCmd.Field("LANGUAGE_ID").asShort();
         strcpy(lObdCallFlow.welcomeprompt, lsSelCmd.Field("WELCOME_PROMPT").asString());
         lObdCallFlow.promptNum = lsSelCmd.Field("NUM_OF_PROMPTS").asLong();
         lObdCallFlow.repromptNum = lsSelCmd.Field("REPROMPT_ATTEMPTS").asLong();
         strcpy(lObdCallFlow.invprompt, lsSelCmd.Field("INVALID_PROMPT").asString());
         strcpy(lObdCallFlow.noninputprompt, lsSelCmd.Field("NOINPUT_PROMPT").asString());
         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"FetchDtmfCallFlow()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateDtmfCallFlow
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateDtmfCallFlow(ObdCallFlow & lObdCallFlow, INT16 lStatus)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {       
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  "WITH cte AS ("
                  "    SELECT * FROM OBD_QL_TYPE3_MAST"
                  "    WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid"
                  "    LIMIT 1"
                  ")"
                  " UPDATE OBD_QL_TYPE3_MAST"
                  " SET STATUS = :lstatus"
                  " WHERE (CLIENT_ID, QL_APP_ID) IN (SELECT CLIENT_ID, QL_APP_ID FROM cte)");

         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE3_MAST SET STATUS=:lstatus"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lstatus").setAsShort ()  = lStatus;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();

      while(lsUpVxmlCmd.FetchNext());

      if(lRowsAffected > 0)
      {
         T(gTrace, printf("%s: Status updated for Application Id: %d\n",
                  gProcessName, lObdCallFlow.appId););

         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "UpdateDtmfCallFlow()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdCallFlowDet 
// DESCRIPTION : Fetches the Call Flow request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchDtmfCallFlowDet(ObdCallFlow lObdCallFlow, ObdCallFlow lTempObdCallFlow[IVR_NO_OF_SCHEDULE_RECORDS], UINT32 & lRecCount)
{
   static SACommand   lsSelFlowCmd;
   static BOOLEAN     lsCmdFlowSet         = false;
   static BOOLEAN     lsCmdExeSet          = false;
   UINT32 lCount       = 0;
   // INT16  lRecordCnt   = 0;

   try
   {
      if (lsCmdFlowSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelFlowCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT SEQUENCE_NUM, PROMPT, DTMF, SHORT_CODE, KEYWORD, CONFIRMATION_PROMPT"
               " FROM OBD_QL_TYPE3_DETAILS  WHERE QL_APP_ID=:appid ORDER BY SEQUENCE_NUM ");
         lsSelFlowCmd.setCommandText (lSqlStr);
         lsCmdFlowSet = true;
      }

      lsSelFlowCmd.Param ("appid").setAsLong ()  = lObdCallFlow.appId;
      lsSelFlowCmd.Execute();

      lCount=0;
      while(true == lsSelFlowCmd.FetchNext ())
      {
         lTempObdCallFlow[lCount].seqnum     = lsSelFlowCmd.Field("SEQUENCE_NUM").asLong();
         strcpy(lTempObdCallFlow[lCount].dtmfprompt, lsSelFlowCmd.Field("PROMPT").asString());
         strcpy(lTempObdCallFlow[lCount].dtmf, lsSelFlowCmd.Field("DTMF").asString());
         strcpy(lTempObdCallFlow[lCount].shortcode, lsSelFlowCmd.Field("SHORT_CODE").asString());
         strcpy(lTempObdCallFlow[lCount].keyword, lsSelFlowCmd.Field("KEYWORD").asString());
         strcpy(lTempObdCallFlow[lCount].confermstring, lsSelFlowCmd.Field("CONFIRMATION_PROMPT").asString());
         lRecCount++;
         lCount++;
      }

      while(lsSelFlowCmd.FetchNext());

      if( lRecCount > 0)
         return DB_NO_ERR;
      else
         return DB_NO_RECORD_FOUND_ERR;

   }
   catch(SAException& e)
   {
      lsCmdFlowSet = false;
      lsCmdExeSet = false;
      return ErrorHandler(e,"FetchObdCallFlowDet()");
   }
}

//----------------------------------------------------------------------
// METHOD      : Updatenewtypemast
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::Updatenewtypemast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[])
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH cte AS ("
                  "  SELECT CLIENT_ID, QL_APP_ID FROM OBD_QL_TYPE3_MAST "
                  "  WHERE CLIENT_ID = :clid AND QL_APP_ID = :appid "
                  "  LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE3_MAST "
                  "SET VXML_APP_DIR = :ldir "
                  "WHERE (CLIENT_ID, QL_APP_ID) IN (SELECT CLIENT_ID, QL_APP_ID FROM cte)");

         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE3_MAST SET VXML_APP_DIR=:ldir "
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("ldir").setAsString() = lUpdateDir;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();
      /*INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();
        if(lRowsAffected > 0)
        {
        T(gTrace, printf("%s: Status updated for Application Id: %ld\n",
        gProcessName, lObdCallFlow.appId););
        return DB_NO_ERR;
        }
        else
        {
        return DB_UPDATE_FAILURE_ERR;
        }*/
      while(lsUpVxmlCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "Updatenewtypemast()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdType1Flow 
// DESCRIPTION : Fetches the Call Flow request
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchObdType1Flow(ObdCallFlow & lObdCallFlow)
{
   static SACommand   lsSelCmd;
   static SACommand   lsUpdateCmd;
   static BOOLEAN     lsCmdSet         = false;
   UINT32 lCount       = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT CLIENT_ID, QL_APP_ID, AUDIO_FILE, DTMF_ENABLED "
               " FROM OBD_QL_TYPE1 WHERE STATUS = 0 LIMIT 1");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Execute();
      lCount=0;

      if (true == lsSelCmd.FetchNext())
      {
         lObdCallFlow.clientId             = lsSelCmd.Field("CLIENT_ID").asLong();
         lObdCallFlow.appId                = lsSelCmd.Field("QL_APP_ID").asLong();
         strcpy(lObdCallFlow.audioFilePath , lsSelCmd.Field("AUDIO_FILE").asString());
         lObdCallFlow.dtmfEnabledFlag      = lsSelCmd.Field("DTMF_ENABLED").asShort();
         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"FetchObdType1Flow()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateObdType4
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateObdType4(ObdCallFlow & lObdCallFlow, INT16 lStatus)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         //    snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //
         //      " UPDATE OBD_QL_TYPE4 SET STATUS=:lstatus"
         //    " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH rows AS ("
                  "  SELECT ctid FROM OBD_QL_TYPE4 "
                  "  WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE4 SET STATUS=:lstatus "
                  "WHERE ctid IN (SELECT ctid FROM rows)");
         }
         else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE4 SET STATUS=:lstatus"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lstatus").setAsShort ()  = lStatus;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();


      if(lRowsAffected > 0)
      {
         T(gTrace, printf("%s: Status updated for Application Id: %d\n",
                  gProcessName, lObdCallFlow.appId););

         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "UpdateObdType4()");
   }
}

//----------------------------------------------------------------------
// METHOD      : FetchObdType4Flow
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchObdType4Flow(ObdCallFlow & lObdCallFlow,NObdTTSText & lNObdTTSText)
{
   static SACommand   lsSelCmd;
   static SACommand   lsUpdateCmd;
   static BOOLEAN     lsCmdSet         = false;
   static SACommand   lsTTSCmd;
   static BOOLEAN     lsTTSCmdSet         = false;
   TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   UINT32 lCount       = 0;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet         = false;
      lsTTSCmdSet      = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         /*         snprintf (lSqlStr, MAX_SQL_STR_LEN,
                    "SELECT CLIENT_ID, QL_APP_ID, message, DTMF_ENABLED,campid,retry_attempt "
                    " FROM OBD_QL_TYPE4 WHERE STATUS = 0 and retry_attempt<2 LIMIT 1");
                    */
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "SELECT q.CLIENT_ID, q.QL_APP_ID, q.message, "
               "q.DTMF_ENABLED, q.retry_attempt, "
               "cp.camp_id ,cm.available_quota "
               "FROM OBD_QL_TYPE4 q "
               "INNER JOIN OBD_CAMPAIGN_MAST cp "
               "ON cp.camp_appl_id = q.QL_APP_ID "
               "AND cp.client_id = q.CLIENT_ID "
               "AND cp.camp_type = 5 "
               "INNER JOIN OBD_CLIENT_MAST cm "
               "ON cm.client_id = q.CLIENT_ID "
               "WHERE q.STATUS = 0 "
               "AND q.retry_attempt < 2 "
               "AND cm.available_quota > 0 "
               "LIMIT 1");

         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Execute();
      lCount=0;


      if (true == lsSelCmd.FetchNext())
      {
         lObdCallFlow.clientId             = lsSelCmd.Field("CLIENT_ID").asLong();
         lObdCallFlow.appId                = lsSelCmd.Field("QL_APP_ID").asLong();
         strcpy(lObdCallFlow.message , lsSelCmd.Field("message").asString());
         lObdCallFlow.dtmfEnabledFlag      = lsSelCmd.Field("DTMF_ENABLED").asShort();
         lNObdTTSText.campId               = lsSelCmd.Field("CAMP_ID").asLong();
         lNObdTTSText.ttsRetryAttempt = lsSelCmd.Field("RETRY_ATTEMPT").asLong();
         lNObdTTSText.quota =  lsSelCmd.Field("AVAILABLE_QUOTA").asLong ();

         lNObdTTSText.clientId = lsSelCmd.Field("CLIENT_ID").asLong();
         lNObdTTSText.appId    = lsSelCmd.Field("QL_APP_ID").asLong();
         strcpy(lNObdTTSText.message, lsSelCmd.Field("message").asString());

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR:: Type4 Record Found CLIENT_ID:%ld, APP_ID:%ld, CAMP_ID:%ld, DTMF_ENABLED:%d",
               lObdCallFlow.clientId,
               lObdCallFlow.appId,
               lNObdTTSText.campId,
               lObdCallFlow.dtmfEnabledFlag);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         while(lsSelCmd.FetchNext());

         if(lsTTSCmdSet == false)
         {
            TEXT lSqlStr1[MAX_SQL_STR_LEN + 1] = "";
            lsTTSCmd.setConnection (&mConnection);

            snprintf(lSqlStr1, MAX_SQL_STR_LEN,
                  "SELECT vtm.voice_value, otvm.model_value "
                  "FROM obd_campaign_mast ocm "
                  "JOIN obd_model_voice_map mvm ON ocm.model_id = mvm.model_id AND ocm.voice_type_id = mvm.voice_type_id "
                  "JOIN obd_tts_voice_model otvm ON ocm.model_id = otvm.model_id "
                  "JOIN voice_type_mast vtm ON ocm.voice_type_id = vtm.voice_type_id "
                  "WHERE ocm.client_id = :i_client_id "
                  "AND ocm.camp_id = :i_camp_id");

            lsTTSCmd.setCommandText(lSqlStr1);

            // Set parameters

            lsTTSCmdSet = true;
         }

         lsTTSCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsTTSCmd.Param("i_client_id").setAsShort() = (short)lObdCallFlow.clientId;
         lsTTSCmd.Param("i_camp_id").setParamType(SA_dtShort);
         lsTTSCmd.Param("i_camp_id").setAsShort() = (short)lNObdTTSText.campId;

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR:: Executing Voice Model Fetch for CLIENT_ID:%ld, CAMPID:%ld",
               lObdCallFlow.clientId,
               lNObdTTSText.campId);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         lsTTSCmd.Execute();
         if (true == lsTTSCmd.FetchNext())
         {
            strncpy(lNObdTTSText.modelId, lsTTSCmd.Field("model_value").asString(), sizeof(lNObdTTSText.modelId) - 1);
            strncpy(lNObdTTSText.voiceId, lsTTSCmd.Field("voice_value").asString(), sizeof(lNObdTTSText.voiceId) - 1);
            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "DBMGR:: Voice Model Found MODEL_ID:%s, VOICE_ID:%s",
                  lNObdTTSText.modelId,
                  lNObdTTSText.voiceId);

            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(DBP08, lLogText);

            while(lsTTSCmd.FetchNext());

            return DB_NO_ERR;
         }
         else{

            snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "DBMGR:: No Voice Model Mapping Found for CLIENT_ID:%ld, CAMPID:%ld",
                  lObdCallFlow.clientId,
                  lNObdTTSText.campId);

            T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
            gLog.GenerateLog(DBP08, lLogText);

            return DB_NO_RECORD_FOUND_ERR;
         }

         return DB_NO_ERR;
      }
      else
      {


         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"FetchObdType4Flow()");
   }
}


//----------------------------------------------------------------------
// METHOD      : UpdateRetryAtmptObdType4
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateRetryAtmptObdType4(ObdCallFlow & lObdCallFlow, INT16 lStatus)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         //    snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //
         //      " UPDATE OBD_QL_TYPE4 SET retry_attempt=:lstatus"
         //    " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH rows AS ("
                  "  SELECT ctid FROM OBD_QL_TYPE4 "
                  "  WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE4 SET retry_attempt=:lstatus "
                  "WHERE ctid IN (SELECT ctid FROM rows)");
         }
         else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE4 SET retry_attempt=:lstatus"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lstatus").setAsShort ()  = lStatus;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();


      if(lRowsAffected > 0)
      {
         T(gTrace, printf("%s:Retry updated for Application Id: %d\n",
                  gProcessName, lObdCallFlow.appId););

         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "UpdateRetryAtmptObdType4()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateObdType1
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateObdType1(ObdCallFlow & lObdCallFlow, INT16 lStatus)
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         //    snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //      
         //      " UPDATE OBD_QL_TYPE1 SET STATUS=:lstatus"
         //    " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH rows AS ("
                  "  SELECT ctid FROM OBD_QL_TYPE1 "
                  "  WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE1 SET STATUS=:lstatus "
                  "WHERE ctid IN (SELECT ctid FROM rows)");
         }
         else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE1 SET STATUS=:lstatus"
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("lstatus").setAsShort ()  = lStatus;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();

      INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();

      while(lsUpVxmlCmd.FetchNext());

      if(lRowsAffected > 0)
      {
         T(gTrace, printf("%s: Status updated for Application Id: %d\n",
                  gProcessName, lObdCallFlow.appId););

         return DB_NO_ERR;
      }
      else
      {
         return DB_UPDATE_FAILURE_ERR;
      }
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "UpdateObdType1()");
   }
}

//----------------------------------------------------------------------
// METHOD      : Updatetype4mast
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//-----------------------------------------------------------------------

DbErrorCodes ObdDbManager::Updatetype4mast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[])
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH rows AS ("
                  "  SELECT ctid FROM OBD_QL_TYPE4 "
                  "  WHERE CLIENT_ID = :clid AND QL_APP_ID = :appid "
                  "  LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE4 SET VXML_APP_DIR = :ldir "
                  "WHERE ctid IN (SELECT ctid FROM rows)");
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE4 SET VXML_APP_DIR=:ldir "
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("ldir").setAsString() = lUpdateDir;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();

      while(lsUpVxmlCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "Updatetype4mast()");
   }
}


//----------------------------------------------------------------------
// METHOD      : Updatetype1mast
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::Updatetype1mast(ObdCallFlow & lObdCallFlow, TEXT lUpdateDir[])
{
   static SACommand   lsUpVxmlCmd;
   static BOOLEAN     lsUpVxmlCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpVxmlCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpVxmlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpVxmlCmd.setConnection (&mConnection);
         //       snprintf (lSqlStr, MAX_SQL_STR_LEN,
         //           " UPDATE OBD_QL_TYPE1 SET VXML_APP_DIR=:ldir "
         //         " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         if (mDbClient == SA_PostgreSQL_Client) {
            snprintf(lSqlStr, MAX_SQL_STR_LEN,
                  "WITH rows AS ("
                  "  SELECT ctid FROM OBD_QL_TYPE1 "
                  "  WHERE CLIENT_ID = :clid AND QL_APP_ID = :appid "
                  "  LIMIT 1"
                  ") "
                  "UPDATE OBD_QL_TYPE1 SET VXML_APP_DIR = :ldir "
                  "WHERE ctid IN (SELECT ctid FROM rows)");
         }else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " UPDATE OBD_QL_TYPE1 SET VXML_APP_DIR=:ldir "
                  " WHERE CLIENT_ID=:clid AND QL_APP_ID=:appid LIMIT 1" );
         }
         lsUpVxmlCmd.setCommandText (lSqlStr);
         lsUpVxmlCmdSet = true;
      }

      lsUpVxmlCmd.Param ("ldir").setAsString() = lUpdateDir;
      lsUpVxmlCmd.Param ("clid").setAsLong () = lObdCallFlow.clientId;
      lsUpVxmlCmd.Param ("appid").setAsLong () = lObdCallFlow.appId;
      lsUpVxmlCmd.Execute ();
      //mConnection.Commit();
      /* INT16 lRowsAffected = lsUpVxmlCmd.RowsAffected();
         if(lRowsAffected > 0)
         {
         T(gTrace, printf("%s: Status updated for Application Id: %ld\n",
         gProcessName, lObdCallFlow.appId););
         return DB_NO_ERR;
         }
         else
         {
         return DB_UPDATE_FAILURE_ERR;
         }*/

      while(lsUpVxmlCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpVxmlCmdSet = false;
      return ErrorHandler(e, "Updatetype1mast()");
   }
}

//-------------------------------------------------------------
// METHOD      : GetClientShcDetails
// DESCRIPTION :
// PARAMETER   :
// RETURN      :
//-------------------------------------------------------------
DbErrorCodes ObdDbManager::GetClientSchDetails(UINT32 ScheduleId, UINT32& ClientId, UINT32& CampId)
{
   static BOOLEAN     lsCmdSet  = false;
   static SACommand   lsSelCmd;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet  = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf ( lSqlStr, MAX_SQL_STR_LEN,
               "SELECT a.CAMP_ID, b.CLIENT_ID FROM OBD_SCHEDULE a,OBD_CAMPAIGN_MAST b "
               " WHERE a.SCHEDULE_ID =:sch_id  AND a.CAMP_ID = b.CAMP_ID ;");
         lsSelCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Param("sch_id").setAsLong()  = ScheduleId;

      lsSelCmd.Execute ();

      if (true == lsSelCmd.FetchNext())
      {

         ClientId   = lsSelCmd.Field("CLIENT_ID").asLong();
         CampId     = lsSelCmd.Field("CAMP_ID").asLong();

         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e,"GetClientSchDetails()");
   }
}

//----------------------------------------------------------------------
// METHOD      : GetInPrgDet
// DESCRIPTION : 
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::GetInPrgDet(UINT32& ClientId, UINT32& CampId, INT32& Count)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsSelCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsSelCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " SELECT COUNT(*) AS CNT FROM OBD_SCHEDULE"
               " WHERE CAMP_ID=:cmpid AND SCHEDULE_STATUS = :st"
               );

         lsSelCmd.setCommandText (lSqlStr);
         lsSelCmdSet = true;
      }

      lsSelCmd.Param ("cmpid").setAsLong () = CampId;
      //lsSelCmd.Param ("cid").setAsLong ()   = ClientId;
      lsSelCmd.Param ("st").setAsLong ()    = IVR_IN_PROCESS;
      lsSelCmd.Execute ();

      if (true == lsSelCmd.FetchNext ())
      {
         Count = lsSelCmd.Field ("CNT").asLong ();
         while(lsSelCmd.FetchNext());
         return DB_NO_ERR;
      }
      Count = 0;
      return DB_NO_RECORD_FOUND_ERR;
   }
   catch(SAException& e)
   {
      lsSelCmdSet = false;
      return ErrorHandler(e, "GetInPrgDet()");
   }
}

//----------------------------------------------------------------------
// METHOD      : UpdateDlStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateDlStatus(UINT32& CampId,int status)
{
   static SACommand   lsUpDlCampCmd;
   static SACommand   lsUpInPrgCmd;
   static BOOLEAN     lsUpDlCmdSet   = false;
   static BOOLEAN     lsUpInPrgSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpDlCmdSet = false;
      return lDbErr;
   }

   try
   {
      if (lsUpDlCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpDlCampCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " UPDATE OBD_DL_MAST SET DL_STATUS= :st"
               " WHERE DL_ID = (SELECT LIST_ID FROM OBD_CAMPAIGN_MAST WHERE CAMP_ID=:cmid)" );

         lsUpDlCampCmd.setCommandText (lSqlStr);
         lsUpDlCmdSet = true;
      }

      lsUpDlCampCmd.Param ("st").setAsLong ()   = status;
      lsUpDlCampCmd.Param ("cmid").setAsLong () = CampId;

      lsUpDlCampCmd.Execute ();

      while(lsUpDlCampCmd.FetchNext());

      if (lsUpInPrgSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpInPrgCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " UPDATE OBD_CLIENT_MAST SET IN_PROGRESS = IN_PROGRESS - 1"
               " WHERE CLIENT_ID = (SELECT CLIENT_ID FROM OBD_CAMPAIGN_MAST WHERE CAMP_ID = :cmpid)" );

         lsUpInPrgCmd.setCommandText (lSqlStr);
         lsUpInPrgSet = true;
      }

      lsUpInPrgCmd.Param ("cmpid").setAsLong () = CampId;

      lsUpInPrgCmd.Execute ();

      while(lsUpInPrgCmd.FetchNext());

      return DB_NO_ERR;

   }
   catch(SAException& e)
   {
      lsUpDlCmdSet = false;
      lsUpInPrgSet = false;
      return ErrorHandler(e, "UpdateDlStatus()");
   }
}
//----------------------------------------------------------------------
// METHOD      : UpdateCampaignStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateCampaignStatus(INT32& AppId,EnumObdCampStatus& status,INT32& Type)
{
 TEXT   lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   static SACommand   lsUpCampCmd;
   static BOOLEAN     lsUpCampCmdSet = false;
   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCampCmdSet   = false;
      return lDbErr;
   }
   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "DBMGR::UpdateCampaignStatus() Called | APP_ID:%ld | STATUS:%d | TYPE:%ld",
         AppId, status, Type);

   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP08, lLogText);
   try
   {
      if (lsUpCampCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCampCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               " UPDATE OBD_CAMPAIGN_MAST SET CAMP_STATUS=:cst"
               " WHERE CAMP_APPL_ID = :caid AND CAMP_TYPE = :type AND CAMP_STATUS = -1" );

         lsUpCampCmd.setCommandText (lSqlStr);
         lsUpCampCmdSet = true;
      }

      lsUpCampCmd.Param ("caid").setAsLong () = AppId;
      lsUpCampCmd.Param ("cst").setAsShort() =  status;
      lsUpCampCmd.Param ("type").setAsLong () = Type;

      lsUpCampCmd.Execute();

      INT16 lRows = lsUpCampCmd.RowsAffected();
      while(lsUpCampCmd.FetchNext());
      
      if(lRows > 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR::UpdateCampaignStatus() SUCCESS | APP_ID:%ld | NewStatus:%d | Rows:%ld",
               AppId, status, lRows);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         return DB_NO_ERR;
      }
      else
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR::UpdateCampaignStatus() NO ROW UPDATED | APP_ID:%ld | STATUS:%d",
               AppId, status);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         return DB_UPDATE_FAILURE_ERR;
      }   
      
   }
   catch(SAException& e)
   {
       snprintf(lLogText, MAX_LOG_TEXT_LEN,
            "DBMGR::UpdateCampaignStatus() EXCEPTION | APP_ID:%ld",
            AppId);

      gLog.GenerateLog(DBP08, lLogText);

      lsUpCampCmdSet = false;
      return ErrorHandler(e, "UpdateCampaignStatus()");
   }
}
//----------------------------------------------------------------------
// METHOD      : UpdateCampStatusType
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::UpdateCampStatusType(EnumObdCampStatus& status,INT32& Type,TEXT tblname[])
{
   static SACommand   lsUpCamp2Cmd;
   static SACommand   lsUpCamp3Cmd;
   static BOOLEAN     lsUpCampCmdSet = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsUpCampCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsUpCampCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsUpCamp2Cmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "UPDATE OBD_CAMPAIGN_MAST SET CAMP_STATUS =:cst "
               "WHERE CAMP_APPL_ID IN (SELECT QL_APP_ID FROM OBD_QL_TYPE2_MAST WHERE STATUS = 2) "
               "AND CAMP_TYPE =:type AND CAMP_STATUS = -1");

         lsUpCamp2Cmd.setCommandText (lSqlStr);

         lsUpCamp3Cmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               "UPDATE OBD_CAMPAIGN_MAST SET CAMP_STATUS =:cst "
               "WHERE CAMP_APPL_ID IN (SELECT QL_APP_ID FROM OBD_QL_TYPE3_MAST WHERE STATUS = 2) "
               "AND CAMP_TYPE =:type AND CAMP_STATUS = -1");

         lsUpCamp3Cmd.setCommandText (lSqlStr);
         lsUpCampCmdSet = true;
      }

      if(strcmp(tblname, "OBD_QL_TYPE2_MAST") == 0)
      {
         lsUpCamp2Cmd.Param ("cst").setAsShort() = status;
         lsUpCamp2Cmd.Param ("type").setAsLong () = Type;

         lsUpCamp2Cmd.Execute ();

         while(lsUpCamp2Cmd.FetchNext());
      }
      else
      {
         lsUpCamp3Cmd.Param ("cst").setAsShort() = status;
         lsUpCamp3Cmd.Param ("type").setAsLong () = Type;

         lsUpCamp3Cmd.Execute ();

         while(lsUpCamp3Cmd.FetchNext());
      }
      return DB_NO_ERR;

      /*INT16 lRowsAffected = lsUpCampCmd.RowsAffected();
        if(lRowsAffected > 0)
        {
        T(gTrace, printf("%s: Campaign Status update successful\n",
        gProcessName););

        return DB_NO_ERR;
        }
        else
        {
        return DB_UPDATE_FAILURE_ERR;
        }*/
      //  return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsUpCampCmdSet = false;
      return ErrorHandler(e, "UpdateCampStatusType()");
   }
}

//----------------------------------------------------------------------
// METHOD      : GetClientAlertDet
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::GetClientAlertDet(ObdClientAlertInfo &lObdClientAlertInfo)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsSelCmdSet     = false;
   static BOOLEAN     lsSelCmdExeQSet = true;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet   = false;
      lsSelCmdExeQSet = true;
      return lDbErr;
   }

   try
   {
      if(lsSelCmdExeQSet == true)
      {
         if (lsSelCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

            lsSelCmd.setConnection (&mConnection);
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " SELECT CLIENT_ID, EMAIL_ID, PHONE_NUM, ALERT_EVENTS, ALERT_MODE "
                  " FROM OBD_CLIENT_MAST WHERE CLIENT_STATUS IN (0,4)" );

            lsSelCmd.setCommandText (lSqlStr);
            lsSelCmdSet = true;
         }

         lsSelCmd.Execute ();
         lsSelCmdExeQSet = false;
      }

      if (true == lsSelCmd.FetchNext ())
      {
         lObdClientAlertInfo.clientId          =  lsSelCmd.Field("CLIENT_ID").asLong ();
         strcpy(lObdClientAlertInfo.email      , lsSelCmd.Field("EMAIL_ID").asString());
         strcpy(lObdClientAlertInfo.alertNum   , lsSelCmd.Field("PHONE_NUM").asString());
         strcpy(lObdClientAlertInfo.alertEvents, lsSelCmd.Field("ALERT_EVENTS").asString());
         lObdClientAlertInfo.alertMode         = (EnumObdAlertMode) lsSelCmd.Field("ALERT_MODE").asShort();
         return DB_NO_ERR;
      }
      else
      {
         lsSelCmdExeQSet = true;
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsSelCmdSet = false;
      lsSelCmdExeQSet = true;
      return ErrorHandler(e,"GetClientAlertDet(()");
   }
}


//----------------------------------------------------------------------
// METHOD      : GetAlertSmsDet
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::GetSmsAlertDet(ObdSmsAlertInfo &lObdSmsAlertInfo)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsSelCmdSet   = false;
   static BOOLEAN     lsSelCmdExeQSet = true;



   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet   = false;
      return lDbErr;
   }
   try
   {
      if(lsSelCmdExeQSet == true)
      {
         if (lsSelCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

            lsSelCmd.setConnection (&mConnection);
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " SELECT EVENT_NO, SMS_DCS, SMS_OA, SMS_OT, SMS_NP, SMS_MSG, ALERT_SUPER, ALERT_ADMIN"
                  " FROM ALERT_SMS_DETAILS ");

            lsSelCmd.setCommandText (lSqlStr);
            lsSelCmdSet = true;
         }
         lsSelCmd.Execute ();   
         lsSelCmdExeQSet = false;
      }

      if (true == lsSelCmd.FetchNext ())
      {
         lObdSmsAlertInfo.eventNum        = (EnumObdAlertEvt)lsSelCmd.Field("EVENT_NO").asLong();
         lObdSmsAlertInfo.smsDcs          = lsSelCmd.Field("SMS_DCS").asLong();
         lObdSmsAlertInfo.smsOT           = (addressType)lsSelCmd.Field("SMS_OT").asLong();
         lObdSmsAlertInfo.smsNP           = (numberingPlan)lsSelCmd.Field("SMS_NP").asLong();
         lObdSmsAlertInfo.alertSuper      = lsSelCmd.Field("ALERT_SUPER").asLong();
         lObdSmsAlertInfo.alertAdmin      = lsSelCmd.Field("ALERT_ADMIN").asLong();

         strcpy(lObdSmsAlertInfo.origAddr, lsSelCmd.Field("SMS_OA").asString());
         //strcpy(lObdSmsAlertInfo.smsMsg, lsSelCmd.Field("SMS_MSG").asString());

         UINT16 lBinaryLength = lsSelCmd.Field("SMS_MSG").asBytes().GetBinaryLength();
         memcpy(lObdSmsAlertInfo.smsMsg, lsSelCmd.Field("SMS_MSG").asBytes(), lBinaryLength);

         return DB_NO_ERR;
      }
      else
      {
         lsSelCmdExeQSet = true;
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsSelCmdSet = false;
      lsSelCmdExeQSet = true;
      return ErrorHandler(e,"GetAlertSmsDet()");
   }
}


//----------------------------------------------------------------------
// METHOD      : InsertAlertMsgToGGIFrmtr
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::InsertAlertMsgToGgiFrmtr( GgiGenMsg &lGgiGenMsg, TEXT dbname[] )
{
   static SACommand   lsCmd;
   static BOOLEAN     lsCmdSet   = false;
   struct tm          *lCurrentTime;
   time_t             lSeconds;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN,
               " INSERT INTO %s.GGI_GENERIC_MESSAGE "
               " (EVENT_NO, GEN_DATA, GEN_DATA_INDEX, ORIG_ADDR, ORIG_ADDTYPE, ORIG_NUMPLAN, DEST_ADDR, DEST_NUMPLAN, "
               "  DEST_ADDTYPE, LANGUAGE_ID, APP_ID, SCHD_DEL_TIME, REQ_ENTITY, INSTANCE_ID) "
               " VALUES " 
               " (:eventno, :gendata, :gendataindex, :origaddr, :origaddtype, :orignumplan, :destaddr, :destnumplan, "
               " :destaddtype, :languageid, :appid, :schddeltime, :reqentity, :instanceid) ", dbname);

         lSeconds     = time(NULL);
         lCurrentTime = localtime( &lSeconds );
         lsCmd.setCommandText (lSqlStr);
         lsCmdSet = true;
      }
      lsCmd.Param("eventno").setAsShort()          = lGgiGenMsg.eventNum;
      lsCmd.Param("gendata").setAsString()         = lGgiGenMsg.genData;
      lsCmd.Param("gendataindex").setAsString()    = lGgiGenMsg.genDataLen;  
      lsCmd.Param("origaddr").setAsString()        = lGgiGenMsg.origAddress.addrValue;
      lsCmd.Param("origaddtype").setAsShort()      = lGgiGenMsg.origAddress.addrType;
      lsCmd.Param("orignumplan").setAsShort()      = lGgiGenMsg.origAddress.numPlan; 
      lsCmd.Param("destaddr").setAsString()        = lGgiGenMsg.destAddress.addrValue;
      lsCmd.Param("destnumplan").setAsShort()      = lGgiGenMsg.destAddress.numPlan;
      lsCmd.Param("destaddtype").setAsShort()      = lGgiGenMsg.destAddress.addrType;
      lsCmd.Param("languageid").setAsShort()       = lGgiGenMsg.languageId;
      lsCmd.Param("appid").setAsLong()             = lGgiGenMsg.appId;
      lsCmd.Param("schddeltime").setAsDateTime()  = SADateTime(*lCurrentTime);
      lsCmd.Param("reqentity").setAsShort()        = lGgiGenMsg.interfaceId;
      lsCmd.Param("instanceid").setAsShort()       = lGgiGenMsg.instanceId;

      lsCmd.Execute();
      mConnection.Commit();

      while(lsCmd.FetchNext());

      return DB_NO_ERR;
   }
   catch(SAException& e)
   {
      lsCmdSet = false;
      return ErrorHandler(e, "InsertAlertMsgToGgiFrmtr()");
   }

}

//----------------------------------------------------------------------
// METHOD      : FetchCampDet 
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchCampDet(UINT32& CampId, CampDet& rCampDet, BOOLEAN OnlyInPrgFetch) 
{
   static SACommand   lsSelCmd;
   static SACommand   lsSelInPrgCmd;
   static BOOLEAN     lsSelCmdSet        = false;
   static BOOLEAN     lsSelInPrgCmdSet   = false;
   TEXT               lAlrtEvt[100]      = "";
   TEXT               lAlrtFlg[20]       = "";

   memset(&rCampDet, 0, sizeof(CampDet));
   memset(lAlrtEvt, '\0', sizeof(lAlrtEvt));

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet        = false;
      lsSelInPrgCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsSelInPrgCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelInPrgCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " SELECT CALLS_IN_PROGRESS AS CNT FROM OBD_CAMPAIGN_MAST WHERE CAMP_ID = :cmId ");
         /*               " SELECT COUNT(*) AS CNT FROM OBD_SCHEDULE A, "
                          " OBD_CAMPAIGN_MAST B, OBD_CLIENT_MAST C"
                          " WHERE A.CAMP_ID = B.CAMP_ID AND C.CLIENT_ID = B.CLIENT_ID AND B.CAMP_ID = :cmId "
                          " AND A.SCHEDULE_STATUS = :InPrgSt");
                          */
         lsSelInPrgCmd.setCommandText (lSqlStr);
         lsSelInPrgCmdSet = true;
      }

      lsSelInPrgCmd.Param ("cmId").setAsLong ()     = CampId;
      //lsSelInPrgCmd.Param ("InPrgSt").setAsShort () = IVR_IN_PROCESS;
      lsSelInPrgCmd.Execute ();

      if(lsSelInPrgCmd.FetchNext())
         rCampDet.inPrgCount = lsSelInPrgCmd.Field ("CNT").asLong ();
      else
         rCampDet.inPrgCount = 0;

      while(lsSelInPrgCmd.FetchNext())

         printf(" \n");
      if(OnlyInPrgFetch)
         return DB_NO_ERR;

      if (lsSelCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection (&mConnection);
         snprintf (lSqlStr, MAX_SQL_STR_LEN, 
               " SELECT B.CALL_LIMIT AS CAMP_CALL_LIMIT,"
               " C.CALL_LIMIT AS CLI_CALL_LIMIT, B.CAMP_ID, C.CLIENT_ID, "
               " B.LIST_REC_COUNT, B.DIALLED_COUNT, B.SUCCESS_COUNT, B.FAILURE_COUNT, "
               " C.ALERT_MODE,C.ALLOCATED_QUOTA, C.EXPIRY_DATE, C.AVAILABLE_QUOTA, "
               " B.CAMP_QUOTA, B.END_TIME, B.CAMP_NAME, C.CLIENT_NAME, B.CAMP_STATUS, "
               " B.ALERT_EVENTS AS CAMP_AEVENT, C.ALERT_EVENTS AS CLIENT_AEVENT, C.ALERT_FLAG, "
               " B.USED_QUOTA, B.CAMP_TYPE, B.CAMP_APPL_ID, B.ALERT_FLAG AS CAMP_ALERT_FLAG "
               " FROM OBD_CAMPAIGN_MAST B, OBD_CLIENT_MAST C"
               " WHERE C.CLIENT_ID = B.CLIENT_ID AND B.CAMP_ID = :cmpId ");

         lsSelCmd.setCommandText (lSqlStr);
         lsSelCmdSet = true;
      }
      printf(" \n");

      lsSelCmd.Param ("cmpId").setAsLong ()    = CampId;
      lsSelCmd.Execute ();

      if(lsSelCmd.FetchNext())
      {
         rCampDet.applType          = lsSelCmd.Field ("CAMP_TYPE").asShort ();
         rCampDet.applId            = lsSelCmd.Field ("CAMP_APPL_ID").asLong ();
         rCampDet.campCallLimit     = lsSelCmd.Field ("CAMP_CALL_LIMIT").asLong ();
         rCampDet.clientCallLimit   = lsSelCmd.Field ("CLI_CALL_LIMIT").asLong ();
         rCampDet.clientId          = lsSelCmd.Field ("CLIENT_ID").asLong ();
         rCampDet.campStatus        = (EnumObdCampStatus)lsSelCmd.Field ("CAMP_STATUS").asLong ();
         rCampDet.ListRecCount      = lsSelCmd.Field ("LIST_REC_COUNT").asLong ();
         rCampDet.dialledCount      = lsSelCmd.Field ("DIALLED_COUNT").asLong ();
         rCampDet.successCount      = lsSelCmd.Field ("SUCCESS_COUNT").asLong ();
         rCampDet.failCount         = lsSelCmd.Field ("FAILURE_COUNT").asLong ();
         rCampDet.cliAllocQuota     = lsSelCmd.Field ("ALLOCATED_QUOTA").asLong ();
         rCampDet.cliAvQuota        = lsSelCmd.Field ("AVAILABLE_QUOTA").asLong ();
         rCampDet.campQuota         = lsSelCmd.Field ("CAMP_QUOTA").asLong ();
         rCampDet.expiryDate        = lsSelCmd.Field ("EXPIRY_DATE").asDateTime ();
         rCampDet.campEndTime       = lsSelCmd.Field ("END_TIME").asDateTime ();
         strcpy(rCampDet.campName   , lsSelCmd.Field ("CAMP_NAME").asString ());
         strcpy(rCampDet.clientName , lsSelCmd.Field ("CLIENT_NAME").asString ());
         rCampDet.alertMode         = (EnumObdAlertMode) lsSelCmd.Field ("ALERT_MODE").asShort();
         strcpy(lAlrtEvt            , lsSelCmd.Field ("CAMP_AEVENT").asString ());
         rCampDet.campAlertEvt[0] = '0';
         strncpy(&rCampDet.campAlertEvt[1], &lAlrtEvt[1], 99);
         memset(lAlrtEvt, '\0', sizeof(lAlrtEvt));
         strcpy(lAlrtEvt            , lsSelCmd.Field ("CLIENT_AEVENT").asString ());
         rCampDet.clientAlertEvt[0] = '0';
         strncpy(&rCampDet.clientAlertEvt[1], &lAlrtEvt[1], 99);

         strcpy(lAlrtFlg            , lsSelCmd.Field ("ALERT_FLAG").asString ());
         rCampDet.clientAlertFlg[0] = '0';
         strncpy(&rCampDet.clientAlertFlg[1], &lAlrtFlg[1], 19);

         memset(lAlrtFlg, '\0', sizeof(lAlrtFlg));
         strcpy(lAlrtFlg            , lsSelCmd.Field ("CAMP_ALERT_FLAG").asString ());
         rCampDet.campAlertFlg[0] = '0';
         strncpy(&rCampDet.campAlertFlg[1], &lAlrtFlg[1], 19);
         rCampDet.campUsedQuota     = lsSelCmd.Field ("USED_QUOTA").asLong ();
         rCampDet.campId = CampId;

         while(lsSelCmd.FetchNext());
         return DB_NO_ERR;
      }
      else
      {
         while(lsSelCmd.FetchNext());
         return DB_NO_RECORD_FOUND_ERR;
      }

   }
   catch(SAException& e)
   {
      lsSelCmdSet      = false;
      lsSelInPrgCmdSet = false;
      return ErrorHandler(e, "FetchCampDet()");
   }
}



//----------------------------------------------------------------------
// METHOD      : FetchNAInPrgReq 
// DESCRIPTION : 
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::FetchNAInPrgReq(UINT32& CampId, INT32& Count, INT16& Attempt, struct tm& EndTime)
{
   static SACommand   lsSelInPrgCmd;
   static BOOLEAN     lsSelInPrgCmdSet   = false;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelInPrgCmdSet   = false;
      return lDbErr;
   }

   try
   {
      if (lsSelInPrgCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelInPrgCmd.setConnection (&mConnection);
         /*        snprintf (lSqlStr, MAX_SQL_STR_LEN,
                   "SELECT COUNT(*) AS CNT, END_TIME,CALL_ATTEMPTS FROM OBD_SCHEDULE"
                   " WHERE SCHEDULE_STATUS = 0 AND CAMP_ID = :cmpid AND START_TIME <= SYSDATE() "  // AND DIAL_NUMBER IN "
         //" (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =1)"
         " GROUP BY END_TIME ORDER BY CALL_ATTEMPTS,END_TIME ASC LIMIT 1");
         */
         if (mDbClient == SA_PostgreSQL_Client) {
         snprintf(lSqlStr, MAX_SQL_STR_LEN,
               "SELECT COUNT(*) AS CNT, END_TIME, CALL_ATTEMPTS "
               "FROM OBD_SCHEDULE "
               "WHERE SCHEDULE_STATUS = 0 AND CAMP_ID = :cmpid AND START_TIME <= CURRENT_TIMESTAMP "
               "GROUP BY END_TIME, CALL_ATTEMPTS "
               "ORDER BY CALL_ATTEMPTS, END_TIME ASC LIMIT 1");
         }
         else{
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
         "SELECT COUNT(*) AS CNT, END_TIME,CALL_ATTEMPTS FROM OBD_SCHEDULE"
         " WHERE SCHEDULE_STATUS = 0 AND CAMP_ID = :cmpid AND START_TIME <= SYSDATE() "  // AND DIAL_NUMBER IN "
         //" (SELECT DIAL_NUMBER FROM OBD_SCHEDULE WHERE SCHEDULE_STATUS =1)"
         " GROUP BY END_TIME ORDER BY CALL_ATTEMPTS,END_TIME ASC LIMIT 1");
         }
         lsSelInPrgCmd.setCommandText (lSqlStr);
         lsSelInPrgCmdSet = true;
      }

      lsSelInPrgCmd.Param ("cmpid").setAsLong ()     = CampId;
      lsSelInPrgCmd.Execute ();

      if(lsSelInPrgCmd.FetchNext())
      {
         Count   = lsSelInPrgCmd.Field ("CNT").asLong ();
         Attempt = lsSelInPrgCmd.Field ("CALL_ATTEMPTS").asLong ();
         EndTime = lsSelInPrgCmd.Field ("END_TIME").asDateTime ();
         /*struct tm lEndTime = lsSelInPrgCmd.Field ("END_TIME").asDateTime ();
           EndTime = &lEndTime;*/

         while(lsSelInPrgCmd.FetchNext());
         return DB_NO_ERR;
      }
      else
      {
         while(lsSelInPrgCmd.FetchNext());
         return DB_NO_RECORD_FOUND_ERR;
      }

   }
   catch(SAException& e)
   {
      lsSelInPrgCmdSet = false;
      return ErrorHandler(e, "FetchNAInPrgReq()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdTTSAPIDetFetch
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes -
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdTTSAPIDetFetch(ObdTTSText &lObdTTSText)
{
   static SACommand lsCmd;
   BOOLEAN lsCmdSet = false;
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }
   try
   {
      if(!lsCmdSet)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
         lsCmd.setConnection(&mConnection);
         snprintf(lSqlStr, MAX_SQL_STR_LEN,
               "SELECT vtm.voice_value, otvm.model_value "
               "FROM obd_campaign_mast ocm "
               "JOIN obd_model_voice_map mvm ON ocm.model_id = mvm.model_id AND ocm.voice_type_id = mvm.voice_type_id "
               "JOIN obd_tts_voice_model otvm ON ocm.model_id = otvm.model_id "
               "JOIN voice_type_mast vtm ON ocm.voice_type_id = vtm.voice_type_id "
               "WHERE ocm.client_id = :i_client_id "
               "AND ocm.camp_id = :i_camp_id");

         lsCmd.setCommandText(lSqlStr);

         // Set parameters
         lsCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsCmd.Param("i_client_id").setAsShort() = (short)lObdTTSText.clientId;  
         lsCmd.Param("i_camp_id").setParamType(SA_dtShort);
         lsCmd.Param("i_camp_id").setAsShort() = (short)lObdTTSText.campId;      

         lsCmdSet = true;
      }

      lsCmd.Execute();
      if (lsCmd.FetchNext())
      {
         
         strncpy(lObdTTSText.modelId, lsCmd.Field("model_value").asString(), sizeof(lObdTTSText.modelId) - 1);
         strncpy(lObdTTSText.voiceId, lsCmd.Field("voice_value").asString(), sizeof(lObdTTSText.voiceId) - 1);
         return DB_NO_ERR;
      }
      else{
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException &e)
   {
      lsCmdSet = false;

      return ErrorHandler(e, "ObdTTSAPIDetFetch()");
   }
}




//----------------------------------------------------------------------
// METHOD      : ObdShdTTSParamFetch
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes -
//----------------------------------------------------------------------

DbErrorCodes ObdDbManager::ObdShdTTSParamFetch(ObdCampaign &rCampaign, ObdTTSText &lObdTTSText)
{
   static SACommand lsSelCmd;
   BOOLEAN lsSelCmdSet = false;
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes lDbErr = CheckDBStatus();
   static SACommand lsCmd;
   BOOLEAN lsCmdSet = false;

   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet = false;
      lsCmdSet = false;
      return lDbErr;
   }

   try
   {


      if(!lsCmdSet)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
         lsCmd.setConnection(&mConnection);
         snprintf(lSqlStr, MAX_SQL_STR_LEN,
               "SELECT COUNT(*) AS schedule_count "
               "FROM obd_schedule "
               "WHERE camp_id = :i_campid "
               );

         lsCmd.setCommandText(lSqlStr);
         lsCmd.Param("i_campid").setParamType(SA_dtShort);
         lsCmd.Param("i_campid").setAsShort() = (short)lObdTTSText.campId;
         lsCmdSet =true;
      }
      lsCmd.Execute();

      if (lsCmd.FetchNext())
      {
         lObdTTSText.count = lsCmd.Field("schedule_count").asLong();
      }
      else
      {
         lObdTTSText.count = 0; // no records found
      }
      if (!lsSelCmdSet)
      {
         TEXT lSqlStr1[MAX_SQL_STR_LEN + 1] = "";
         lsSelCmd.setConnection(&mConnection);

         /*     snprintf(lSqlStr1, MAX_SQL_STR_LEN,
                "SELECT schedule_id, param_6, camp_id, dial_number "
                "FROM obd_schedule "
                "WHERE camp_id = :i_campid "
                "AND tts_enabled = 0 AND schedule_id> :i_last_schedule_id "
                "ORDER BY schedule_id ASC "
                "LIMIT 1");

                lsSelCmd.setCommandText(lSqlStr1);
                lsSelCmd.Param("i_campid").setParamType(SA_dtShort);
                lsSelCmd.Param("i_campid").setAsShort() = (short)lObdTTSText.campId;
                lsSelCmd.Param("i_last_schedule_id").setParamType(SA_dtShort);
                lsSelCmd.Param("i_last_schedule_id").setAsShort() = (short)lObdTTSText.scheduleId;
                */
         snprintf(lSqlStr1, MAX_SQL_STR_LEN,
               "UPDATE obd_schedule "
             "SET tts_enabled = 1 "           // 
             "WHERE schedule_id = ("
             "    SELECT schedule_id "
             "    FROM obd_schedule "
             "    WHERE camp_id = :i_campid AND tts_enabled = 0 AND tts_retry_enabled <= 2 "
             "    ORDER BY schedule_id ASC "
             "    LIMIT 1"
             ") "
             "RETURNING schedule_id, param_6, camp_id, dial_number,tts_retry_enabled");

    lsSelCmd.setCommandText(lSqlStr1);
    lsSelCmd.Param("i_campid").setParamType(SA_dtShort);
    lsSelCmd.Param("i_campid").setAsShort() = (short)lObdTTSText.campId;
          
          lsSelCmdSet = true;
       }

       // --- Log the query and parameters before execution ---
       snprintf(lLogText, MAX_LOG_TEXT_LEN,
             "THRD:: Executing TTS Fetch Query for CAMPID:%d, LAST_SCHEDULE_ID:%d",
             lObdTTSText.campId, lObdTTSText.scheduleId);
       T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
       gLog.GenerateLog(DBP08, lLogText);

       lsSelCmd.Execute();

       if (lsSelCmd.FetchNext())
       {
          lObdTTSText.campId     = lsSelCmd.Field("camp_id").asLong();
          strncpy(lObdTTSText.param, lsSelCmd.Field("param_6").asString(), sizeof(lObdTTSText.param) - 1);
          lObdTTSText.param[sizeof(lObdTTSText.param) - 1] = '\0';
          lObdTTSText.scheduleId = lsSelCmd.Field("schedule_id").asLong();
          strncpy(lObdTTSText.dialNumber, lsSelCmd.Field("dial_number").asString(), sizeof(lObdTTSText.dialNumber)-1);
          lObdTTSText.dialNumber[sizeof(lObdTTSText.dialNumber)-1] = '\0';
          lObdTTSText.ttsRetryAttempt = lsSelCmd.Field("tts_retry_enabled").asLong();


          snprintf(lLogText, MAX_LOG_TEXT_LEN,
                "THRD:: Fetched OBD TTS values: SCHEDULE_ID:%ld CAMPID:%ld PARAM:%s DIALNUMBER:%s DL_Type:%ld",
                lObdTTSText.scheduleId,
                lObdTTSText.campId,
                lObdTTSText.param,
                lObdTTSText.dialNumber,
                lObdTTSText.dlId);

          T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
          gLog.GenerateLog(DBP08, lLogText);

          return DB_NO_ERR;
       }
       else
       {
          snprintf(lLogText, MAX_LOG_TEXT_LEN,
                "THRD:: No TTS records found for CAMPID:%d after SCHEDULE_ID:%d",
                lObdTTSText.campId, lObdTTSText.scheduleId);
          T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
          gLog.GenerateLog(DBP08, lLogText);

          return DB_NO_RECORD_FOUND_ERR;
       }
    }
    catch(SAException &e)
    {
       lsCmdSet = false;
       lsSelCmdSet = false;
       snprintf(lLogText, MAX_LOG_TEXT_LEN, "DB Exception in ObdShdTTSParamFetch(): %s", e.ErrText().GetMultiByteChars());
       T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
       gLog.GenerateLog(DBP08, lLogText);
       return ErrorHandler(e, "ObdShdTTSParamFetch()");
    }
}


//----------------------------------------------------------------------
// METHOD      : ObdUpdateTTSStatus
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes -
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::ObdUpdateTTSStatus(ObdTTSText &lObdTTSText)
{
   SACommand lsCmd;
   BOOLEAN lsCmdSet = false;
   TEXT lLogText[MAX_LOG_TEXT_LEN + 1] = "";
   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
          lsCmdSet = false;
          return lDbErr;
       }
       try
       {
          if(!lsCmdSet)
          {
             TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";
             lsCmd.setConnection(&mConnection);
  /*           snprintf(lSqlStr, MAX_SQL_STR_LEN,                   "update obd_schedule set tts_enabled = :i_tts_enabled, tts_retry_enabled = :i_tts_retry_enabled "
                   "WHERE camp_id = :i_campid "
                   "AND schedule_id = :i_last_schedule_id ");
*/
             snprintf(lSqlStr, MAX_SQL_STR_LEN,
               "UPDATE obd_schedule SET "
               "tts_enabled = :i_tts_enabled, "
               "tts_retry_enabled = :i_tts_retry_enabled, "
               "schedule_status = CASE "
               "   WHEN :i_tts_retry_enabled > 2 THEN %d "
               "   ELSE schedule_status "
               "END "
               "WHERE camp_id = :i_campid "
               "AND schedule_id = :i_last_schedule_id ",
               OBD_SCHD_FAILED);


             lsCmd.setCommandText(lSqlStr);

             lsCmd.Param("i_tts_enabled").setParamType(SA_dtShort);
             lsCmd.Param("i_tts_enabled").setAsShort() = (short)lObdTTSText.ttsEnabled;

             lsCmd.Param("i_tts_retry_enabled").setParamType(SA_dtLong);
             lsCmd.Param("i_tts_retry_enabled").setAsLong() = (long)lObdTTSText.ttsRetryAttempt;

             lsCmd.Param("i_campid").setParamType(SA_dtLong);
             lsCmd.Param("i_campid").setAsLong() = (long)lObdTTSText.campId;

             lsCmd.Param("i_last_schedule_id").setParamType(SA_dtLong);
             lsCmd.Param("i_last_schedule_id").setAsLong() = (long)lObdTTSText.scheduleId;

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  " THRD:: Updating TTS record with values: CAMPID=%d, SCHEDULE_ID=%d, TTS_ENABLED=%d",
                  lObdTTSText.campId, lObdTTSText.scheduleId, lObdTTSText.ttsEnabled);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         lsCmdSet = true;
      }

      lsCmd.Execute();
      INT32 lrows = lsCmd.RowsAffected();

      T(gTrace, printf("%s: RowsAffected----------:%d\n", gProcessName, lrows););

      if (lrows == 0)
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
                  "THRD:: No TTS records found for CAMPID:%d after SCHEDULE_ID:%d",
                  lObdTTSText.campId, lObdTTSText.scheduleId);
         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);
      }

      return DB_NO_ERR;
   }
   catch(SAException &e)
   {
      lsCmdSet = false;
      return ErrorHandler(e, "ObdUpdateTTSStatus()");
   }
}

//----------------------------------------------------------------------
// METHOD      : ObdCampStrtTimeFetch
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes -
//----------------------------------------------------------------------

DbErrorCodes ObdDbManager::ObdCampStrtTimeFetch(
      CampDet lCampDet,
      ObdTTSText & lObdTTSText)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsCmdSet = false;
   TEXT               lLogText[MAX_LOG_TEXT_LEN + 1] = "";

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsCmdSet = false;
      return lDbErr;
   }

   snprintf(lLogText, MAX_LOG_TEXT_LEN,
         "DBMGR:: Executing Campaign Start/End Time Fetch for CLIENT_ID:%ld, CAMP_ID:%ld",
         lCampDet.clientId,
         lCampDet.campId);

   T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
   gLog.GenerateLog(DBP08, lLogText);

   try
   {
      if (lsCmdSet == false)
      {
         TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

         lsSelCmd.setConnection(&mConnection);

         snprintf(lSqlStr, MAX_SQL_STR_LEN,
               "SELECT start_time, end_time "
               "FROM obd_campaign_mast "
               "WHERE client_id = :clid "
               "AND camp_id = :campid");

         lsSelCmd.setCommandText(lSqlStr);
         lsCmdSet = true;
      }

      lsSelCmd.Param("clid").setAsLong()   = lCampDet.clientId;
      lsSelCmd.Param("campid").setAsLong() = lCampDet.campId;

      lsSelCmd.Execute();

      if (lsSelCmd.FetchNext())
      {
         lObdTTSText.startTime =
            lsSelCmd.Field("start_time").asDateTime();
         lObdTTSText.endTime =
            lsSelCmd.Field("end_time").asDateTime();

         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR:: Campaign Time Found for CLIENT_ID:%ld, CAMP_ID:%ld",
               lCampDet.clientId,
               lCampDet.campId);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         while(lsSelCmd.FetchNext());

         return DB_NO_ERR;
      }
      else
      {
         snprintf(lLogText, MAX_LOG_TEXT_LEN,
               "DBMGR:: No Campaign Time Found for CLIENT_ID:%ld, CAMP_ID:%ld",
               lCampDet.clientId,
               lCampDet.campId);

         T(gTrace, printf("%s: %s\n", gProcessName, lLogText););
         gLog.GenerateLog(DBP08, lLogText);

         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException &e)
   {
      lsCmdSet = false;
      return ErrorHandler(e, "ObdCampStrtTimeFetch()");
   }
}


//----------------------------------------------------------------------
// METHOD      : GetClientQuota
// DESCRIPTION :
// PARAMETER   :
// RETURN      : DbErrorCodes - Success/failure status
//----------------------------------------------------------------------
DbErrorCodes ObdDbManager::GetClientQuota(ObdCallFlow & lObdCallFlow,NObdTTSText & lNObdTTSText)
{
   static SACommand   lsSelCmd;
   static BOOLEAN     lsSelCmdSet     = false;
   static BOOLEAN     lsSelCmdExeQSet = true;

   DbErrorCodes lDbErr = CheckDBStatus();
   if (DB_NO_ERR != lDbErr)
   {
      lsSelCmdSet   = false;
      lsSelCmdExeQSet = true;
      return lDbErr;
   }

   try
   {
      if(lsSelCmdExeQSet == true)
      {
         if (lsSelCmdSet == false)
         {
            TEXT lSqlStr[MAX_SQL_STR_LEN + 1] = "";

            lsSelCmd.setConnection (&mConnection);
            snprintf (lSqlStr, MAX_SQL_STR_LEN,
                  " SELECT AVAILABLE_QUOTA"
                  " FROM OBD_CLIENT_MAST WHERE CLIENT_ID = :i_client_id" );

            lsSelCmd.setCommandText (lSqlStr);
            lsSelCmdSet = true;
         }
         lsSelCmd.Param("i_client_id").setParamType(SA_dtShort);
         lsSelCmd.Param("i_client_id").setAsShort() = (short)lObdCallFlow.clientId;
         lsSelCmd.Execute ();


         lsSelCmdExeQSet = false;
      }

      if (true == lsSelCmd.FetchNext ())
      {
         lNObdTTSText.quota     =  lsSelCmd.Field("AVAILABLE_QUOTA").asLong ();

         return DB_NO_ERR;
      }
      else
      {
         lsSelCmdExeQSet = true;
         return DB_NO_RECORD_FOUND_ERR;
      }
   }
   catch(SAException& e)
   {
      lsSelCmdSet = false;
      lsSelCmdExeQSet = true;
      return ErrorHandler(e,"GetClientQuota(()");
   }
}



