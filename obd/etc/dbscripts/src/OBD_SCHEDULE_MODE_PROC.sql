--  @(#) $Id: OBD_SCHEDULE_MODE_PROC.sql,v 1.1.4.3 2016/04/12 21:59:50 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_SCHEDULE_MODE_PROC                  */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_SCHEDULE_MODE_PROC;
//
CREATE PROCEDURE OBD_SCHEDULE_MODE_PROC()
BEGIN
SET @SCH_INTERNAL = 0;
SET @SCH_GUI      = 1;
SET @SCH_API      = 2;
SET @SCH_SMS      = 3;
END;
//
