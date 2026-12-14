--  @(#) $Id: OBD_BLACKLIST_EVR.sql,v 1.1.4.2 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           OBD_BLACKLIST_EVR                       */
/*==============================================================*/
DELIMITER $$
DROP PROCEDURE IF EXISTS OBD_BLACKLIST_EVR;
$$

CREATE PROCEDURE `OBD_BLACKLIST_EVR`(
      IN i_campid NUMERIC,
      IN i_caller_id varchar(20),
      IN i_client_id NUMERIC,
      IN i_list_id NUMERIC)
    SQL SECURITY INVOKER
proce:
BEGIN
   DECLARE var_table  varchar(30); --  DEFAULT NULL;
   DECLARE lDate VARCHAR (20);

   DECLARE EXIT HANDLER FOR SQLEXCEPTION
   SELECT 'Error Occurred in Procedure OBD_BLACKLIST_EVR' AS Error;

   SELECT DATE_FORMAT(SYSDATE(),"%d%m") INTO lDate;

   SET var_table = CONCAT ("IVR_EVR_DETAILS_", lDate);

   -- SET var_table = CONCAT('IVR_EVR_DETAILS_', day(sysdate()), month(sysdate()));

   CALL OBD_CAMP_EVR_PROC();
   -- Final SQL Query (queryPart1, EVR_REASON, queryPart2, CLIENT_ID, queryPart3)
   SET @queryPart1 = CONCAT(
         'INSERT INTO ',var_table,' (EVR_EVENT,',
            'EVR_CAUSE,',
            'EVR_REASON,',
            'REF_ID,',
            'SHORT_CODE,',
            'REQUEST_MODE,',
            'CALL_REF_NUM,',
            'CLD_NUM,',
            'CLG_NUM,',
            'CONTENT,',
            'DURATION,',
            'CHARGE,',
            'GEN_TIME,',
            'SCHEDULE_ID,',
            'CAMP_ID)',
         '(SELECT ',@EVT_OBD_SCHEDULE,',',
            '52,');

   SET @queryPart2 = CONCAT(
            ',',
            i_campid,',',
            i_caller_id,',',
            '3,''',
            CONCAT(i_client_id,'-',i_campid,'-',0),''',',
            'OBD_DL_DETAILS.DEST_NUMBER,',
            i_caller_id,',',
            ''''',',
            '0,',
            '0,',
            'SYSDATE(),',
            '0,',
            i_campid,
            ' FROM OBD_DL_DETAILS ',
            ' LEFT JOIN ',
            ' (SELECT * FROM OBD_BL_MAST WHERE (OBD_BL_MAST.CLIENT_ID =');

   SET @queryPart3 = CONCAT(
            ')) B ',
            ' ON OBD_DL_DETAILS.DEST_NUMBER LIKE CONCAT(B.DEST_NUM, ''%'') ',
            'WHERE OBD_DL_DETAILS.DL_ID = ',i_list_id,' AND B.DEST_NUM IS NOT NULL ',
            ');');

   -- Generate EVR for SYSTEM_GLOBAL_BL
   SET @sqlquery1 = CONCAT(@queryPart1, @RSN_OBD_SCHLD_SYSTEM_BL,@queryPart2,0,@queryPart3);

   PREPARE stmt FROM @sqlquery1;
   EXECUTE stmt;
   DEALLOCATE PREPARE stmt;

   -- Generate EVR for CLIENT_BL    
   SET @sqlquery1 = CONCAT(@queryPart1, @RSN_OBD_SCHLD_CLIENT_BL,@queryPart2,i_client_id,@queryPart3);
   PREPARE stmt FROM @sqlquery1;
   EXECUTE stmt;
   DEALLOCATE PREPARE stmt;

   COMMIT;
END proce;
$$
