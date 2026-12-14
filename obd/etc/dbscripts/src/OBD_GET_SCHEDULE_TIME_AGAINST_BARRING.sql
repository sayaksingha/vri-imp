--  @(#) $Id: OBD_GET_SCHEDULE_TIME_AGAINST_BARRING.sql,v 1.1.4.2 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:  OBD_GET_SCHEDULE_TIME_AGAINST_BARRING            */
/*==============================================================*/
DELIMITER $$
DROP PROCEDURE IF EXISTS OBD_GET_SCHEDULE_TIME_AGAINST_BARRING;
$$

CREATE PROCEDURE `OBD_GET_SCHEDULE_TIME_AGAINST_BARRING`(
      IN i_cts DATETIME, 
      IN i_cte DATETIME, 
      IN i_btsh INT,
      IN i_bteh INT, 
      OUT o_sts DATETIME,
      OUT o_ste DATETIME,
      OUT o_status SMALLINT)
COMMENT 'Determines Next Schedule Time based on Barring period & Campaign Time'
GetScheduleTimeProc:
BEGIN
   DECLARE bts   DATETIME;
   DECLARE bte   DATETIME;
   DECLARE ndbts DATETIME;

   CALL OBD_CAMP_EVR_PROC();
   SET o_status = @RSN_OBD_SYS_ERR;

   -- cts - Campaign Time Start
   -- cte - Campaign Time End
   -- btsh - Barring Time Start Hour
   -- btee - Barring Time End Hour
   -- sts - Schedule Time Start
   -- ste - Schedule Time End

   -- bts - Barring Time Start
   -- bte - Barring Time End

   -- ndbts - Next Day Barring Time Start

   IF(i_cts >= i_cte)
   THEN
      SET o_sts = NULL;
      SET o_ste = NULL;
      SET o_status = @RSN_OBD_SCHLD_EXPIRY;   
      LEAVE GetScheduleTimeProc;
   END IF;

   SELECT TIMESTAMPADD(HOUR,i_btsh,DATE(i_cts)) INTO bts;      
   IF (i_bteh > i_btsh)
   THEN
      SELECT TIMESTAMPADD(HOUR,i_bteh,DATE(i_cts)) INTO bte;   
   ELSE
      SELECT TIMESTAMPADD(HOUR,i_bteh,DATE(i_cts)+1) INTO bte; 
   END IF;

   IF (i_cts < bts) 
   THEN
      SET o_sts = i_cts;

      IF (i_cte < bts)
      THEN
         SET o_ste = i_cte;
      ELSE
         SET o_ste = bts;
      END IF;
   ELSE
      IF (i_cte > bte)
      THEN
         IF (i_cts > bte)
         THEN
            SET o_sts = i_cts;
         ELSE
            SET o_sts = bte;
         END IF;

         SELECT TIMESTAMPADD(HOUR,i_btsh,CURDATE()+1) INTO ndbts;

         IF (ndbts < i_cte)
         THEN
            SET o_ste = ndbts;
         ELSE
            SET o_ste = i_cte;
         END IF;        
      ELSE
         SET o_sts = NULL;
         SET o_ste = NULL;
         SET o_status = @RSN_OBD_SCHLD_INVALID_TIMEFRAME;
      END IF;
   END IF;
END;
$$
