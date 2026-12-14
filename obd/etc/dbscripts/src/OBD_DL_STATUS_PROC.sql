--  @(#) $Id: OBD_DL_STATUS_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_DL_STATUS_PROC                      */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_DL_STATUS_PROC;
//
CREATE PROCEDURE OBD_DL_STATUS_PROC()
BEGIN
SET @DL_ACTIVE   = 0;
SET @DL_INACTIVE = 1;
SET @DL_INUSE    = 2;
SET @DL_DELETED  = 3;
END;
//
