--  @(#) $Id: OBD_CLIENT_QUOTA_RESET.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CLIENT_QUOTA_RESET                  */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CLIENT_QUOTA_RESET;
//
CREATE PROCEDURE `OBD_CLIENT_QUOTA_RESET`(
   IN  i_client_id        smallint,
   IN  i_reset_interval   tinyint,
   IN  i_alert_flg        varchar(20),
   OUT o_quota            smallint)
    SQL SECURITY INVOKER
BEGIN
      DECLARE var_flg            varchar(20) DEFAULT '';
      DECLARE var_tmp            varchar(20) DEFAULT '';
      DECLARE num_rows           smallint DEFAULT 0;
      DECLARE indx               smallint DEFAULT 0;
      DECLARE var_camp           smallint DEFAULT 0;
      DECLARE var_client_quota   smallint DEFAULT 0;

      DECLARE
         get_camp CURSOR FOR
            SELECT a.CAMP_ID
              FROM OBD_SCHEDULE a, OBD_CAMPAIGN_MAST b
             WHERE a.CAMP_ID = b.CAMP_ID;

      -- AND a.ERROR_ID = @RSN_OBD_DSPTCH_NO_QUOTA;
      SET o_quota := 0;


      CALL OBD_QUOTA_RESET_INTERVAL();
      CALL OBD_CAMP_EVR_PROC();

      SELECT ALLOCATED_QUOTA
        INTO var_client_quota
        FROM OBD_CLIENT_MAST
       WHERE CLIENT_ID = i_client_id;

      IF (i_reset_interval = @QUOTA_DAILY)
      THEN
         IF (    (SELECT HOUR(SYSDATE())) = 0
             AND (SELECT SUBSTRING(i_alert_flg, 8, 1)) = 0)
         THEN
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            SET var_flg := CONCAT(var_tmp, 1, SUBSTRING(i_alert_flg, 9, 12));

            UPDATE OBD_CLIENT_MAST
               SET AVAILABLE_QUOTA = ALLOCATED_QUOTA, ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;

            SET o_quota := 1;
         ELSE
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 7);
            SET var_flg := CONCAT(var_tmp, 0, SUBSTRING(i_alert_flg, 9, 12));

            UPDATE OBD_CLIENT_MAST
               SET ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;
         END IF;
      END IF;

      IF (i_reset_interval = @QUOTA_WEEKLY)
      THEN
         IF (DAYOFWEEK(SYSDATE()) = 1 AND (SUBSTRING(i_alert_flg, 9, 1) = 0))
         THEN
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            SET var_flg := CONCAT(var_tmp, 1, SUBSTRING(i_alert_flg, 10, 11));

            UPDATE OBD_CLIENT_MAST
               SET AVAILABLE_QUOTA = ALLOCATED_QUOTA, ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;

            SET o_quota := 1;
         ELSE
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 8);
            SET var_flg := CONCAT(var_tmp, 0, SUBSTRING(i_alert_flg, 10, 11));

            UPDATE OBD_CLIENT_MAST
               SET ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;
         END IF;
      END IF;

      IF (i_reset_interval = @QUOTA_MONTHLY)
      THEN
         IF (    DAYOFMONTH(SYSDATE()) = 1
             AND (SUBSTRING(i_alert_flg, 10, 1) = 0))
         THEN
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            SET var_flg := CONCAT(var_tmp, 1);

            UPDATE OBD_CLIENT_MAST
               SET AVAILABLE_QUOTA = ALLOCATED_QUOTA, ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;

            SET o_quota := 1;
         ELSE
            SET var_tmp := SUBSTRING(i_alert_flg, 1, 9);
            SET var_flg := CONCAT(var_tmp, 0, SUBSTRING(i_alert_flg, 11, 10));

            UPDATE OBD_CLIENT_MAST
               SET ALERT_FLAG = var_flg
             WHERE CLIENT_ID = i_client_id;
         END IF;
      END IF;

      IF o_quota = 1
      THEN
         OPEN get_camp;

         SET num_rows = (SELECT FOUND_ROWS());

         WHILE indx < num_rows
         DO
            FETCH get_camp INTO var_camp;

            UPDATE OBD_CAMPAIGN_MAST
               SET CAMP_QUOTA = CAMP_QUOTA + var_client_quota
             WHERE CAMP_ID = var_camp;

            SET indx = indx + 1;
         END WHILE;

         CLOSE get_camp;
      END IF;
   END;
//
