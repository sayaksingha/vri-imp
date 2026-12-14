--  @(#) $Id: OBD_CAMP_STATUS_PROC.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CAMP_STATUS_PROC                    */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CAMP_STATUS_PROC;
//
CREATE PROCEDURE OBD_CAMP_STATUS_PROC()
BEGIN
SET @CAMP_CREATED           = 0;
SET @CAMP_SCHEDULED         = 1;
SET @CAMP_ACTIVE            = 2;
SET @CAMP_INACTIVE          = 3;
SET @CAMP_PAUSED            = 4;
SET @CAMP_COMPLETED         = 5;
SET @CAMP_EXPIRED           = 6;
SET @CAMP_ARCHIVED          = 7;
SET @CAMP_DELETED           = 8;
SET @CAMP_RESCHEDULED       = 9;
SET @CAMP_STOPPED           = 10;
SET @CAMP_RETRY_RESCHEDULED = 11;
END;
//
