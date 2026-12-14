--  @(#) $Id: OBD_VAL_AND_SCH_CAMP_PROC.sql,v 1.1.4.3 2016/04/12 21:59:50 shijuc Exp $
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_VAL_AND_SCH_CAMP_PROC;
//
DROP PROCEDURE IF EXISTS OBD_VAL_AND_SCH_CAMP_PROC;
CREATE PROCEDURE `OBD_VAL_AND_SCH_CAMP_PROC`(IN  i_client_id     smallint,
      IN  i_campid        smallint,
      IN  i_home_tz       smallint,
      OUT o_scheduler     smallint,
      OUT o_tz_flg        tinyint,
      OUT o_gmt_tz_flg    tinyint,
      OUT o_holiday_flg   tinyint,
      OUT o_list_id       smallint,
      OUT o_rec_cnt       bigint,
      OUT o_bl_cnt        bigint,
      OUT o_launch_time   datetime,
      OUT o_end_time      datetime,
      OUT o_camp_type     smallint,
      OUT o_camp_status   smallint,
      OUT o_camp_quota    smallint,
      OUT o_used_quota    smallint,
      OUT o_cal_limit     smallint,
      OUT o_caller_id     varchar(20))
   SQL SECURITY INVOKER
   proce:
   BEGIN
   DECLARE indx               smallint DEFAULT 0;
   DECLARE var_start_time     datetime DEFAULT NULL;
   DECLARE var_end_time       datetime DEFAULT NULL;
   DECLARE var_dest_num       varchar(20) DEFAULT NULL;
   DECLARE var_progress       smallint DEFAULT 0;
   DECLARE var_act_camp_cnt   smallint DEFAULT 0;
   DECLARE var_temp           smallint DEFAULT 0;
   DECLARE v_schd_flg         smallint DEFAULT 0;
   DECLARE var_gbl_flg        tinyint DEFAULT 0;
   DECLARE var_cbl_flg        tinyint DEFAULT 0;
   DECLARE v_endt             datetime DEFAULT NULL;
   DECLARE var_status         smallint DEFAULT 0;
   DECLARE var_param1         varchar(30) DEFAULT NULL;
   DECLARE var_param2         varchar(30) DEFAULT NULL;
   DECLARE var_param3         varchar(30) DEFAULT NULL;
   DECLARE var_param4         varchar(30) DEFAULT NULL;
   DECLARE var_param5         varchar(30) DEFAULT NULL;
   DECLARE var_sys_max_paralle_camp   int DEFAULT 0;
   DECLARE var_bl_reason      NUMERIC     DEFAULT 0;
   DECLARE var_schedule_cnt   INT         DEFAULT 0;

   --       DECLARE
   --          get_subs_list CURSOR FOR SELECT b.DEST_NUMBER, b.DL_PARAM1, b.DL_PARAM2, b.DL_PARAM3, b.DL_PARAM4, b.DL_PARAM5
   --                                     FROM OBD_DL_MAST a, OBD_DL_DETAILS b
   --                                    WHERE     a.CLIENT_ID = i_client_id
   --                                          AND a.DL_ID = b.DL_ID
   --                                          AND a.DL_ID = o_list_id AND a.DL_STATUS = @DL_ACTIVE;

   DECLARE EXIT HANDLER FOR SQLEXCEPTION
   SELECT
   'Error Occurred in Procedure OBD_VAL_AND_SCH_CAMP_PROC' AS Error;

   SET o_scheduler = @RSN_OBD_SYS_ERR;
   SET o_bl_cnt = 0;

   CALL OBD_DL_STATUS_PROC();
   CALL OBD_CAMP_STATUS_PROC();
   CALL OBD_CAMP_TYPE_PROC();
   CALL OBD_SCHEDULE_MODE_PROC();
   CALL OBD_SCHEDULE_STATUS_PROC();
   CALL OBD_CAMP_EVR_PROC();


   SELECT VALUE 
   INTO var_sys_max_paralle_camp
   FROM IVR_CONFIG_MAIN 
   WHERE CONFIG_KEY = 'SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT';

   SELECT CALLER_ID, LIST_ID, CAMP_STATUS, CAMP_TYPE, CAMP_QUOTA,USED_QUOTA, CALL_LIMIT, END_TIME
   INTO o_caller_id, o_list_id, o_camp_status, o_camp_type, o_camp_quota, o_used_quota,o_cal_limit, v_endt
   FROM OBD_CAMPAIGN_MAST
   WHERE CAMP_ID = i_campid AND CLIENT_ID = i_client_id;

   SELECT TIME_ZONE_FLAG, GMT_TIME_ZONE_FLAG, HOLIDAY_FLAG, IN_PROGRESS 
   INTO o_tz_flg, o_gmt_tz_flg, o_holiday_flg, var_progress
   FROM OBD_CLIENT_MAST
   WHERE CLIENT_ID = i_client_id;


   IF var_progress >= var_sys_max_paralle_camp AND o_camp_status != @CAMP_ACTIVE
   THEN
   SET o_scheduler = @RSN_OBD_SCHLD_CAMP_EXCEEDED;
   LEAVE proce;
   END IF;

   CALL OBD_GET_ALLOWED_TIMEFRAME_PROC(i_campid, i_client_id, o_tz_flg, o_holiday_flg,@var_start_time, @var_end_time, @o_scheduler);

IF (@o_scheduler = @RSN_OBD_SCHLD_INVALID_TIMEFRAME)
   THEN
   SET o_scheduler = @o_scheduler;
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_STOPPED, LAUNCH_TIME = @o_launch_time
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   LEAVE proce;
   END IF;


   IF @o_scheduler = @RSN_OBD_SCHLD_EXPIRY
   THEN
   SET o_scheduler = @o_scheduler;
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_EXPIRED
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

   IF o_camp_status = @CAMP_ACTIVE
   THEN
   UPDATE OBD_DL_MAST
   SET DL_STATUS = @DL_ACTIVE
   WHERE DL_ID = o_list_id;

   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS - 1
   WHERE CLIENT_ID = i_client_id;
   END IF;

   LEAVE proce;
   END IF;


   IF @o_scheduler = @RSN_OBD_SCHLD_HOLIDAY
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_STOPPED
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   SET o_scheduler = @o_scheduler;
   LEAVE proce;
   END IF;

   IF o_gmt_tz_flg = 1
   THEN
   CALL OBD_GET_TIMEZONE(i_client_id, o_list_id, @var_start_time, i_home_tz, @o_launch_time);
   CALL OBD_GET_TIMEZONE(i_client_id, o_list_id, @var_end_time, i_home_tz, @o_end_time);
   ELSE
   SET @o_launch_time = @var_start_time;
   SET @o_end_time = @var_end_time;
   END IF;


IF (o_camp_status = @CAMP_CREATED)
   THEN

   SELECT DL_STATUS
   INTO var_status
   FROM OBD_DL_MAST
   WHERE DL_ID = o_list_id AND CLIENT_ID = i_client_id;

   IF var_status = @DL_ACTIVE
   THEN

SELECT COUNT(*) 
   INTO o_rec_cnt 
   FROM OBD_DL_DETAILS WHERE DL_ID = o_list_id;


   --             OPEN get_subs_list;
   -- 
   --             SET o_rec_cnt = 0;
   --             SET o_rec_cnt = (SELECT FOUND_ROWS());
   --             
   --             CLOSE get_subs_list;

   -- select concat('TBR ######## LIST COUNT = ', o_rec_cnt);
INSERT INTO OBD_SCHEDULE(CAMP_ID,
      SCHEDULE_MODE,
      START_TIME,
      END_TIME,
      DISPATCH_TIME,
      CALL_ATTEMPTS,
      CALLER_ID,
      DIAL_NUMBER,
      PARAM_1,
      PARAM_2,
      PARAM_3,
      PARAM_4,
      PARAM_5,
      SCHEDULE_STATUS,
      ERROR_ID,
      CALL_DURATION,
      SETUP_DURATION,
      DTMF_RCVD,
      DEVICE_STATUS)
(
 SELECT CAMP_ID,
 0,
 @o_launch_time,
 @o_end_time,
 NULL,
 0,
 CALLER_ID,
 DL_DETAILS.DEST_NUMBER,
 DL_DETAILS.DL_PARAM1,
 DL_DETAILS.DL_PARAM2,
 DL_DETAILS.DL_PARAM3,
 DL_DETAILS.DL_PARAM4,
 DL_DETAILS.DL_PARAM5,
 0,
 0,
 0,
 0,
 NULL,
 0
 FROM OBD_CAMPAIGN_MAST, (SELECT OBD_DL_DETAILS.*
    FROM    OBD_DL_DETAILS
    LEFT JOIN
    (SELECT * FROM OBD_BL_MAST WHERE (OBD_BL_MAST.CLIENT_ID = 0 OR OBD_BL_MAST.CLIENT_ID = i_client_id)) B
    ON OBD_DL_DETAILS.DEST_NUMBER like CONCAT(B.DEST_NUM,'%')
    WHERE     OBD_DL_DETAILS.DL_ID = o_list_id
    AND B.DEST_NUM IS NULL) AS DL_DETAILS
 WHERE OBD_CAMPAIGN_MAST.CAMP_ID=i_campid AND DL_DETAILS.DL_ID = OBD_CAMPAIGN_MAST.LIST_ID);

 COMMIT;

 -- Call Procedure to Generate BlackList EVR
 CALL OBD_BLACKLIST_EVR(i_campid, o_caller_id, i_client_id, o_list_id);

 ELSE
 SET o_scheduler = @RSN_OBD_SCHLD_DL_ACTIVE;
 LEAVE proce;
 END IF;


SELECT COUNT(*) 
   INTO var_schedule_cnt
   FROM OBD_SCHEDULE
   WHERE CAMP_ID = i_campid;

   IF var_schedule_cnt = 0
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_COMPLETED
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

   SET o_scheduler = @RSN_OBD_SCHLD_COMPLETE_BL;
   LEAVE proce;
   ELSE
   UPDATE OBD_CAMPAIGN_MAST
   SET LIST_REC_COUNT = var_schedule_cnt
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   END IF;

IF(@o_launch_time > SYSDATE())
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_RESCHEDULED, LAUNCH_TIME = @o_launch_time
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   SET o_scheduler = @RSN_OBD_RESCHLD_SUCCESS;
   ELSE
   SET o_scheduler = @RSN_OBD_SCHLD_SUCCESS;
   END IF;

   END IF;


   IF o_camp_status = @CAMP_RESCHEDULED
   THEN
   UPDATE OBD_SCHEDULE
   SET START_TIME = GREATEST(START_TIME,@o_launch_time), END_TIME = @o_end_time
   WHERE CAMP_ID = i_campid AND  SCHEDULE_STATUS = @SCH_SCHEDULED;
   -- AND CALL_ATTEMPTS = 0;

IF (@o_launch_time > SYSDATE())
   THEN
   SET o_scheduler = @RSN_OBD_RESCHLD_SUCCESS;
   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_RESCHEDULED, LAUNCH_TIME = @o_launch_time
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   ELSE
   SET o_scheduler = @RSN_OBD_DSPTCH_SUCCESS;
   END IF;
   END IF;

   IF o_camp_status = @CAMP_ACTIVE
   THEN
   UPDATE OBD_SCHEDULE
   SET START_TIME = GREATEST(START_TIME,@o_launch_time), END_TIME = @o_end_time
   WHERE CAMP_ID = i_campid AND  SCHEDULE_STATUS = @SCH_SCHEDULED;
   -- AND CALL_ATTEMPTS = 0;

   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_RESCHEDULED, LAUNCH_TIME = @o_launch_time
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   -- ----------------------------------- 
   --       UPDATE OBD_DL_MAST
   --         SET DL_STATUS = @DL_ACTIVE
   --         WHERE DL_ID = o_list_id;
   --      
   --       UPDATE OBD_CLIENT_MAST
   --       SET IN_PROGRESS = IN_PROGRESS - 1
   --       WHERE CLIENT_ID = i_client_id;
   -- ------------------------------------
   SET o_scheduler = @RSN_OBD_RESCHLD_SUCCESS;
   END IF;

   IF o_camp_status = @CAMP_RETRY_RESCHEDULED
   THEN
   SET o_scheduler = @RSN_OBD_RETRY_RESCHLD_SUCCESS;
   END IF;

   IF @var_start_time > v_endt
   THEN
   SET o_scheduler = @RSN_OBD_STOPPED;

   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_STOPPED
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

   UPDATE OBD_DL_MAST
   SET DL_STATUS = @DL_ACTIVE
   WHERE DL_ID = o_list_id;

   IF o_camp_status = 2
   THEN
   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS - 1
   WHERE CLIENT_ID = i_client_id;
   END IF;

   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = @SCH_STOPPED
   WHERE CAMP_ID = i_campid AND  SCHEDULE_STATUS = @SCH_SCHEDULED;
   END IF;

IF (o_scheduler = @RSN_OBD_SCHLD_SUCCESS OR o_scheduler = @RSN_OBD_DSPTCH_SUCCESS OR o_scheduler = @RSN_OBD_RETRY_RESCHLD_SUCCESS)
   THEN

   UPDATE OBD_CAMPAIGN_MAST
   SET CAMP_STATUS = @CAMP_SCHEDULED
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

   UPDATE OBD_CLIENT_MAST
   SET IN_PROGRESS = IN_PROGRESS + 1
   WHERE CLIENT_ID = i_client_id;

   UPDATE OBD_DL_MAST
   SET DL_STATUS = @DL_INUSE
   WHERE DL_ID = o_list_id;
   END IF;

   END proce;
   //
