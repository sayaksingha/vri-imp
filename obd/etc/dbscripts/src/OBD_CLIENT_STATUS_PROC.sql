--  @(#) $Id: OBD_CLIENT_STATUS_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CLIENT_STATUS_PROC                  */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CLIENT_STATUS_PROC;
//
CREATE PROCEDURE OBD_CLIENT_STATUS_PROC()
BEGIN
SET @CLIENT_ACTIVE    = 0;
SET @CLIENT_INACTIVE  = 1;
SET @CLIENT_DELETED   = 2;
SET @CLIENT_SUSPENDED = 3;
END;
//
