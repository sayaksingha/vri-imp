--  @(#) $Id: GET_NEXT_TF.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           GET_NEXT_TF                             */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS GET_NEXT_TF;
//
CREATE PROCEDURE ivr.`GET_NEXT_TF`(IN  i_client_id    smallint,
      IN  i_campid       smallint,
      IN  i_time_new     DATETIME,
      OUT o_st_time      DATETIME,
      OUT o_end_time     DATETIME,
      OUT o_valid_flg    smallint)
proc_label:
BEGIN
DECLARE OBD_MAX_SCHEDULING_DAYS   smallint DEFAULT 7;

DECLARE v_camp_status             smallint DEFAULT 0;
DECLARE v_gmt_tz_flg              smallint DEFAULT 0;
DECLARE v_start_time              datetime DEFAULT 0;
DECLARE v_end_time                datetime DEFAULT 0;
DECLARE v_list_id                 smallint DEFAULT 0;
DECLARE v_camp_days_left          smallint DEFAULT 0;
DECLARE v_hour_new                int      DEFAULT 0;
DECLARE v_next_st                 smallint DEFAULT 0;
DECLARE v_next_et                 smallint DEFAULT 0;
DECLARE v_next_tf                 smallint DEFAULT 0;
DECLARE v_date                    DATETIME DEFAULT NULL;
DECLARE v_day                     smallint DEFAULT 0;
DECLARE v_client_id               smallint DEFAULT 0;
DECLARE v_curr_hour               smallint DEFAULT 0;
DECLARE v_max_schedule_date       datetime DEFAULT NULL;

DECLARE var_tz_flg                tinyint DEFAULT 0;
DECLARE var_holiday_flg           tinyint DEFAULT 0;
DECLARE var_cnt                   smallint DEFAULT 0;
DECLARE var_date                  DATETIME DEFAULT NULL;
DECLARE Error                     varchar(100) DEFAULT NULL;
DECLARE status                    SMALLINT;
DECLARE v_barring_et              int      DEFAULT 0;
DECLARE v_barring_st              int      DEFAULT 0;
DECLARE v_days_left               smallint DEFAULT 0;

DECLARE query                     VARCHAR(500) DEFAULT NULL;
DECLARE sec                       varchar(30) DEFAULT 0;
DECLARE seq                       int DEFAULT 0;

DECLARE EXIT HANDLER FOR SQLEXCEPTION
SET o_valid_flg = 0;
SET o_st_time = NULL;
SET o_end_time = NULL;

SELECT VALUE 
INTO v_barring_et
FROM IVR_CONFIG_MAIN 
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_END_HOUR';

SELECT VALUE 
INTO v_barring_st
FROM IVR_CONFIG_MAIN 
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_START_HOUR';

SELECT DATE_ADD(DATE(SYSDATE()), INTERVAL OBD_MAX_SCHEDULING_DAYS DAY ) INTO v_max_schedule_date;

SELECT CAMP_STATUS, LAUNCH_TIME, END_TIME, LIST_ID
INTO v_camp_status, v_start_time, v_end_time, v_list_id
FROM OBD_CAMPAIGN_MAST
WHERE CAMP_ID = i_campid AND CLIENT_ID = i_client_id;

SELECT TIME_ZONE_FLAG, HOLIDAY_FLAG
INTO var_tz_flg, var_holiday_flg
FROM OBD_CLIENT_MAST
WHERE CLIENT_ID = i_client_id;

SELECT TIMESTAMPDIFF(DAY, i_time_new, END_TIME) 
   INTO v_camp_days_left
   FROM OBD_CAMPAIGN_MAST 
   WHERE CAMP_ID = i_campid;


   select TIME_FORMAT(sysdate(),'%H%i%S') INTO sec;
   SET @indx = sec;


   SET v_date = i_time_new;
   SET var_date = v_date;

   IF var_holiday_flg = 1
   THEN
   SET var_date = NULL;
   SET v_date = i_time_new;

   WHILE var_date IS NULL AND ( DATE(v_max_schedule_date) >= DATE(v_date) AND v_camp_days_left >= var_cnt) DO

   SELECT a.HOLIDAY_DATE 
   INTO var_date
   FROM OBD_HOLIDAY_MAST a, OBD_HOLIDAY_DETAILS b
WHERE DATE(a.HOLIDAY_DATE) = DATE(v_date)
   AND b.CLIENT_ID = i_client_id
   AND a.HOLIDAY_ID = b.HOLIDAY_ID;

   IF var_date IS NULL
   THEN
   SET var_date = v_date;
   ELSE
   SELECT DATE_ADD(v_date, INTERVAL 1 DAY) INTO v_date; 

   IF var_tz_flg = 0
   THEN
   SELECT DATE(v_date) INTO v_date;
   END IF;

   SET var_cnt = var_cnt + 1;
   SET var_date = NULL;
   END IF;

   END WHILE;
   END IF;


   IF var_tz_flg = 1
   THEN
   SET o_valid_flg = 0;
   SET v_hour_new = (SELECT EXTRACT(HOUR FROM var_date));

   SELECT TIMESTAMPDIFF(DAY, v_date, i_time_new) INTO v_day;

   IF v_day = 0
   THEN

   SELECT HOUR(A.STARTTIME), HOUR(A.ENDTIME), A.TZNO, B.CLIENT_ID 
   INTO v_next_st, v_next_et, v_next_tf, v_client_id
   FROM OBD_TIME_ZONE_MAST A, OBD_TIME_ZONE_DETAILS B
WHERE v_hour_new between HOUR(STARTTIME) and HOUR(ENDTIME)
   AND B.CLIENT_ID = i_client_id AND A.TZNO = B.TZNO
   AND HOUR(ENDTIME) > v_hour_new;

   IF v_next_tf = 0
   THEN
   SELECT HOUR(A.STARTTIME), HOUR(A.ENDTIME), A.TZNO, B.CLIENT_ID
   INTO v_next_st, v_next_et, v_next_tf, v_client_id
   FROM OBD_TIME_ZONE_MAST A, OBD_TIME_ZONE_DETAILS B
   WHERE B.CLIENT_ID = i_client_id AND A.TZNO = B.TZNO
   AND HOUR(STARTTIME) > v_hour_new
   ORDER BY STARTTIME ASC LIMIT 1;
   END IF;
   END IF;

   IF v_next_tf = 0
   THEN

   IF v_camp_days_left > 0
   THEN
   SELECT HOUR(A.STARTTIME), HOUR(A.ENDTIME), A.TZNO, B.CLIENT_ID
   INTO v_next_st, v_next_et, v_next_tf, v_client_id
   FROM OBD_TIME_ZONE_MAST A, OBD_TIME_ZONE_DETAILS B
   WHERE B.CLIENT_ID = i_client_id AND A.TZNO = B.TZNO
   ORDER BY STARTTIME ASC LIMIT 1;

   SELECT DATE_ADD(v_date, INTERVAL 1 DAY) INTO v_date;
   SELECT DATE(v_date) INTO o_st_time;
   SELECT DATE(v_date) INTO o_end_time;

   SELECT DATE_ADD(o_st_time, INTERVAL v_next_st HOUR) INTO o_st_time;
   SELECT DATE_ADD(o_end_time, INTERVAL v_next_et HOUR) INTO o_end_time;
   SET o_valid_flg = 1;
   SET var_date = NULL;


   WHILE var_date IS NULL AND ( DATE(v_max_schedule_date) >= DATE(v_date) AND v_camp_days_left >= var_cnt) DO

   SELECT a.HOLIDAY_DATE 
   INTO var_date
   FROM OBD_HOLIDAY_MAST a, OBD_HOLIDAY_DETAILS b
WHERE DATE(a.HOLIDAY_DATE) = DATE(v_date)
   AND b.CLIENT_ID = i_client_id
   AND a.HOLIDAY_ID = b.HOLIDAY_ID;

   IF var_date IS NULL
   THEN
   SET var_date = v_date;
   SET o_valid_flg = 1;
   ELSE
   SELECT DATE_ADD(v_date, INTERVAL 1 DAY) INTO v_date; 
   SET var_cnt = var_cnt + 1;
   SET var_date = NULL;
   SET o_valid_flg = 2; 
   END IF;

   END WHILE;

   IF var_date IS NOT NULL AND o_valid_flg = 2
   THEN 
   SET o_valid_flg = 0;
   SET o_st_time = NULL;
   SET o_end_time = NULL;
   LEAVE proc_label;
   ELSE

   SELECT DATE(var_date) INTO o_st_time;
   SELECT DATE(var_date) INTO o_end_time;

   SELECT DATE_ADD(o_st_time, INTERVAL v_next_st HOUR) INTO o_st_time;
   SELECT DATE_ADD(o_end_time, INTERVAL v_next_et HOUR) INTO o_end_time;
   SET o_valid_flg = 1;
   SET var_date = NULL;

   END IF;


   ELSE
   SET o_valid_flg = 0;
   SET o_st_time = NULL;
   SET o_end_time = NULL;
   END IF;

   ELSE

   SELECT DATE(v_date) INTO o_st_time;
   SELECT DATE(v_date) INTO o_end_time;

   SELECT HOUR(v_date) INTO v_curr_hour ;

   IF v_curr_hour = v_next_st 
   THEN
   SELECT v_date INTO o_st_time;
ELSEIF (v_curr_hour > v_next_st) and (v_curr_hour < v_next_et)
   THEN
   SELECT v_date INTO o_st_time;
   ELSE
   SELECT DATE_ADD(o_st_time, INTERVAL v_next_st HOUR) INTO o_st_time;
   END IF;

   SELECT DATE_ADD(o_end_time, INTERVAL v_next_et HOUR) INTO o_end_time;
   SET o_valid_flg = 1;

   END IF;

   ELSE
   SET o_st_time  = NULL;
   SET o_end_time = NULL;

IF (v_barring_et = v_barring_st)
   THEN
   SET o_st_time = v_date;
   SET o_end_time = v_end_time;
   SET o_valid_flg = 1;
   ELSE

   -- Check for Barring time 
   CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(var_date, v_end_time, v_barring_st, v_barring_et, o_st_time, o_end_time, status);
   IF o_st_time IS NOT NULL AND o_end_time IS NOT NULL
   THEN
   SET o_valid_flg = 1;
   ELSE
   SET o_valid_flg = 0;
   END IF;

   END IF;

   END IF;

   END proc_label;
   //
