--  @(#) $Id: OBD_CLIENT_ADD_QUOTA.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CLIENT_ADD_QUOTA                    */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CLIENT_ADD_QUOTA;
//
CREATE PROCEDURE `OBD_CLIENT_ADD_QUOTA`(IN i_client_id   smallint,
                                            IN i_quota       smallint,
                                            IN i_alert_flg   varchar(20))
    SQL SECURITY INVOKER
BEGIN
      DECLARE num_rows   smallint DEFAULT 0;
      DECLARE indx       smallint DEFAULT 0;
      DECLARE var_camp   smallint DEFAULT 0;

      DECLARE
         get_camp CURSOR FOR SELECT DISTINCT a.CAMP_ID
                               FROM OBD_SCHEDULE a, OBD_CAMPAIGN_MAST b
                              WHERE     a.CAMP_ID = b.CAMP_ID;
                                    -- AND a.ERROR_ID = @RSN_OBD_DSPTCH_NO_QUOTA;
                                    -- AND b.CAMP_STATUS NOT IN (@CAMP_ACTIVE, @CAMP_RESCHEDULED);

      CALL OBD_QUOTA_RESET_INTERVAL();
      CALL OBD_CAMP_EVR_PROC();
      CALL OBD_CAMP_STATUS_PROC();

      UPDATE OBD_CLIENT_MAST
         SET  --  AVAILABLE_QUOTA = AVAILABLE_QUOTA + i_quota,
             ALERT_FLAG = i_alert_flg,
             ADD_TO_CURRENT_QUOTA = 0
       WHERE CLIENT_ID = i_client_id;

      OPEN get_camp;

      SET num_rows = (SELECT FOUND_ROWS());

      WHILE indx < num_rows
      DO
         FETCH get_camp INTO var_camp;

         UPDATE OBD_CAMPAIGN_MAST
            SET CAMP_QUOTA = CAMP_QUOTA + i_quota
          WHERE CAMP_ID = var_camp;

         SET indx = indx + 1;
      END WHILE;

      CLOSE get_camp;
   END;
//
