--  @(#) $Id: GET_NEXT_PRIORITY.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           GET_NEXT_PRIORITY                       */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS GET_NEXT_PRIORITY;
//
CREATE PROCEDURE `GET_NEXT_PRIORITY`()
BEGIN
DECLARE  MAX_LEVELS INT DEFAULT 2;
DECLARE  LEVEL0 INT DEFAULT 0;
DECLARE  LEVEL1 INT DEFAULT 0;
DECLARE  LEVEL2 INT DEFAULT 0;
DECLARE  LEVEL3 INT DEFAULT 0;
DECLARE  levelIncl INT DEFAULT 3;
DECLARE  lastLevelIncl INT DEFAULT 4;

DECLARE  SID INT DEFAULT 0;
DECLARE  CID INT DEFAULT 0;
DECLARE  PR  INT DEFAULT 0;

DECLARE levels VARCHAR(500) DEFAULT '3';
DECLARE STMT1 VARCHAR(500) DEFAULT '';

DECLARE query VARCHAR(500) DEFAULT '';

DECLARE query1 VARCHAR(500) DEFAULT 'SELECT SCHEDULE_ID,CAMP_ID, PRIORITY INTO @SID, @CID, @PR FROM OBD_SCHEDULE_TEST WHERE SCHEDULE_STATUS = 0 AND PRIORITY IN (';
DECLARE query2 VARCHAR(500) DEFAULT ') AND START_TIME < SYSDATE() ORDER BY PRIORITY, END_TIME LIMIT 1';

DECLARE levelUpdateQuery VARCHAR(500) DEFAULT 'UPDATE PRIORITY_LEVELS SET LEVEL_0=?, LEVEL_1 = ?, LEVEL_2 = ?, LEVEL_3 = ?';

  DECLARE EXIT HANDLER FOR SQLEXCEPTION
  SELECT CONCAT('Error Occurred in Procedure')
         AS Error;

SELECT LEVEL_0, LEVEL_1, LEVEL_2, LEVEL_3 
  INTO LEVEL0, LEVEL1, LEVEL2, LEVEL3
  FROM PRIORITY_LEVELS;
    
SET @levels := '3';    
SET levelIncl := 3;

fetchLoop: LOOP
SET @levels := '3';
IF LEVEL3 >= MAX_LEVELS OR lastLevelIncl <= 3
  THEN
    SET @levels := CONCAT(@levels, ',2');
    
    SET levelIncl := 2;
    IF LEVEL2 >= MAX_LEVELS OR lastLevelIncl <= 2
      THEN
        SET @levels := CONCAT(@levels, ',1');    
        
        SET levelIncl := 1;
        IF LEVEL1 >= MAX_LEVELS OR lastLevelIncl <= 1
          THEN
            SET @levels := CONCAT(@levels, ',0');    
            
            SET levelIncl := 0;
        END IF;
    END IF;
END IF;


SET @query := CONCAT(query1, @levels, query2);
SET @SID := 0;
 
 PREPARE STMT1 FROM @query ;
 
 
 
 EXECUTE STMT1;
 
 DEALLOCATE PREPARE STMT1;
  SELECT CONCAT('Statement Executed with SID : ', @SID, ' PRIORITY: ', @PR, ' FROM Levels: ', @levels ,'(', LEVEL0,',',LEVEL1,',',LEVEL2,',',LEVEL3,')') as Result;
IF @SID <> 0
  THEN
    IF @PR = 0
      THEN
        SET LEVEL0 := LEVEL0 + 1;
        SET LEVEL1 := 0;
        SET LEVEL2 := 0;
        SET LEVEL3 := 0;
    END IF;
    IF @PR = 1
      THEN
        SET LEVEL1 := LEVEL1 + 1;
        SET LEVEL2 := 0;
        SET LEVEL3 := 0;
    END IF;
    IF @PR = 2
      THEN
        SET LEVEL2 := LEVEL2 + 1;
        SET LEVEL3 := 0;
    END IF;
    IF @PR = 3
      THEN
        SET LEVEL3 := LEVEL3 + 1;
    END IF;
    UPDATE PRIORITY_LEVELS SET LEVEL_0=LEVEL0, LEVEL_1=LEVEL1, LEVEL_2=LEVEL2, LEVEL_3=LEVEL3;
    UPDATE OBD_SCHEDULE_TEST SET SCHEDULE_STATUS = 1 WHERE SCHEDULE_ID = @SID;
    LEAVE fetchLoop; 
  ELSE
    IF levelIncl <> 0
      THEN
        
        SET lastLevelIncl = levelIncl;
        
        
      ELSE
        LEAVE fetchLoop;
    END IF;
END IF;

END LOOP fetchLoop;
END;
//
