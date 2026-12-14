--  @(#) $Id: OBD_ALERT_ON_ACCNT_EXPIRY.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
DELIMITER $$

DROP PROCEDURE IF EXISTS OBD_ALERT_ON_ACCNT_EXPIRY;
$$

CREATE PROCEDURE `OBD_ALERT_ON_ACCNT_EXPIRY`(IN  i_client_id    smallint,
                                                 OUT o_expiry_flg   smallint)
    SQL SECURITY INVOKER
BEGIN
      DECLARE var_cnt       smallint DEFAULT 0;
      DECLARE num_rows      smallint DEFAULT 0;
      DECLARE indx          smallint DEFAULT 0;
      DECLARE var_camp_id   smallint DEFAULT 0;

      DECLARE
         get_camp CURSOR FOR
            SELECT CAMP_ID
              FROM OBD_CAMPAIGN_MAST
             WHERE CLIENT_ID = i_client_id;


      CALL OBD_CAMP_STATUS_PROC();
      CALL OBD_CLIENT_STATUS_PROC();
      CALL OBD_SCHEDULE_STATUS_PROC();

      SELECT count(*)
        INTO var_cnt
        FROM OBD_CLIENT_MAST
       WHERE     CLIENT_ID = i_client_id
             AND CLIENT_STATUS != @CLIENT_INACTIVE
             AND EXPIRY_DATE <= SYSDATE();

     -- SELECT var_cnt;

      -- IF var_cnt <> 0
      IF var_cnt = 1
      THEN
         SET o_expiry_flg = 1;

         UPDATE OBD_CLIENT_MAST
            SET CLIENT_STATUS = @CLIENT_INACTIVE
          WHERE CLIENT_ID = i_client_id;

         UPDATE OBD_CAMPAIGN_MAST
            SET CAMP_STATUS = @CAMP_EXPIRED
          WHERE CLIENT_ID = i_client_id
                AND CAMP_STATUS IN (@CAMP_CREATED, @CAMP_SCHEDULED, @CAMP_ACTIVE, @CAMP_PAUSED, @CAMP_RESCHEDULED, @CAMP_RETRY_RESCHEDULED);

         OPEN get_camp;

         SET num_rows = (SELECT FOUND_ROWS());

         WHILE indx < num_rows
         DO
            FETCH get_camp INTO var_camp_id;

            UPDATE OBD_SCHEDULE
               SET SCHEDULE_STATUS = @SCH_EXPIRED
             WHERE CAMP_ID = var_camp_id;

            SET indx = indx + 1;
         END WHILE;

         COMMIT;

         CLOSE get_camp;
      ELSE
         SET o_expiry_flg = 0;
      END IF;
      -- select o_expiry_flg;
   END;
$$
