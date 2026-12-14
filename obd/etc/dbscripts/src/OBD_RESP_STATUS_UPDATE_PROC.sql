--  @(#) $Id: OBD_RESP_STATUS_UPDATE_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
DELIMITER $$
DROP PROCEDURE IF EXISTS OBD_RESP_STATUS_UPDATE_PROC;
$$
DROP PROCEDURE IF EXISTS OBD_RESP_STATUS_UPDATE_PROC;
CREATE PROCEDURE `OBD_RESP_STATUS_UPDATE_PROC`(
      IN in_schedule_id       NUMERIC,
      IN in_schedule_status   NUMERIC,
      IN in_error_id          NUMERIC,
      IN in_call_duration     NUMERIC,
      IN in_setup_duration    NUMERIC,
      IN in_dtmf_rcvd         VARCHAR(20),
      IN in_home_tz           NUMERIC,
      IN in_quota_mod         NUMERIC,
      OUT o_result            NUMERIC)
proce:      
BEGIN
DECLARE var_error_id          smallint DEFAULT 0;
DECLARE var_success_cnt       smallint DEFAULT 0;
DECLARE var_failure_cnt       smallint DEFAULT 0;
DECLARE var_camp_id           smallint DEFAULT 0;
DECLARE var_num_of_attempts   smallint DEFAULT 0;
DECLARE var_client_id         smallint DEFAULT 0;
DECLARE var_call_attempts     smallint DEFAULT 0;
DECLARE var_tz_no             smallint DEFAULT 0;
DECLARE var_valid             smallint DEFAULT 0;
DECLARE var_rp_id             smallint DEFAULT 0;
DECLARE var_ql_type           smallint DEFAULT 0;
DECLARE var_camp_app          smallint DEFAULT 0;
DECLARE var_lang_id           smallint DEFAULT 0;
DECLARE var_dtmf_cnt          smallint DEFAULT 0;
DECLARE v_retry_flag          smallint DEFAULT 0;
DECLARE v_retry_support       smallint DEFAULT 0;
DECLARE var_attempt           NUMERIC DEFAULT 0;
DECLARE var_used_quota        NUMERIC DEFAULT 0;
DECLARE var_available_quota   NUMERIC DEFAULT 0;
DECLARE var_ch_shd_time       NUMERIC DEFAULT 0;
DECLARE var_start_time        datetime DEFAULT 0;
DECLARE var_end_time          datetime DEFAULT 0;
DECLARE var_disp_time         datetime DEFAULT 0;
DECLARE var_next_start        datetime DEFAULT 0;
DECLARE var_next_end          datetime DEFAULT 0;
DECLARE var_new_time          datetime DEFAULT 0;
DECLARE var_s_code            varchar(50);
DECLARE var_keyword           varchar(50);
DECLARE var_temp              varchar(50);
DECLARE var_col_name          varchar(50);
DECLARE var_dial_num          varchar(50);
DECLARE Err                   varchar(50);
DECLARE query                 varchar(500) DEFAULT NULL;
DECLARE sec                   varchar(30)  DEFAULT 0;
DECLARE var_camp_status       smallint DEFAULT 0;
DECLARE var_sch_status        smallint DEFAULT 0;

DECLARE EXIT HANDLER FOR SQLEXCEPTION
SET o_result = 0;
SELECT 'Error Occurred in Procedure OBD_RSP_STATUS_UPDATE_PROC' INTO Err;
CALL OBD_CALL_ERR_CODE_PROC ();
CALL OBD_SCHEDULE_STATUS_PROC ();
CALL OBD_GGI_STATUS_PROC();
CALL OBD_CAMP_EVR_PROC();
CALL OBD_CAMP_TYPE_PROC();
SET o_result = 0;
SELECT TIME_FORMAT(sysdate(),'%H%i%S') INTO sec;
SET @indx = sec;

SELECT a.CAMP_ID, a.CALL_ATTEMPTS,a.START_TIME, a.END_TIME, a.DISPATCH_TIME, a.DIAL_NUMBER, b.USED_QUOTA,
       b.SUCCESS_COUNT, b.FAILURE_COUNT, b.CAMP_TYPE, b.CAMP_APPL_ID, c.AVAILABLE_QUOTA, c.CLIENT_ID, d.NUM_OF_ATTEMPTS, d.RETRY_POLICY_ID, b.CAMP_STATUS
       INTO var_camp_id, var_call_attempts, var_start_time,var_end_time, var_disp_time, var_dial_num, var_used_quota,
       var_success_cnt, var_failure_cnt, var_ql_type, var_camp_app, var_available_quota, var_client_id, var_num_of_attempts, var_rp_id, var_camp_status
       FROM OBD_SCHEDULE a, OBD_CAMPAIGN_MAST b, OBD_CLIENT_MAST c, OBD_RETRY_POLICY d
       WHERE  a.SCHEDULE_ID = in_schedule_id
       AND a.CAMP_ID = b.CAMP_ID
       AND b.CLIENT_ID = c.CLIENT_ID
       AND b.RETRY_POLICY_ID = d.RETRY_POLICY_ID;


       -- select in_error_id, @ERR_CHANNEL_NOT_AVAILABLE;

   -- Modified to handle channel not available response condition
IF(in_error_id = @ERR_CHANNEL_NOT_AVAILABLE1 OR in_error_id = @ERR_CHANNEL_NOT_AVAILABLE2 OR in_error_id = @ERR_CHANNEL_NOT_AVAILABLE3)
   THEN 
IF (var_call_attempts = 0)
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET FIRST_ATTEMPT_COUNT = FIRST_ATTEMPT_COUNT - 1,
   CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id ;
   ELSE
   UPDATE OBD_CAMPAIGN_MAST
   SET CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id ;
   END IF;

   SELECT VALUE
   INTO var_ch_shd_time
   FROM IVR_CONFIG_MAIN
   WHERE CONFIG_KEY = 'SYS_OBD_CHANNEL_NOT_AVAIL_SCH_TIME';
   -- select var_ch_shd_time;  
   SET var_new_time = DATE_ADD(SYSDATE(), INTERVAL var_ch_shd_time MINUTE);
   --  select var_new_time;
   CALL GET_NEXT_TF(var_client_id,var_camp_id,var_new_time,@var_start,@var_end,@var_valid); 
   -- select @var_start,@var_end,@var_valid;    
IF(@var_valid = 1)
   THEN
IF (var_camp_status = @CAMP_PAUSED)
   THEN
   SET var_sch_status = @SCH_PAUSED;        
ELSEIF (var_camp_status = @CAMP_STOPPED)
   THEN
   SET var_sch_status = @SCH_STOPPED;
   ELSE
   SET var_sch_status = @SCH_SCHEDULED;
   END IF;

   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = var_sch_status,
   START_TIME = @var_start,
   END_TIME = @var_end
   WHERE SCHEDULE_ID = in_schedule_id;
   ELSE
   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = @SCH_EXPIRED        
   WHERE SCHEDULE_ID = in_schedule_id;      
   END IF;

   SET o_result = @RSN_OBD_RSP_CHANNEL_NOT_AVAILABLE;
   CALL RESCHEDULE_CAMP(var_camp_id, var_client_id , 0);
   LEAVE proce;
   END IF;
   -- Modified to handle channel not available response condition

   SET var_call_attempts = var_call_attempts + 1;
   -- Modified for default retry policy when RP not configured
   -- SELECT RETRY_POLICY_ID, INTO v_retry_support FROM OBD_CAMPAIGN_MAST WHERE CAMP_ID = var_camp_id
   SELECT a.RETRY_POLICY_ID,b.RETRY_POLICY_FLAG 
   INTO v_retry_support, v_retry_flag
   FROM OBD_CAMPAIGN_MAST a, OBD_CLIENT_MAST b 
   WHERE a.CAMP_ID = var_camp_id AND a.CLIENT_ID = b.CLIENT_ID;

IF (in_schedule_status = @SCH_STOPPED)
   THEN
   CASE in_error_id
   WHEN @ERR_NO_ANSWERE
   THEN
   SET var_error_id = @RSN_OBD_RSP_NO_ANSWER;
   SET var_col_name = 'NO_ANSWER_AT';
   WHEN @ERR_NO_ANSWERE1
   THEN
   SET var_error_id = @RSN_OBD_RSP_NO_ANSWER;
   SET var_col_name = 'NO_ANSWER_AT';
   WHEN @ERR_NOT_REACHABLE
   THEN
   SET var_error_id = @RSN_OBD_RSP_NO_REACH;
   SET var_col_name = 'NOT_REACH_AT';
   WHEN @ERR_SWITCHED_OFF1
   THEN
   SET var_error_id = @RSN_OBD_RSP_SWITCH_OFF;
   SET var_col_name = 'SWITCH_OFF_AT';
   WHEN @ERR_BUSY
   THEN
   SET var_error_id = @RSN_OBD_RSP_BUSY;
   SET var_col_name = 'SUBS_BUSY_AT';
   WHEN @ERR_SWITCHED_OFF
   THEN
   SET var_error_id = @RSN_OBD_RSP_SWITCH_OFF;
   SET var_col_name = 'SWITCH_OFF_AT'; 
   ELSE
   SET var_error_id = @RSN_OBD_RSP_OTHERS;
   -- SET var_error_id = in_error_id;
   SET var_col_name = NULL;
   END CASE;

   END IF;


   IF in_schedule_status = @SCH_COMPLETED
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET SUCCESS_COUNT = SUCCESS_COUNT + 1,
   USED_QUOTA = USED_QUOTA + in_quota_mod,
   CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id;
   COMMIT;
   UPDATE OBD_CLIENT_MAST
   SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
   WHERE CLIENT_ID = var_client_id;
   COMMIT;
   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = @SCH_COMPLETED,
   ERROR_ID = var_error_id,
   CALL_DURATION = in_call_duration,
   SETUP_DURATION = in_setup_duration,
   CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
   DTMF_RCVD = in_dtmf_rcvd
   WHERE SCHEDULE_ID = in_schedule_id;
   SET o_result = 1;
INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
      SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
      var_start_time, var_end_time, var_disp_time, var_call_attempts,in_dtmf_rcvd);

