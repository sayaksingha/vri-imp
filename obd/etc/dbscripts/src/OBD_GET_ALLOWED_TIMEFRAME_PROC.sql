-  @(#) $Id: OBD_GET_ALLOWED_TIMEFRAME_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_GET_ALLOWED_TIMEFRAME_PROC;
//
DROP PROCEDURE IF EXISTS OBD_GET_ALLOWED_TIMEFRAME_PROC;
CREATE PROCEDURE `OBD_GET_ALLOWED_TIMEFRAME_PROC`(
      IN  i_campid        smallint,
      IN  i_client_id     smallint,
      IN  i_tz_flg        tinyint,
      IN  i_holiday_flg   tinyint,
      OUT o_start_time    datetime,
      OUT o_end_time      datetime,
      OUT o_status        smallint)
SQL SECURITY INVOKER
proce_tf:
BEGIN
DECLARE v_st            smallint DEFAULT 0;
DECLARE v_et            smallint DEFAULT 0;
DECLARE var_req_time    smallint DEFAULT 0;
DECLARE var_rec_cnt     smallint DEFAULT 0;
DECLARE var_starttime   datetime DEFAULT NULL;
DECLARE var_date        datetime DEFAULT NULL;
DECLARE v_start_time    datetime DEFAULT NULL;
DECLARE v_end_time      datetime DEFAULT NULL;
DECLARE v_curr_date     datetime DEFAULT NULL;
DECLARE v_nextDay       int      DEFAULT 0;

DECLARE v_gatf_st       int      DEFAULT 0;
DECLARE v_gatf_et       int      DEFAULT 0;
DECLARE v_new_date      date     DEFAULT NULL;
DECLARE days_left       int      DEFAULT 0;
DECLARE v_temp          int      DEFAULT 0;
DECLARE v_valid_st      int      DEFAULT 0;
DECLARE v_valid_et      int      DEFAULT 0;
DECLARE v_rend_time     datetime DEFAULT NULL;


CALL OBD_CAMP_EVR_PROC();

SET o_status = @RSN_OBD_SYS_ERR;

SELECT VALUE
INTO v_gatf_st
FROM IVR_CONFIG_MAIN
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_END_HOUR';

SELECT VALUE
INTO v_gatf_et
FROM IVR_CONFIG_MAIN
WHERE CONFIG_KEY = 'SYS_OBD_BARRING_START_HOUR';

IF i_tz_flg = 1
THEN
SELECT END_TIME
INTO v_end_time
FROM OBD_CAMPAIGN_MAST
WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

SELECT HOUR(SYSDATE())
   INTO var_req_time;

SELECT HOUR(a.STARTTIME), HOUR(a.ENDTIME), COUNT(a.ENDTIME)
   INTO v_st, v_et, var_rec_cnt
   FROM OBD_TIME_ZONE_MAST a, OBD_TIME_ZONE_DETAILS b
   WHERE     b.CLIENT_ID = i_client_id
   AND b.TZNO = a.TZNO
   AND HOUR(a.STARTTIME) <= var_req_time
   AND HOUR(a.ENDTIME) > var_req_time
   GROUP BY a.STARTTIME, a.ENDTIME
   LIMIT 1;

SELECT SYSDATE()
   INTO var_date;

   CALL OBD_CHECK_HOLIDAY_PROC(var_date,
         i_client_id,
         i_campid,
         i_holiday_flg,
         @var_starttime);

IF @var_starttime IS NULL
THEN
SET o_status = @RSN_OBD_SCHLD_HOLIDAY;
LEAVE proce_tf;
END IF;

SET o_start_time = @var_starttime;

SELECT TIMESTAMPDIFF(DAY, DATE(sysdate()), o_start_time)
   INTO v_nextDay;

SELECT DATE_ADD(DATE(o_start_time), INTERVAL v_st HOUR)
   INTO o_start_time;

SELECT DATE_ADD(DATE(o_start_time), INTERVAL v_et HOUR)
   INTO o_end_time;

   IF v_nextDay > 0
   THEN
   SET var_rec_cnt = 0;
   END IF;

   IF var_rec_cnt = 0
   THEN
   BEGIN
SELECT MIN(HOUR(a.STARTTIME)), MIN(HOUR(a.ENDTIME))
   INTO v_st, v_et
   FROM OBD_TIME_ZONE_MAST a, OBD_TIME_ZONE_DETAILS b
   WHERE     b.CLIENT_ID = i_client_id
   AND b.TZNO = a.TZNO
   AND HOUR(a.STARTTIME) > var_req_time;

IF (v_st IS NOT NULL)
   THEN
SELECT DATE_ADD(DATE(SYSDATE()), INTERVAL v_st HOUR)
   INTO var_date;

   CALL OBD_CHECK_HOLIDAY_PROC(var_date,
         i_client_id,
         i_campid,
         i_holiday_flg,
         @var_starttime);

IF @var_starttime IS NULL
THEN
SET o_status = @RSN_OBD_SCHLD_HOLIDAY;
LEAVE proce_tf;
END IF;

SET o_start_time = @var_starttime;

SELECT DATE_ADD(DATE(o_start_time), INTERVAL v_st HOUR)
   INTO o_start_time;

SELECT DATE_ADD(DATE(o_start_time), INTERVAL v_et HOUR)
   INTO o_end_time;
   ELSE
SELECT MIN(HOUR(a.STARTTIME)), MIN(HOUR(a.ENDTIME))
   INTO v_st, v_et
   FROM OBD_TIME_ZONE_MAST a, OBD_TIME_ZONE_DETAILS b
   WHERE b.CLIENT_ID = i_client_id AND b.TZNO = a.TZNO;

IF (v_st IS NOT NULL)
   THEN
   CALL OBD_CHECK_HOLIDAY_PROC(var_date,
         i_client_id,
         i_campid,
         i_holiday_flg,
         @var_starttime);

IF @var_starttime IS NULL
THEN
SET o_status = @RSN_OBD_SCHLD_HOLIDAY;
LEAVE proce_tf;
END IF;

IF (DATE(@var_starttime) = DATE(SYSDATE()))
   THEN
   SELECT DATE_ADD(
         DATE_ADD(DATE(@var_starttime),
            INTERVAL 1 DAY),
         INTERVAL v_st HOUR)
   INTO o_start_time;
   ELSE
SELECT DATE_ADD(DATE(@var_starttime),
      INTERVAL v_st HOUR)
INTO o_start_time;
END IF;

SELECT DATE_ADD(DATE(o_start_time), INTERVAL v_et HOUR)
   INTO o_end_time;
   ELSE
   SET o_status = @RSN_OBD_SCHLD_INVALID_TIMEFRAME;
   END IF;
   END IF;
   END;
   END IF;

IF (v_end_time < o_start_time)
   THEN
   SET o_status = @RSN_OBD_SCHLD_INVALID_TIMEFRAME;
   SET o_start_time = NULL;
   SET o_end_time = NULL;
   END IF;
   ELSE
   IF v_gatf_st = 0 AND v_gatf_et = 0
   THEN
SELECT SYSDATE()
   INTO var_date;

   CALL OBD_CHECK_HOLIDAY_PROC(var_date,
         i_client_id,
         i_campid,
         i_holiday_flg,
         @var_starttime);

IF @var_starttime IS NULL
THEN
SET o_status = @RSN_OBD_SCHLD_HOLIDAY;
LEAVE proce_tf;
END IF;

-- Added to check for next holiday
-- Start --
SELECT a.HOLIDAY_DATE - INTERVAL 1 SECOND
INTO o_end_time
FROM OBD_HOLIDAY_MAST a,
     OBD_HOLIDAY_DETAILS b,
   OBD_CAMPAIGN_MAST c
WHERE     DATE(a.HOLIDAY_DATE) > DATE(@var_starttime)
   AND b.CLIENT_ID = i_client_id
   AND a.HOLIDAY_ID = b.HOLIDAY_ID
   AND b.CLIENT_ID = c.CLIENT_ID
   AND c.CAMP_ID = i_campid
AND DATE(a.HOLIDAY_DATE) <= DATE(c.END_TIME)
   LIMIT 1;

IF (o_end_time IS NULL)
   THEN
   SELECT END_TIME
   INTO o_end_time
   FROM OBD_CAMPAIGN_MAST
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;
   END IF;

   SET o_start_time = @var_starttime;
   ELSE
   -- // ----------------- NO TIMEZONE CHECK-----------------
   SELECT END_TIME
   INTO o_end_time
   FROM OBD_CAMPAIGN_MAST
   WHERE CLIENT_ID = i_client_id AND CAMP_ID = i_campid;

SELECT TIMESTAMPDIFF(DAY, DATE(sysdate()), o_end_time)
   INTO days_left;

SELECT HOUR(SYSDATE()), HOUR(o_end_time)
   INTO v_st, v_et;

   -- // ----------------------- BARRING CHECK START HERE -----------------------
   CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(SYSDATE(),o_end_time, v_gatf_et,v_gatf_st,o_start_time, o_end_time,o_status);
IF (o_start_time IS NULL)
   THEN
   LEAVE proce_tf;
   END IF;

   SET v_start_time = o_start_time;
   -- SET v_end_time = o_end_time;
   SET var_date = o_start_time;
   -- // --------------------- END OF BARRING CHECK -------------------

   IF var_date IS NOT NULL
   THEN
   CALL OBD_CHECK_HOLIDAY_PROC(var_date,
         i_client_id,
         i_campid,
         i_holiday_flg,
         @var_starttime);

IF @var_starttime IS NULL
THEN
SET o_status = @RSN_OBD_SCHLD_HOLIDAY;
LEAVE proce_tf;
END IF;
END IF;

-- SET o_start_time = @var_starttime;
IF(TIME(@var_starttime) = '00:00:00')
THEN
SELECT ADDTIME(@var_starttime, TIME(o_start_time)) INTO o_start_time;
ELSE
SET o_start_time = @var_starttime;
END IF;

SET v_end_time = o_end_time;
SET o_end_time = NULL;


SELECT a.HOLIDAY_DATE - INTERVAL 1 SECOND
INTO o_end_time
FROM OBD_HOLIDAY_MAST a,
     OBD_HOLIDAY_DETAILS b,
   OBD_CAMPAIGN_MAST c
WHERE     DATE(a.HOLIDAY_DATE) > DATE(@var_starttime)
   AND b.CLIENT_ID = i_client_id
   AND a.HOLIDAY_ID = b.HOLIDAY_ID
   AND b.CLIENT_ID = c.CLIENT_ID
   AND c.CAMP_ID = i_campid
AND DATE(a.HOLIDAY_DATE) <= DATE(c.END_TIME)
   LIMIT 1;

IF (o_end_time IS NULL)
   THEN
IF (DATE(o_start_time)>DATE(v_end_time))
   THEN
   SET v_start_time = DATE(o_start_time);
   ELSE
   SET v_start_time = DATE(v_end_time);
   END IF;
   SELECT ADDTIME(v_start_time, TIME(v_end_time)) INTO o_end_time;
   --  SET o_end_time = DATE(@var_starttime)v_end_time;
   ELSE
IF (o_end_time > v_end_time)
   THEN
   SET v_start_time = DATE(o_start_time);
   SELECT ADDTIME(v_start_time, TIME(v_end_time)) INTO o_end_time;
   -- SET o_end_time = v_end_time;
   END IF;
   END IF;

   --             CALL OBD_GET_SCHEDULE_TIME_AGAINST_BARRING(o_start_time,o_end_time, v_gatf_et,v_gatf_st,o_start_time, o_end_time,o_status);
--             IF (o_start_time IS NULL)
   --             THEN
   --               LEAVE proce_tf;
   --             END IF;

   END IF;
   END IF;
   END;
   //
