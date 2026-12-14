--  @(#) $Id: OBD_GET_TIMEZONE.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_GET_TIMEZONE                        */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_GET_TIMEZONE;
//
CREATE PROCEDURE OBD_GET_TIMEZONE(IN  i_client_id   smallint,
                                        IN  i_list_id     smallint,
                                        IN  i_date        datetime,
                                        IN  i_home_tz     smallint,
                                        OUT o_date        datetime)
    SQL SECURITY INVOKER
BEGIN
      DECLARE var_tz        smallint DEFAULT 0;
      DECLARE var_home_tz   smallint DEFAULT 0;
      DECLARE var_min_tz    tinyint DEFAULT 0;
      DECLARE var_max_tz    tinyint DEFAULT 0;

      CALL OBD_DL_STATUS_PROC();

      SELECT a.MIN_TIME_ZONE, a.MAX_TIME_ZONE
        FROM OBD_DL_MAST a, OBD_DL_DETAILS b
       WHERE     a.CLIENT_ID = i_client_id
             AND a.DL_ID = i_list_id
             AND a.DL_STATUS = @DL_ACTIVE;

      SET o_date = NULL;
      SET var_home_tz = (i_home_tz / 60);

      IF var_home_tz > var_min_tz
      THEN
         SET var_tz := (var_home_tz - var_min_tz);
      END IF;

      IF var_home_tz < var_max_tz
      THEN
         SET var_tz := (var_max_tz - var_home_tz);
      END IF;

      SET o_date = CONVERT_TZ(i_date, '+00:00', '+00:00');
   END;
//
