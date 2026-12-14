--  @(#) $Id: OBD_CHECK_HOLIDAY_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CHECK_HOLIDAY_PROC;
//
CREATE PROCEDURE `OBD_CHECK_HOLIDAY_PROC`(IN  i_date          datetime,
      IN  i_client_id     smallint,
      IN  i_campid        smallint,
      IN  i_holiday_flg   tinyint,
      OUT o_date          datetime)
SQL SECURITY INVOKER
proce:
BEGIN
DECLARE OBD_MAX_SCHEDULING_DAYS   smallint DEFAULT 15;
DECLARE var_cnt                   smallint DEFAULT 0;
DECLARE var_date                  datetime DEFAULT NULL;
DECLARE var_check_date            datetime DEFAULT NULL;
DECLARE var_end_time              datetime DEFAULT NULL;

SET o_date = NULL;
SET var_date = i_date;


IF i_holiday_flg = 1
THEN

WHILE o_date IS NULL AND OBD_MAX_SCHEDULING_DAYS >= var_cnt
DO
SET var_check_date = var_date;
SET var_date = NULL;


SELECT a.HOLIDAY_DATE
INTO var_date
FROM OBD_HOLIDAY_MAST a,
     OBD_HOLIDAY_DETAILS b,
   OBD_CAMPAIGN_MAST c
WHERE     DATE(a.HOLIDAY_DATE) = DATE(var_check_date)
   AND b.CLIENT_ID = i_client_id
   AND a.HOLIDAY_ID = b.HOLIDAY_ID
   AND b.CLIENT_ID = c.CLIENT_ID
   AND c.CAMP_ID = i_campid
   AND DATE(var_check_date) <= DATE(c.END_TIME);

   IF var_date IS NULL
   THEN
   SELECT END_TIME
   INTO var_end_time
   FROM OBD_CAMPAIGN_MAST
   WHERE CAMP_ID = i_campid;

   SET o_date = var_check_date;







   ELSE

   SELECT END_TIME
   INTO var_end_time
   FROM OBD_CAMPAIGN_MAST
   WHERE CAMP_ID = i_campid;

   IF ( DATE(var_date) = DATE(var_end_time)
         AND DATE(var_date) = DATE(SYSDATE()))
   THEN
   SET o_date = NULL;
   LEAVE proce;
   END IF;

SELECT DATE_ADD(var_date, INTERVAL 1 DAY)
   INTO var_date;

   SET var_cnt = var_cnt + 1;
   END IF;
   END WHILE;
   ELSE
   SET o_date = i_date;
   END IF;
   END proce;
   //