IF var_ql_type = @QL3 AND in_dtmf_rcvd IS NOT NULL
   THEN
SELECT a.SHORT_CODE, a.KEYWORD, b.LANGUAGE_ID, COUNT(*)
   INTO var_s_code, var_keyword, var_lang_id, var_dtmf_cnt
   FROM OBD_QL_TYPE3_DETAILS a, OBD_QL_TYPE3_MAST b
   WHERE a.QL_APP_ID = b.QL_APP_ID AND a.QL_APP_ID = var_camp_app AND a.DTMF = in_dtmf_rcvd;

   IF var_lang_id = 1
   THEN
   SET var_lang_id = 0;
   END IF;

   IF var_dtmf_cnt IS NOT NULL AND var_dtmf_cnt != 0
   THEN
INSERT INTO ivrggi.GGI_GENERIC_MESSAGE (record_id, event_no, gen_data, gen_data_index, orig_addr,
      orig_addtype, orig_numplan, dest_addr, dest_numplan, dest_addtype, language_id,
      app_id, schd_del_time, req_entity, instance_id)
VALUES(in_schedule_id, @RSN_OBD_RSP_SMS_SENT, var_keyword, length(var_keyword), var_dial_num,
      @GGI_ADDR_INTERNATIONAL, @GGI_PLAN_ISDN , var_s_code, @GGI_PLAN_ISDN, @GGI_ADDR_INTERNATIONAL, var_lang_id,
      @GGI_APP_ID, sysdate(), @GGI_INTERFACE_SMS, @GGI_INSTANCE_ID);
