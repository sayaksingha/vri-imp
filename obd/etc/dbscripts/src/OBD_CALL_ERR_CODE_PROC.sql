--  @(#) $Id: OBD_CALL_ERR_CODE_PROC.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CALL_ERR_CODE_PROC                  */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CALL_ERR_CODE_PROC;
//
CREATE PROCEDURE OBD_CALL_ERR_CODE_PROC()
BEGIN
SET @ERR_BUSY = 17;
SET @ERR_NO_ANSWERE  = 18;
SET @ERR_NO_ANSWERE1 = 19;
SET @ERR_NOT_REACHABLE = 20;
SET @ERR_SWITCHED_OFF = 21;
SET @ERR_SWITCHED_OFF1 = 27;
SET @ERR_CHANNEL_NOT_AVAILABLE1 = 34;
SET @ERR_CHANNEL_NOT_AVAILABLE2 = 41;
SET @ERR_CHANNEL_NOT_AVAILABLE3 = 44;
END;
//
