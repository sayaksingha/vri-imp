--  @(#) $Id: OBD_SCHEDULE_STATUS_PROC.sql,v 1.1.4.3 2016/04/12 21:59:50 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_SCHEDULE_STATUS_PROC                */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_SCHEDULE_STATUS_PROC;
//
CREATE PROCEDURE OBD_SCHEDULE_STATUS_PROC()
BEGIN
SET @SCH_SCHEDULED  = 0;
SET @SCH_INPROGRESS = 1;
SET @SCH_COMPLETED  = 2;
SET @SCH_STOPPED    = 3;
SET @SCH_PAUSED     = 4;
SET @SCH_EXPIRED    = 5;
END;
//