END IF;
END IF;
END IF;

IF (in_schedule_status = @SCH_STOPPED)
   THEN
   IF v_retry_flag = 0 OR v_retry_support = -1 OR var_col_name IS NULL
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET FAILURE_COUNT = FAILURE_COUNT + 1,
   USED_QUOTA = USED_QUOTA + in_quota_mod,
   CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id;
   COMMIT;
   UPDATE OBD_CLIENT_MAST
   SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
   WHERE CLIENT_ID = var_client_id;
   COMMIT;
   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = @SCH_STOPPED,
   ERROR_ID = var_error_id,
   CALL_DURATION = in_call_duration,
   SETUP_DURATION = in_setup_duration,
   CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
   DTMF_RCVD = in_dtmf_rcvd
   WHERE SCHEDULE_ID = in_schedule_id;

   SET o_result = 1;
   INSERT
INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
      SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
      var_start_time, var_end_time, var_disp_time, var_call_attempts,in_dtmf_rcvd);
ELSE
IF ((var_num_of_attempts + 1) > var_call_attempts )
   THEN
   CALL COL_SEL_PROC(var_col_name,var_call_attempts,var_rp_id,@var_attempt);

   SET var_new_time = DATE_ADD(SYSDATE(), INTERVAL @var_attempt MINUTE);
   CALL GET_NEXT_TF(var_client_id,var_camp_id,var_new_time,@var_start,@var_end,@var_valid);

INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
      SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
      var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);

IF (@var_valid = 1)
   THEN
   UPDATE OBD_CAMPAIGN_MAST
   SET USED_QUOTA = USED_QUOTA + in_quota_mod,
   CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id;
   COMMIT;
   UPDATE OBD_CLIENT_MAST
   SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
   WHERE CLIENT_ID = var_client_id;
   COMMIT;

IF (var_camp_status = @CAMP_PAUSED)
   THEN
   SET var_sch_status = @SCH_PAUSED;        
ELSEIF (var_camp_status = @CAMP_STOPPED)
   THEN
   SET var_sch_status = @SCH_STOPPED;
   ELSE
   SET var_sch_status = @SCH_SCHEDULED;
   END IF;
   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = var_sch_status,
   ERROR_ID = var_error_id,
   START_TIME = @var_start,
   END_TIME = @var_end,
   CALL_DURATION = in_call_duration,
   SETUP_DURATION = in_setup_duration,
   CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
   DTMF_RCVD = in_dtmf_rcvd
   WHERE SCHEDULE_ID = in_schedule_id;



   END IF;
IF (@var_valid = 0)
   THEN
   UPDATE OBD_SCHEDULE
   SET SCHEDULE_STATUS = @SCH_STOPPED,
   ERROR_ID = var_error_id,
   CALL_DURATION = in_call_duration,
   SETUP_DURATION = in_setup_duration,
   CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
   DTMF_RCVD = in_dtmf_rcvd
   WHERE SCHEDULE_ID = in_schedule_id;

   UPDATE OBD_CAMPAIGN_MAST
   SET FAILURE_COUNT = FAILURE_COUNT + 1,
   USED_QUOTA = USED_QUOTA + in_quota_mod,
   CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
   WHERE CAMP_ID = var_camp_id;
   COMMIT;
   UPDATE OBD_CLIENT_MAST
   SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
   WHERE CLIENT_ID = var_client_id;
   COMMIT;

   END IF;
   END IF;

   --    SET @s2 = concat(sysdate(), ' Attempts Check ==> ', var_num_of_attempts, var_call_attempts );
   --    SET @query = CONCAT('select @s2 INTO OUTFILE ''/opt/ivr/var/db/mysql/data/db_RspProc_',in_schedule_id,'_',var_camp_id,'_',@indx,'_1.txt''');
   --    PREPARE stmt FROM @query;
   --    EXECUTE stmt;
   --    DEALLOCATE PREPARE stmt;

IF ((var_num_of_attempts + 1) = var_call_attempts)
   THEN
INSERT INTO OBD_SCHEDULE_ATTEMPT (SCHEDULE_STATUS, ERROR_ID, CALL_DURATION,
      SCHEDULE_ID, START_TIME, END_TIME, DISPATCH_TIME, CALL_ATTEMPTS, DTMF_RCVD)
VALUES (in_schedule_status, var_error_id, in_call_duration, in_schedule_id,
      var_start_time, var_end_time, var_disp_time, var_call_attempts, in_dtmf_rcvd);
UPDATE OBD_SCHEDULE
SET SCHEDULE_STATUS = @SCH_STOPPED,
    ERROR_ID = var_error_id,
    CALL_DURATION = in_call_duration,
    SETUP_DURATION = in_setup_duration,
    CALL_ATTEMPTS = CALL_ATTEMPTS + 1,
    DTMF_RCVD = in_dtmf_rcvd
    WHERE SCHEDULE_ID = in_schedule_id;

    UPDATE OBD_CAMPAIGN_MAST
    SET FAILURE_COUNT = FAILURE_COUNT + 1,
    USED_QUOTA = USED_QUOTA + in_quota_mod,
    CALLS_IN_PROGRESS = CALLS_IN_PROGRESS - 1
    WHERE CAMP_ID = var_camp_id;
    COMMIT;
    UPDATE OBD_CLIENT_MAST
    SET AVAILABLE_QUOTA = AVAILABLE_QUOTA - in_quota_mod
    WHERE CLIENT_ID = var_client_id;
    COMMIT;

    END IF;
    END IF;
    END IF;
    COMMIT;
    SET o_result = 1;
    CALL RESCHEDULE_CAMP(var_camp_id, var_client_id,0 );
    END proce;

    $$
