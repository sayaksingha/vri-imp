--  @(#) $Id: OBD_CAMP_TYPE_PROC.sql,v 1.1.4.3 2016/04/12 21:59:49 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_CAMP_TYPE_PROC                      */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS OBD_CAMP_TYPE_PROC;
//
CREATE PROCEDURE OBD_CAMP_TYPE_PROC()
BEGIN
SET @UNKNOWN = 0;
SET @VXML    = 1;
SET @QL1     = 2;
SET @QL2     = 3;
SET @QL3     = 4;
END;
//
