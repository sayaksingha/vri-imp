SET DELIMITER //
DROP PROCEDURE IF EXISTS OBD_GENERATE_EVR;
//

CREATE PROCEDURE `OBD_GENERATE_EVR`(IN evr_event smallint, 
      IN evr_cause smallint, 
      IN evr_reason smallint, 
      IN ref_id smallint, 
      IN short_code varchar(20), 
      IN request_mode NUMERIC, 
      IN call_ref_num varchar(20), 
      IN cld_num varchar(20), 
      IN clg_num varchar(20), 
      IN content varchar(20), 
      IN duration NUMERIC, 
      IN charge NUMERIC, 
      IN gen_time datetime, 
      IN schedule_id NUMERIC,
      IN camp_id smallint)
SQL SECURITY INVOKER
proce:
BEGIN

DECLARE var_table  varchar(30) DEFAULT NULL;

DECLARE EXIT HANDLER FOR SQLEXCEPTION
SELECT
'Error Occurred in Procedure OBD_GENERATE_EVR' AS Error;

set var_table = CONCAT('IVR_EVR_DETAILS_', day(sysdate()), month(sysdate()));

SET @sqlquery = concat('INSERT INTO ',var_table,'(evr_event, evr_cause, evr_reason, ref_id, short_code,'
         'request_mode, call_ref_num, cld_num, clg_num, content, duration, charge,'
         'gen_time, schedule_id,camp_id) VALUES(',evr_event,',',evr_cause,',',evr_reason,','
            ,ref_id,',''',short_code,''',',request_mode,',''',call_ref_num,''',''',cld_num,''',''',clg_num,''',''',content,''','
            ,duration,',',charge,',''',gen_time,''',',schedule_id,',',camp_id,')');
      -- select @sqlquery;
      PREPARE stmt FROM @sqlquery;
      EXECUTE stmt;
      DEALLOCATE PREPARE stmt;

      END proce;
//
SET DELIMITER ;
