--  @(#) $Id: OBD_QUOTA_RESET_INTERVAL.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_QUOTA_RESET_INTERVAL                */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_QUOTA_RESET_INTERVAL;
//
CREATE PROCEDURE OBD_QUOTA_RESET_INTERVAL()
BEGIN
SET @QUOTA_DAILY         =  1;
SET @QUOTA_WEEKLY        =  2;
SET @QUOTA_MONTHLY       =  3;
-- SET @QUOTA_DAILY_WEEKLY  =  4;
-- SET @QUOTA_DAILY_MONTHLY =  5;
END;
//
